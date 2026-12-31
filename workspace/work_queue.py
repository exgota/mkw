#!/usr/bin/env python3
"""Local transactional SQLite work queue for parallel translation-unit decompilation.

MIT License

Copyright (c) 2026 mkw-decomp workspace contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
"""

from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
import math
from pathlib import Path
import random
import secrets
import sqlite3
import sys
import time
from typing import Any, Callable, TypeVar

ROOT_DIR = Path(__file__).resolve().parent
DEFAULT_DB = ROOT_DIR / "work_queue.sqlite3"
DEFAULT_REPORT = ROOT_DIR / "mkw" / "build" / "RMCP01" / "report.json"
DEFAULT_OBJDIFF = ROOT_DIR / "mkw" / "objdiff.json"
DEFAULT_LEASE_SECONDS = 1800.0

T = TypeVar("T")

SCHEMA_SQL = """
CREATE TABLE IF NOT EXISTS units (
    unit_name TEXT PRIMARY KEY,
    source_path TEXT,
    base_path TEXT,
    target_path TEXT,
    module_name TEXT,
    categories TEXT NOT NULL DEFAULT '[]',
    has_base_and_target INTEGER NOT NULL DEFAULT 0,
    auto_generated INTEGER NOT NULL DEFAULT 0,
    report_complete INTEGER NOT NULL DEFAULT 0,
    tier INTEGER NOT NULL DEFAULT 3,
    fuzzy_match_percent REAL NOT NULL DEFAULT 0.0,
    matched_code_percent REAL NOT NULL DEFAULT 0.0,
    matched_data_percent REAL NOT NULL DEFAULT 0.0,
    total_code INTEGER NOT NULL DEFAULT 0,
    matched_code INTEGER NOT NULL DEFAULT 0,
    unmatched_code INTEGER NOT NULL DEFAULT 0,
    total_data INTEGER NOT NULL DEFAULT 0,
    matched_data INTEGER NOT NULL DEFAULT 0,
    total_functions INTEGER NOT NULL DEFAULT 0,
    matched_functions INTEGER NOT NULL DEFAULT 0,
    status TEXT NOT NULL DEFAULT 'open'
        CHECK (status IN ('open', 'claimed', 'review', 'done')),
    owner TEXT,
    lease_token TEXT,
    claimed_at REAL,
    lease_expires_at REAL,
    submitted_at REAL,
    note TEXT,
    attempt_count INTEGER NOT NULL DEFAULT 0,
    in_latest_seed INTEGER NOT NULL DEFAULT 1,
    updated_at REAL NOT NULL
);

CREATE UNIQUE INDEX IF NOT EXISTS idx_units_lease_token
    ON units(lease_token)
    WHERE lease_token IS NOT NULL;

CREATE INDEX IF NOT EXISTS idx_units_claim_order
    ON units(status, in_latest_seed, tier, attempt_count, fuzzy_match_percent DESC, unmatched_code, unit_name);

CREATE TABLE IF NOT EXISTS events (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    ts REAL NOT NULL,
    unit_name TEXT NOT NULL,
    action TEXT NOT NULL,
    worker TEXT,
    lease_token TEXT,
    note TEXT
);

CREATE TABLE IF NOT EXISTS meta (
    key TEXT PRIMARY KEY,
    value TEXT NOT NULL
);
"""


class QueueError(Exception):
    def __init__(self, message: str, exit_code: int = 1) -> None:
        super().__init__(message)
        self.exit_code = exit_code


def _to_int(value: Any, default: int = 0) -> int:
    if value is None or isinstance(value, bool):
        return default
    if isinstance(value, int):
        return value
    if isinstance(value, float):
        return int(value)
    if isinstance(value, str) and value.strip():
        try:
            return int(value.strip())
        except ValueError:
            return default
    return default


def _to_float(value: Any, default: float = 0.0) -> float:
    if value is None or isinstance(value, bool):
        return default
    if isinstance(value, (int, float)):
        return float(value)
    if isinstance(value, str) and value.strip():
        try:
            return float(value.strip())
        except ValueError:
            return default
    return default


def _fmt_ts(ts: float | None) -> str | None:
    if ts is None:
        return None
    return datetime.fromtimestamp(ts, tz=timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")


def _clean_str(value: Any) -> str | None:
    if isinstance(value, str):
        stripped = value.strip()
        return stripped if stripped else None
    return None


def _sanitize_measures(raw: Any) -> dict[str, int | float]:
    if not isinstance(raw, dict):
        return {}
    int_keys = {
        "total_code",
        "matched_code",
        "complete_code",
        "total_data",
        "matched_data",
        "complete_data",
        "total_functions",
        "matched_functions",
        "total_units",
        "complete_units",
    }
    float_keys = {
        "fuzzy_match_percent",
        "matched_code_percent",
        "complete_code_percent",
        "matched_data_percent",
        "complete_data_percent",
        "matched_functions_percent",
    }
    out: dict[str, int | float] = {}
    for key in int_keys:
        if key in raw:
            out[key] = _to_int(raw[key])
    for key in float_keys:
        if key in raw:
            out[key] = _to_float(raw[key])
    return out


def _connect(
    db_path: Path, *, read_only: bool = False, create: bool = False
) -> sqlite3.Connection:
    if not create and not db_path.is_file():
        raise QueueError(f"queue database not found: {db_path} (run 'seed' first)")
    if read_only:
        conn = sqlite3.connect(str(db_path), timeout=30.0, isolation_level=None)
        conn.row_factory = sqlite3.Row
        conn.execute("PRAGMA busy_timeout = 30000")
        conn.execute("PRAGMA query_only = ON")
        return conn

    db_path.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(str(db_path), timeout=30.0, isolation_level=None)
    conn.row_factory = sqlite3.Row
    conn.execute("PRAGMA busy_timeout = 30000")
    # Configure WAL mode with retry if multiple processes initialize simultaneously.
    for attempt in range(25):
        try:
            conn.execute("PRAGMA journal_mode = WAL")
            conn.execute("PRAGMA synchronous = NORMAL")
            break
        except sqlite3.OperationalError as exc:
            if ("locked" in str(exc).lower() or "busy" in str(exc).lower()) and attempt < 24:
                time.sleep(0.01 + random.random() * 0.03)
                continue
            conn.close()
            raise
    return conn


def _run_write_tx(conn: sqlite3.Connection, fn: Callable[[sqlite3.Connection], T]) -> T:
    for attempt in range(30):
        try:
            # Only read the lease clock after taking the lock. A wait can outlast a lease.
            conn.execute("BEGIN IMMEDIATE")
            try:
                result = fn(conn)
                conn.execute("COMMIT")
                return result
            except BaseException:
                if conn.in_transaction:
                    conn.execute("ROLLBACK")
                raise
        except sqlite3.OperationalError as exc:
            msg = str(exc).lower()
            if ("locked" in msg or "busy" in msg) and attempt < 29:
                time.sleep(min(0.01 * (1.2**attempt), 0.15) + random.random() * 0.02)
                continue
            raise
    raise QueueError("database remained busy after retries")


def _ensure_schema(conn: sqlite3.Connection) -> None:
    def init(c: sqlite3.Connection) -> None:
        c.executescript(SCHEMA_SQL)

    # executescript issues an implicit commit, so run DDL safely under retries.
    for attempt in range(25):
        try:
            init(conn)
            return
        except sqlite3.OperationalError as exc:
            msg = str(exc).lower()
            if ("locked" in msg or "busy" in msg) and attempt < 24:
                time.sleep(0.01 + random.random() * 0.03)
                continue
            raise


def _log_event(
    conn: sqlite3.Connection,
    *,
    ts: float,
    unit_name: str,
    action: str,
    worker: str | None = None,
    lease_token: str | None = None,
    note: str | None = None,
) -> None:
    conn.execute(
        "INSERT INTO events (ts, unit_name, action, worker, lease_token, note) "
        "VALUES (?, ?, ?, ?, ?, ?)",
        (ts, unit_name, action, worker, lease_token, note),
    )


def _expire_stale_leases(conn: sqlite3.Connection, now: float) -> list[str]:
    rows = conn.execute(
        "SELECT unit_name, owner, lease_token FROM units "
        "WHERE status = 'claimed' AND lease_expires_at IS NOT NULL AND lease_expires_at <= ?",
        (now,),
    ).fetchall()
    if not rows:
        return []
    expired_units: list[str] = []
    for row in rows:
        unit_name = row["unit_name"]
        conn.execute(
            "UPDATE units "
            "SET status = 'open', owner = NULL, lease_token = NULL, "
            "    claimed_at = NULL, lease_expires_at = NULL, updated_at = ? "
            "WHERE unit_name = ? AND status = 'claimed' AND lease_expires_at <= ?",
            (now, unit_name, now),
        )
        _log_event(
            conn,
            ts=now,
            unit_name=unit_name,
            action="expire",
            worker=row["owner"],
            lease_token=row["lease_token"],
            note="lease expired",
        )
        expired_units.append(unit_name)
    return expired_units


def _compute_tier(
    *, has_base_and_target: bool, has_source: bool, auto_generated: bool
) -> int:
    if auto_generated:
        return 4
    if has_base_and_target and has_source:
        return 0
    if has_base_and_target:
        return 1
    if has_source:
        return 2
    return 3


def _load_seed_inputs(
    report_path: Path, objdiff_path: Path | None, objdiff_explicit: bool
) -> tuple[list[dict[str, Any]], dict[str, Any], list[dict[str, Any]], str]:
    if not report_path.is_file():
        raise QueueError(f"report file not found: {report_path}")
    try:
        report_data = json.loads(report_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        raise QueueError(f"failed to parse report file {report_path}: {exc}") from exc

    if not isinstance(report_data, dict) or not isinstance(report_data.get("units"), list):
        raise QueueError(f"invalid report schema in {report_path}: expected object with 'units' list")

    objdiff_map: dict[str, dict[str, Any]] = {}
    used_objdiff = ""
    if objdiff_path is not None:
        if objdiff_path.is_file():
            try:
                objdiff_data = json.loads(objdiff_path.read_text(encoding="utf-8"))
            except (OSError, json.JSONDecodeError) as exc:
                raise QueueError(f"failed to parse objdiff file {objdiff_path}: {exc}") from exc
            if not isinstance(objdiff_data, dict) or not isinstance(objdiff_data.get("units"), list):
                raise QueueError(
                    f"invalid objdiff schema in {objdiff_path}: expected object with 'units' list"
                )
            for item in objdiff_data["units"]:
                if isinstance(item, dict) and isinstance(item.get("name"), str):
                    objdiff_map[item["name"]] = item
            used_objdiff = str(objdiff_path)
        elif objdiff_explicit:
            raise QueueError(f"objdiff file not found: {objdiff_path}")
        else:
            print(
                f"warning: objdiff file not found at {objdiff_path}; seeding without base/target paths",
                file=sys.stderr,
            )

    parsed_units: list[dict[str, Any]] = []
    seen_names: set[str] = set()
    for raw_unit in report_data["units"]:
        if not isinstance(raw_unit, dict):
            continue
        unit_name = _clean_str(raw_unit.get("name"))
        if not unit_name or unit_name in seen_names:
            continue
        seen_names.add(unit_name)

        rmeta = raw_unit.get("metadata") if isinstance(raw_unit.get("metadata"), dict) else {}
        ome = objdiff_map.get(unit_name, {})
        ometa = ome.get("metadata") if isinstance(ome.get("metadata"), dict) else {}
        measures = raw_unit.get("measures") if isinstance(raw_unit.get("measures"), dict) else {}

        base_path = _clean_str(ome.get("base_path"))
        target_path = _clean_str(ome.get("target_path"))
        source_path = _clean_str(ometa.get("source_path")) or _clean_str(rmeta.get("source_path"))
        module_name = _clean_str(rmeta.get("module_name")) or (
            unit_name.split("/", 1)[0] if "/" in unit_name else None
        )
        raw_cats = rmeta.get("progress_categories") or ometa.get("progress_categories") or []
        categories = [str(c) for c in raw_cats if isinstance(c, str) and c.strip()]

        has_base_and_target = bool(base_path and target_path)
        auto_generated = bool(rmeta.get("auto_generated") or ometa.get("auto_generated"))
        report_complete = bool(rmeta.get("complete") or ometa.get("complete"))
        tier = _compute_tier(
            has_base_and_target=has_base_and_target,
            has_source=bool(source_path),
            auto_generated=auto_generated,
        )

        total_code = _to_int(measures.get("total_code"))
        matched_code = _to_int(measures.get("matched_code"))
        total_data = _to_int(measures.get("total_data"))
        matched_data = _to_int(measures.get("matched_data"))
        total_functions = _to_int(measures.get("total_functions"))
        matched_functions = _to_int(measures.get("matched_functions"))

        parsed_units.append(
            {
                "unit_name": unit_name,
                "source_path": source_path,
                "base_path": base_path,
                "target_path": target_path,
                "module_name": module_name,
                "categories": json.dumps(categories),
                "has_base_and_target": int(has_base_and_target),
                "auto_generated": int(auto_generated),
                "report_complete": int(report_complete),
                "tier": tier,
                "fuzzy_match_percent": _to_float(measures.get("fuzzy_match_percent")),
                "matched_code_percent": _to_float(measures.get("matched_code_percent")),
                "matched_data_percent": _to_float(measures.get("matched_data_percent")),
                "total_code": total_code,
                "matched_code": matched_code,
                "unmatched_code": max(0, total_code - matched_code),
                "total_data": total_data,
                "matched_data": matched_data,
                "total_functions": total_functions,
                "matched_functions": matched_functions,
            }
        )

    top_measures = _sanitize_measures(report_data.get("measures"))
    cat_measures: list[dict[str, Any]] = []
    for cat in report_data.get("categories", []):
        if isinstance(cat, dict) and isinstance(cat.get("id"), str):
            cat_measures.append(
                {
                    "id": cat["id"],
                    "name": str(cat.get("name") or cat["id"]),
                    "measures": _sanitize_measures(cat.get("measures")),
                }
            )
    return parsed_units, top_measures, cat_measures, used_objdiff


def cmd_seed(args: argparse.Namespace) -> dict[str, Any]:
    report_path = Path(args.report)
    objdiff_explicit = args.objdiff is not None
    if args.no_objdiff:
        objdiff_path = None
        objdiff_explicit = False
    else:
        objdiff_path = Path(args.objdiff) if objdiff_explicit else DEFAULT_OBJDIFF
    parsed_units, top_measures, cat_measures, used_objdiff = _load_seed_inputs(
        report_path, objdiff_path, objdiff_explicit
    )

    conn = _connect(Path(args.db), read_only=False, create=True)
    try:
        _ensure_schema(conn)

        def tx(c: sqlite3.Connection) -> dict[str, Any]:
            now = time.time()
            existing = {
                row["unit_name"]: row
                for row in c.execute(
                    "SELECT unit_name, status, note, in_latest_seed FROM units"
                ).fetchall()
            }
            stats = {
                "inserted": 0,
                "updated": 0,
                "preserved_active": 0,
                "marked_done": 0,
                "marked_removed": 0,
                "skipped_complete": 0,
                "skipped_filtered": 0,
            }
            seen_in_seed: set[str] = set()

            for u in parsed_units:
                name = u["unit_name"]
                row = existing.get(name)

                # Filter applies to newly inserted rows; existing active/tracked rows
                # always receive metadata updates without being clobbered.
                if row is None:
                    if u["auto_generated"] and not args.include_auto:
                        stats["skipped_filtered"] += 1
                        continue
                    if args.source_backed_only and u["tier"] != 0:
                        stats["skipped_filtered"] += 1
                        continue
                    if u["report_complete"] and not args.include_complete:
                        stats["skipped_complete"] += 1
                        continue

                    initial_status = "done" if u["report_complete"] else "open"
                    c.execute(
                        """
                        INSERT INTO units (
                            unit_name, source_path, base_path, target_path, module_name,
                            categories, has_base_and_target, auto_generated, report_complete,
                            tier, fuzzy_match_percent, matched_code_percent, matched_data_percent,
                            total_code, matched_code, unmatched_code, total_data, matched_data,
                            total_functions, matched_functions, status, in_latest_seed, updated_at
                        ) VALUES (
                            :unit_name, :source_path, :base_path, :target_path, :module_name,
                            :categories, :has_base_and_target, :auto_generated, :report_complete,
                            :tier, :fuzzy_match_percent, :matched_code_percent, :matched_data_percent,
                            :total_code, :matched_code, :unmatched_code, :total_data, :matched_data,
                            :total_functions, :matched_functions, :status, 1, :updated_at
                        )
                        """,
                        {**u, "status": initial_status, "updated_at": now},
                    )
                    _log_event(
                        c,
                        ts=now,
                        unit_name=name,
                        action="seed",
                        note=f"tier={u['tier']} status={initial_status}",
                    )
                    stats["inserted"] += 1
                    seen_in_seed.add(name)
                    continue

                # Existing row: update only report/objdiff metadata & metrics.
                # Active work (claimed, review, done) is NEVER clobbered.
                status = row["status"]
                eligible = (
                    (not u["auto_generated"] or args.include_auto)
                    and (not args.source_backed_only or u["tier"] == 0)
                )
                in_seed_flag = 1 if (eligible or status in ("claimed", "review", "done")) else 0
                if in_seed_flag:
                    seen_in_seed.add(name)

                c.execute(
                    """
                    UPDATE units SET
                        source_path = :source_path,
                        base_path = :base_path,
                        target_path = :target_path,
                        module_name = :module_name,
                        categories = :categories,
                        has_base_and_target = :has_base_and_target,
                        auto_generated = :auto_generated,
                        report_complete = :report_complete,
                        tier = :tier,
                        fuzzy_match_percent = :fuzzy_match_percent,
                        matched_code_percent = :matched_code_percent,
                        matched_data_percent = :matched_data_percent,
                        total_code = :total_code,
                        matched_code = :matched_code,
                        unmatched_code = :unmatched_code,
                        total_data = :total_data,
                        matched_data = :matched_data,
                        total_functions = :total_functions,
                        matched_functions = :matched_functions,
                        in_latest_seed = :in_latest_seed,
                        updated_at = :updated_at
                    WHERE unit_name = :unit_name
                    """,
                    {**u, "in_latest_seed": in_seed_flag, "updated_at": now},
                )
                stats["updated"] += 1

                if status in ("claimed", "review", "done"):
                    stats["preserved_active"] += 1
                elif status == "open" and u["report_complete"]:
                    c.execute(
                        "UPDATE units SET status = 'done', "
                        "note = COALESCE(note, 'completed in report'), updated_at = ? "
                        "WHERE unit_name = ? AND status = 'open'",
                        (now, name),
                    )
                    _log_event(
                        c,
                        ts=now,
                        unit_name=name,
                        action="reseed_complete",
                        note="marked done from report",
                    )
                    stats["marked_done"] += 1

            # Mark vanished rows inactive without deleting or clobbering state.
            for name, row in existing.items():
                if name not in seen_in_seed and row["in_latest_seed"] == 1:
                    c.execute(
                        "UPDATE units SET in_latest_seed = 0, updated_at = ? WHERE unit_name = ?",
                        (now, name),
                    )
                    stats["marked_removed"] += 1

            meta_updates = {
                "last_seeded_at": str(now),
                "report_path": str(report_path),
                "objdiff_path": used_objdiff,
                "report_measures": json.dumps(top_measures),
                "report_categories": json.dumps(cat_measures),
            }
            for k, v in meta_updates.items():
                c.execute(
                    "INSERT INTO meta (key, value) VALUES (?, ?) "
                    "ON CONFLICT(key) DO UPDATE SET value = excluded.value",
                    (k, v),
                )
            return {
                "db": str(args.db),
                "report": str(report_path),
                "objdiff": used_objdiff or None,
                "seeded_at": _fmt_ts(now),
                "counts": stats,
            }

        return _run_write_tx(conn, tx)
    finally:
        conn.close()


def _row_to_dict(row: sqlite3.Row, now: float) -> dict[str, Any]:
    lease_expires_at = row["lease_expires_at"]
    is_expired = (
        row["status"] == "claimed"
        and lease_expires_at is not None
        and lease_expires_at <= now
    )
    return {
        "unit_name": row["unit_name"],
        "status": "expired" if is_expired else row["status"],
        "tier": row["tier"],
        "has_base_and_target": bool(row["has_base_and_target"]),
        "source_path": row["source_path"],
        "base_path": row["base_path"],
        "target_path": row["target_path"],
        "module_name": row["module_name"],
        "categories": json.loads(row["categories"] or "[]"),
        "report_complete": bool(row["report_complete"]),
        "fuzzy_match_percent": round(row["fuzzy_match_percent"], 2),
        "matched_code_percent": round(row["matched_code_percent"], 2),
        "matched_code": row["matched_code"],
        "total_code": row["total_code"],
        "unmatched_code": row["unmatched_code"],
        "matched_functions": row["matched_functions"],
        "total_functions": row["total_functions"],
        "owner": row["owner"],
        "claimed_at": _fmt_ts(row["claimed_at"]),
        "lease_expires_at": _fmt_ts(lease_expires_at),
        "expires_in_seconds": (
            round(lease_expires_at - now, 2) if lease_expires_at is not None else None
        ),
        "submitted_at": _fmt_ts(row["submitted_at"]),
        "attempt_count": row["attempt_count"],
        "in_latest_seed": bool(row["in_latest_seed"]),
        "note": row["note"],
    }


def cmd_status(args: argparse.Namespace) -> dict[str, Any]:
    conn = _connect(Path(args.db), read_only=True)
    try:
        now = time.time()
        meta = {r["key"]: r["value"] for r in conn.execute("SELECT key, value FROM meta")}

        summary = {
            "total": conn.execute("SELECT COUNT(*) FROM units").fetchone()[0],
            "open": conn.execute(
                "SELECT COUNT(*) FROM units WHERE status = 'open' AND in_latest_seed = 1"
            ).fetchone()[0],
            "open_preferred": conn.execute(
                "SELECT COUNT(*) FROM units WHERE status = 'open' AND in_latest_seed = 1 AND tier = 0"
            ).fetchone()[0],
            "open_other": conn.execute(
                "SELECT COUNT(*) FROM units WHERE status = 'open' AND in_latest_seed = 1 AND tier > 0"
            ).fetchone()[0],
            "claimed_active": conn.execute(
                "SELECT COUNT(*) FROM units WHERE status = 'claimed' AND lease_expires_at > ?",
                (now,),
            ).fetchone()[0],
            "claimed_expired": conn.execute(
                "SELECT COUNT(*) FROM units WHERE status = 'claimed' AND lease_expires_at <= ?",
                (now,),
            ).fetchone()[0],
            "review": conn.execute(
                "SELECT COUNT(*) FROM units WHERE status = 'review'"
            ).fetchone()[0],
            "done": conn.execute(
                "SELECT COUNT(*) FROM units WHERE status = 'done'"
            ).fetchone()[0],
            "removed": conn.execute(
                "SELECT COUNT(*) FROM units WHERE in_latest_seed = 0"
            ).fetchone()[0],
        }

        where: list[str] = []
        params: list[Any] = []
        if args.status == "open":
            where.append("status = 'open' AND in_latest_seed = 1")
        elif args.status == "claimed":
            where.append("status = 'claimed' AND lease_expires_at > ?")
            params.append(now)
        elif args.status == "expired":
            where.append("status = 'claimed' AND lease_expires_at <= ?")
            params.append(now)
        elif args.status in ("review", "done"):
            where.append("status = ?")
            params.append(args.status)

        if args.category:
            where.append("EXISTS (SELECT 1 FROM json_each(units.categories) WHERE value = ?)")
            params.append(args.category)

        active_rows = conn.execute(
            "SELECT * FROM units WHERE status IN ('claimed', 'review') "
            "ORDER BY status, lease_expires_at, unit_name"
        ).fetchall()

        listed_units: list[dict[str, Any]] = []
        if args.status or args.category or args.limit is not None:
            limit = args.limit if args.limit is not None else 25
            clause = ("WHERE " + " AND ".join(where)) if where else ""
            rows = conn.execute(
                f"SELECT * FROM units {clause} "
                "ORDER BY tier ASC, attempt_count ASC, fuzzy_match_percent DESC, "
                "unmatched_code ASC, unit_name ASC LIMIT ?",
                (*params, limit),
            ).fetchall()
            listed_units = [_row_to_dict(r, now) for r in rows]

        events: list[dict[str, Any]] = []
        if args.events and args.events > 0:
            ev_rows = conn.execute(
                "SELECT id, ts, unit_name, action, worker, note "
                "FROM events ORDER BY id DESC LIMIT ?",
                (args.events,),
            ).fetchall()
            events = [
                {
                    "id": r["id"],
                    "ts": _fmt_ts(r["ts"]),
                    "unit_name": r["unit_name"],
                    "action": r["action"],
                    "worker": r["worker"],
                    "note": r["note"],
                }
                for r in ev_rows
            ]

        report_measures = json.loads(meta.get("report_measures", "{}"))
        last_seeded_raw = meta.get("last_seeded_at")
        return {
            "db": str(args.db),
            "last_seeded_at": _fmt_ts(float(last_seeded_raw)) if last_seeded_raw else None,
            "summary": summary,
            "report_coverage": report_measures,
            "active_and_review": [_row_to_dict(r, now) for r in active_rows],
            "units": listed_units,
            "events": events,
        }
    finally:
        conn.close()


def cmd_claim(args: argparse.Namespace) -> dict[str, Any]:
    worker = args.worker.strip()
    if not worker:
        raise QueueError("--worker must be non-empty")
    if not math.isfinite(args.lease) or args.lease <= 0:
        raise QueueError("--lease must be greater than 0")

    conn = _connect(Path(args.db), read_only=False)
    try:
        _ensure_schema(conn)

        def tx(c: sqlite3.Connection) -> dict[str, Any]:
            now = time.time()
            expires_at = now + args.lease
            reaped = _expire_stale_leases(c, now)

            if args.unit:
                row = c.execute(
                    "SELECT * FROM units WHERE unit_name = ?",
                    (args.unit,),
                ).fetchone()
                if row is None:
                    raise QueueError(f"unit not found: {args.unit}")
                if row["in_latest_seed"] == 0:
                    raise QueueError(f"unit is not in the latest seed: {args.unit}")
                if row["status"] != "open":
                    raise QueueError(
                        f"unit {args.unit} is not claimable (status={row['status']}, owner={row['owner']})"
                    )
            else:
                where = ["status = 'open'", "in_latest_seed = 1"]
                params: list[Any] = []
                if args.source_backed_only:
                    where.append("tier = 0")
                if args.category:
                    where.append(
                        "EXISTS (SELECT 1 FROM json_each(units.categories) WHERE value = ?)"
                    )
                    params.append(args.category)
                row = c.execute(
                    f"SELECT * FROM units WHERE {' AND '.join(where)} "
                    "ORDER BY tier ASC, attempt_count ASC, fuzzy_match_percent DESC, "
                    "unmatched_code ASC, unit_name ASC LIMIT 1",
                    params,
                ).fetchone()
                if row is None:
                    raise QueueError("no claimable units available", exit_code=2)

            token = secrets.token_hex(16)
            unit_name = row["unit_name"]
            cur = c.execute(
                "UPDATE units "
                "SET status = 'claimed', owner = ?, lease_token = ?, "
                "    claimed_at = ?, lease_expires_at = ?, "
                "    attempt_count = attempt_count + 1, "
                "    note = COALESCE(?, note), updated_at = ? "
                "WHERE unit_name = ? AND status = 'open'",
                (worker, token, now, expires_at, args.note, now, unit_name),
            )
            if cur.rowcount != 1:
                raise QueueError(f"concurrent modification while claiming {unit_name}")

            _log_event(
                c,
                ts=now,
                unit_name=unit_name,
                action="claim",
                worker=worker,
                lease_token=token,
                note=args.note,
            )
            updated = c.execute(
                "SELECT * FROM units WHERE unit_name = ?",
                (unit_name,),
            ).fetchone()
            out = _row_to_dict(updated, now)
            out["lease_token"] = token
            out["reaped_expired"] = reaped
            return out

        return _run_write_tx(conn, tx)
    finally:
        conn.close()


def _validate_active_lease(
    conn: sqlite3.Connection, unit_name: str, token: str, now: float
) -> sqlite3.Row:
    row = conn.execute(
        "SELECT * FROM units WHERE unit_name = ?",
        (unit_name,),
    ).fetchone()
    if row is None:
        raise QueueError(f"unit not found: {unit_name}")
    if row["status"] != "claimed":
        raise QueueError(
            f"rejected: unit {unit_name} is not actively claimed (status={row['status']})"
        )
    current_token = row["lease_token"] or ""
    if not token.isascii() or not secrets.compare_digest(current_token, token):
        raise QueueError(
            f"rejected: stale or invalid lease token for {unit_name} (current owner={row['owner']})"
        )
    if row["lease_expires_at"] is None or row["lease_expires_at"] <= now:
        raise QueueError(f"rejected: lease expired for {unit_name}")
    return row


def cmd_renew(args: argparse.Namespace) -> dict[str, Any]:
    if not math.isfinite(args.lease) or args.lease <= 0:
        raise QueueError("--lease must be greater than 0")
    conn = _connect(Path(args.db), read_only=False)
    try:
        _ensure_schema(conn)

        def tx(c: sqlite3.Connection) -> dict[str, Any]:
            now = time.time()
            new_expiry = now + args.lease
            row = _validate_active_lease(c, args.unit, args.token, now)
            cur = c.execute(
                "UPDATE units SET lease_expires_at = ?, updated_at = ? "
                "WHERE unit_name = ? AND status = 'claimed' AND lease_token = ? AND lease_expires_at > ?",
                (new_expiry, now, args.unit, args.token, now),
            )
            if cur.rowcount != 1:
                raise QueueError(f"rejected: lease changed concurrently for {args.unit}")
            _log_event(
                c,
                ts=now,
                unit_name=args.unit,
                action="renew",
                worker=row["owner"],
                lease_token=args.token,
                note=f"lease={args.lease}s",
            )
            updated = c.execute(
                "SELECT * FROM units WHERE unit_name = ?", (args.unit,)
            ).fetchone()
            out = _row_to_dict(updated, now)
            out["lease_token"] = args.token
            return out

        return _run_write_tx(conn, tx)
    finally:
        conn.close()


def cmd_release(args: argparse.Namespace) -> dict[str, Any]:
    conn = _connect(Path(args.db), read_only=False)
    try:
        _ensure_schema(conn)

        def tx(c: sqlite3.Connection) -> dict[str, Any]:
            now = time.time()
            row = _validate_active_lease(c, args.unit, args.token, now)
            cur = c.execute(
                "UPDATE units "
                "SET status = 'open', owner = NULL, lease_token = NULL, "
                "    claimed_at = NULL, lease_expires_at = NULL, "
                "    note = COALESCE(?, note), updated_at = ? "
                "WHERE unit_name = ? AND status = 'claimed' AND lease_token = ? AND lease_expires_at > ?",
                (args.reason, now, args.unit, args.token, now),
            )
            if cur.rowcount != 1:
                raise QueueError(f"rejected: lease changed concurrently for {args.unit}")
            _log_event(
                c,
                ts=now,
                unit_name=args.unit,
                action="release",
                worker=row["owner"],
                lease_token=args.token,
                note=args.reason,
            )
            updated = c.execute(
                "SELECT * FROM units WHERE unit_name = ?", (args.unit,)
            ).fetchone()
            return _row_to_dict(updated, now)

        return _run_write_tx(conn, tx)
    finally:
        conn.close()


def cmd_submit(args: argparse.Namespace) -> dict[str, Any]:
    conn = _connect(Path(args.db), read_only=False)
    try:
        _ensure_schema(conn)

        def tx(c: sqlite3.Connection) -> dict[str, Any]:
            now = time.time()
            row = _validate_active_lease(c, args.unit, args.token, now)
            cur = c.execute(
                "UPDATE units "
                "SET status = 'review', lease_token = NULL, lease_expires_at = NULL, "
                "    submitted_at = ?, note = COALESCE(?, note), updated_at = ? "
                "WHERE unit_name = ? AND status = 'claimed' AND lease_token = ? AND lease_expires_at > ?",
                (now, args.note, now, args.unit, args.token, now),
            )
            if cur.rowcount != 1:
                raise QueueError(f"rejected: lease changed concurrently for {args.unit}")
            _log_event(
                c,
                ts=now,
                unit_name=args.unit,
                action="submit",
                worker=row["owner"],
                lease_token=args.token,
                note=args.note,
            )
            updated = c.execute(
                "SELECT * FROM units WHERE unit_name = ?", (args.unit,)
            ).fetchone()
            return _row_to_dict(updated, now)

        return _run_write_tx(conn, tx)
    finally:
        conn.close()


def cmd_approve(args: argparse.Namespace) -> dict[str, Any]:
    conn = _connect(Path(args.db), read_only=False)
    try:
        _ensure_schema(conn)

        def tx(c: sqlite3.Connection) -> dict[str, Any]:
            now = time.time()
            row = c.execute(
                "SELECT * FROM units WHERE unit_name = ?", (args.unit,)
            ).fetchone()
            if row is None:
                raise QueueError(f"unit not found: {args.unit}")
            if row["status"] != "review":
                raise QueueError(
                    f"rejected: unit {args.unit} is not in review (status={row['status']})"
                )
            c.execute(
                "UPDATE units SET status = 'done', note = COALESCE(?, note), updated_at = ? "
                "WHERE unit_name = ? AND status = 'review'",
                (args.note, now, args.unit),
            )
            _log_event(
                c,
                ts=now,
                unit_name=args.unit,
                action="approve",
                worker=args.reviewer,
                note=args.note,
            )
            updated = c.execute(
                "SELECT * FROM units WHERE unit_name = ?", (args.unit,)
            ).fetchone()
            return _row_to_dict(updated, now)

        return _run_write_tx(conn, tx)
    finally:
        conn.close()


def cmd_reopen(args: argparse.Namespace) -> dict[str, Any]:
    conn = _connect(Path(args.db), read_only=False)
    try:
        _ensure_schema(conn)

        def tx(c: sqlite3.Connection) -> dict[str, Any]:
            now = time.time()
            row = c.execute(
                "SELECT * FROM units WHERE unit_name = ?", (args.unit,)
            ).fetchone()
            if row is None:
                raise QueueError(f"unit not found: {args.unit}")
            if row["status"] not in ("review", "done"):
                raise QueueError(
                    f"rejected: can only reopen units in review or done (status={row['status']})"
                )
            c.execute(
                "UPDATE units "
                "SET status = 'open', owner = NULL, submitted_at = NULL, "
                "    note = COALESCE(?, note), updated_at = ? "
                "WHERE unit_name = ? AND status IN ('review', 'done')",
                (args.reason, now, args.unit),
            )
            _log_event(
                c,
                ts=now,
                unit_name=args.unit,
                action="reopen",
                worker=args.reviewer,
                note=args.reason,
            )
            updated = c.execute(
                "SELECT * FROM units WHERE unit_name = ?", (args.unit,)
            ).fetchone()
            return _row_to_dict(updated, now)

        return _run_write_tx(conn, tx)
    finally:
        conn.close()


def cmd_reap(args: argparse.Namespace) -> dict[str, Any]:
    conn = _connect(Path(args.db), read_only=False)
    try:
        _ensure_schema(conn)
        reaped = _run_write_tx(conn, lambda c: _expire_stale_leases(c, time.time()))
        return {"db": str(args.db), "reaped_count": len(reaped), "reaped_units": reaped}
    finally:
        conn.close()


def _print_human(command: str, data: dict[str, Any]) -> None:
    if command in ("seed", "reseed"):
        c = data["counts"]
        print(f"Seeded {data['db']} from {data['report']}")
        if data["objdiff"]:
            print(f"  objdiff: {data['objdiff']}")
        print(
            "  counts: "
            f"inserted={c['inserted']} updated={c['updated']} "
            f"preserved_active={c['preserved_active']} marked_done={c['marked_done']} "
            f"marked_removed={c['marked_removed']} skipped_complete={c['skipped_complete']} "
            f"skipped_filtered={c['skipped_filtered']}"
        )
        return

    if command == "status":
        s = data["summary"]
        print(f"Queue: {data['db']}")
        if data["last_seeded_at"]:
            print(f"  last_seeded: {data['last_seeded_at']}")
        print(
            f"  units: open={s['open']} (source_backed_base_target={s['open_preferred']}, "
            f"other={s['open_other']}), claimed={s['claimed_active']}, "
            f"expired={s['claimed_expired']}, review={s['review']}, "
            f"done={s['done']}, removed={s['removed']}"
        )
        cov = data.get("report_coverage") or {}
        if cov:
            mc = cov.get("matched_code_percent", 0.0)
            cc = cov.get("complete_code_percent", 0.0)
            cu = cov.get("complete_units", 0)
            tu = cov.get("total_units", 0)
            mf = cov.get("matched_functions", 0)
            tf = cov.get("total_functions", 0)
            print(
                f"  source_coverage (report): matched_code={mc:.2f}%, "
                f"linked_complete_code={cc:.2f}%, complete_units={cu}/{tu}, "
                f"matched_functions={mf}/{tf}"
            )
            print("  note: passing rebuild (build.sha1) is tracked separately from source coverage")
        if data["active_and_review"]:
            print("  active/review:")
            for item in data["active_and_review"]:
                exp = (
                    f" expires_in={item['expires_in_seconds']}s"
                    if item["status"] in ("claimed", "expired")
                    else ""
                )
                note = f" note={item['note']!r}" if item["note"] else ""
                print(
                    f"    [{item['status']}] {item['unit_name']} owner={item['owner']}{exp}{note}"
                )
        if data["units"]:
            print("  units list:")
            for item in data["units"]:
                src = item["source_path"] or "-"
                print(
                    f"    [{item['status']}] tier={item['tier']} "
                    f"fuzzy={item['fuzzy_match_percent']:6.2f}% "
                    f"unmatched={item['unmatched_code']:6d}B "
                    f"{item['unit_name']} ({src})"
                )
        if data["events"]:
            print("  recent events:")
            for ev in data["events"]:
                who = f" worker={ev['worker']}" if ev["worker"] else ""
                note = f" note={ev['note']!r}" if ev["note"] else ""
                print(f"    {ev['ts']} {ev['action']} {ev['unit_name']}{who}{note}")
        return

    if command == "claim":
        print(f"unit: {data['unit_name']}")
        print(f"token: {data['lease_token']}")
        print(f"worker: {data['owner']}")
        print(f"lease_expires_at: {data['lease_expires_at']}")
        print(f"tier: {data['tier']} (base+target={data['has_base_and_target']})")
        print(f"source_path: {data['source_path'] or '-'}")
        print(f"base_path: {data['base_path'] or '-'}")
        print(f"target_path: {data['target_path'] or '-'}")
        print(
            f"progress: fuzzy={data['fuzzy_match_percent']:.2f}% "
            f"code={data['matched_code']}/{data['total_code']}B "
            f"funcs={data['matched_functions']}/{data['total_functions']}"
        )
        return

    if command == "reap":
        print(f"Reaped {data['reaped_count']} expired lease(s)")
        for name in data["reaped_units"]:
            print(f"  {name}")
        return

    # renew, release, submit, approve, reopen
    extra = f" expires={data['lease_expires_at']}" if command == "renew" else ""
    note = f" note={data['note']!r}" if data.get("note") else ""
    print(f"{command}: {data['unit_name']} -> status={data['status']}{extra}{note}")


def _build_parser() -> argparse.ArgumentParser:
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument(
        "--db",
        default=argparse.SUPPRESS,
        help=f"SQLite database path (default: {DEFAULT_DB})",
    )
    common.add_argument(
        "--json",
        action="store_true",
        default=argparse.SUPPRESS,
        help="Emit JSON output",
    )

    parser = argparse.ArgumentParser(
        prog="work_queue.py",
        description="Local transactional SQLite work queue for MKW translation units.",
    )
    parser.add_argument("--db", default=str(DEFAULT_DB), help=f"SQLite DB path (default: {DEFAULT_DB})")
    parser.add_argument("--json", action="store_true", default=False, help="Emit JSON output")

    sub = parser.add_subparsers(dest="command", required=True)

    for name, help_text in (
        ("seed", "Seed or safely reseed queue from report.json and objdiff.json"),
        ("reseed", "Alias for seed (safe reseed without clobbering active work)"),
    ):
        p = sub.add_parser(name, parents=[common], help=help_text)
        p.add_argument("--report", default=str(DEFAULT_REPORT), help="Path to objdiff report.json")
        p.add_argument(
            "--objdiff",
            default=None,
            help=f"Path to objdiff.json (default if present: {DEFAULT_OBJDIFF})",
        )
        p.add_argument(
            "--no-objdiff",
            action="store_true",
            help="Skip cross-referencing objdiff.json",
        )
        p.add_argument(
            "--source-backed-only",
            action="store_true",
            help="Only insert incomplete source-backed units with both base_path and target_path",
        )
        p.add_argument(
            "--include-auto",
            action="store_true",
            help="Also insert auto_generated split units (lowest priority tier)",
        )
        p.add_argument(
            "--include-complete",
            action="store_true",
            help="Also record already-complete report units as status=done",
        )

    p_status = sub.add_parser("status", parents=[common], help="Show queue and coverage status")
    p_status.add_argument(
        "--status",
        choices=("open", "claimed", "expired", "review", "done"),
        help="Filter listed units by state",
    )
    p_status.add_argument("--category", help="Filter listed units by progress category")
    p_status.add_argument("--limit", type=int, default=None, help="Max units to list")
    p_status.add_argument("--events", type=int, default=0, help="Show N most recent events")

    p_claim = sub.add_parser("claim", parents=[common], help="Atomically claim a translation unit")
    p_claim.add_argument("--worker", required=True, help="Worker identifier")
    p_claim.add_argument(
        "--lease",
        type=float,
        default=DEFAULT_LEASE_SECONDS,
        help=f"Lease duration in seconds (default: {int(DEFAULT_LEASE_SECONDS)})",
    )
    p_claim.add_argument("--unit", help="Claim a specific unit name")
    p_claim.add_argument("--category", help="Filter claim candidates by progress category")
    p_claim.add_argument(
        "--source-backed-only",
        action="store_true",
        help="Only claim tier-0 source-backed units with both base_path and target_path",
    )
    p_claim.add_argument("--note", help="Optional note recorded with the claim")

    p_renew = sub.add_parser("renew", parents=[common], help="Extend an active lease")
    p_renew.add_argument("--unit", required=True, help="Unit name")
    p_renew.add_argument("--token", required=True, help="Active lease token")
    p_renew.add_argument(
        "--lease",
        type=float,
        default=DEFAULT_LEASE_SECONDS,
        help=f"New lease duration in seconds from now (default: {int(DEFAULT_LEASE_SECONDS)})",
    )

    p_release = sub.add_parser("release", parents=[common], help="Release a claimed unit back to open")
    p_release.add_argument("--unit", required=True, help="Unit name")
    p_release.add_argument("--token", required=True, help="Active lease token")
    p_release.add_argument("--reason", help="Optional release reason")

    p_submit = sub.add_parser("submit", parents=[common], help="Submit a claimed unit for review")
    p_submit.add_argument("--unit", required=True, help="Unit name")
    p_submit.add_argument("--token", required=True, help="Active lease token")
    p_submit.add_argument("--note", help="Optional summary or verification note")

    p_approve = sub.add_parser("approve", parents=[common], help="Mark a reviewed unit done")
    p_approve.add_argument("--unit", required=True, help="Unit name")
    p_approve.add_argument("--reviewer", help="Reviewer identifier")
    p_approve.add_argument("--note", help="Optional approval note")

    p_reopen = sub.add_parser("reopen", parents=[common], help="Return a review/done unit to open")
    p_reopen.add_argument("--unit", required=True, help="Unit name")
    p_reopen.add_argument("--reviewer", help="Reviewer identifier")
    p_reopen.add_argument("--reason", help="Optional reason for reopening")

    sub.add_parser("reap", parents=[common], help="Return all expired leases to open")

    return parser


def main(argv: list[str] | None = None) -> int:
    parser = _build_parser()
    args = parser.parse_args(argv)

    dispatch = {
        "seed": cmd_seed,
        "reseed": cmd_seed,
        "status": cmd_status,
        "claim": cmd_claim,
        "renew": cmd_renew,
        "release": cmd_release,
        "submit": cmd_submit,
        "approve": cmd_approve,
        "reopen": cmd_reopen,
        "reap": cmd_reap,
    }
    try:
        result = dispatch[args.command](args)
    except QueueError as exc:
        if args.json:
            print(json.dumps({"error": str(exc)}, indent=2), file=sys.stderr)
        else:
            print(f"error: {exc}", file=sys.stderr)
        return exc.exit_code

    if args.json:
        print(json.dumps(result, indent=2))
    else:
        _print_human(args.command, result)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
