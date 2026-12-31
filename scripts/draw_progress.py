#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Draw docs/progress.svg and refresh the progress table in README.md from an objdiff report.

Usage: python3 scripts/draw_progress.py build/RMCP01/report.json
"""
import argparse
import hashlib
import json
import math
from pathlib import Path
import random
import re
import subprocess
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parent.parent
IMAGE = ROOT / "docs" / "progress.svg"
README = ROOT / "README.md"

WIDTH = 844
SKY_HEIGHT = 144
PROGRESS_HEIGHT = 530
FINISH_HEIGHT = 224

ROAD_START = 20.0
ROAD_END = 824.0
ROAD_SPAN = ROAD_END - ROAD_START  # 804px
CHECKER_WIDTH = 23.0
CHECKER_START = ROAD_END - CHECKER_WIDTH  # 801px
PANE_STEP = 23.0

BACKGROUND = "#0b0c21"
TEXT = "#fffaff"
MUTED = "#cbcbe6"
LINKED = "#9281ff"
MATCHED = "#5045ac"
REMAINING = "#292948"
LEGEND_BORDER = "#65658b"

FONT_SANS = "'Avenir Next','Segoe UI',-apple-system,BlinkMacSystemFont,Helvetica,Arial,sans-serif"
FONT_MONO = "ui-monospace,SFMono-Regular,'SF Mono',Menlo,Consolas,monospace"

ARC_STOPS = (
    "#bf61fc", "#6668fb", "#32abff", "#52e6de", "#a2fbac",
    "#ffea80", "#ff995c", "#ff5f87", "#e16cf9", "#7869fa", "#6fceff",
)

EXPECTED_HASHES = (
    ("main.dol", "main.dol", "ac7d72448630ade7655fc8bc5fd7a6543cb53a49"),
    ("StaticR.rel", "StaticR/StaticR.rel", "887bcc076781f5b005cc317a6e3cc8fd5f911300"),
)

SUBSYSTEM_LABELS = {
    "ui": "Interface",
    "rvl": "Wii SDK",
    "geo": "Course objects",
    "nw4r": "NW4R",
    "driver": "Drivers",
    "system": "System",
    "effect": "Effects",
    "kart": "Karts",
    "gamespy": "GameSpy",
    "item": "Items",
    "net": "Network",
    "dwc": "DWC",
    "enemy": "AI",
    "nw4hbm": "Home menu",
    "field": "Course",
    "egg": "EGG",
    "sound": "Sound",
    "rfl": "Mii",
    "battle": "Battle",
    "race": "Race",
    "camera": "Camera",
    "model": "Models",
    "host_system": "Host",
    "MetroTRK": "MetroTRK",
    "MSL": "MSL",
    "MSL_xeno": "MSL",
}

CATEGORIES = [
    ("game", "Game code"),
    ("sdk", "Wii SDK"),
    ("egg", "EGG engine"),
    ("nw4r", "NintendoWare"),
]
TABLE = re.compile(r"(<!-- progress:start -->\n).*?(<!-- progress:end -->)", re.S)


def number(measures, key):
    return int(measures.get(key, 0) or 0)


def format_percent(numerator, denominator, *, compact_complete=False):
    """Format a ratio as a percentage without ever rounding an incomplete ratio up to 100%."""
    if denominator <= 0 or numerator <= 0:
        return "0.00%"
    if numerator >= denominator:
        return "100%" if compact_complete else "100.00%"
    hundredths = min(9999, (numerator * 10000) // denominator)
    return f"{hundredths // 100}.{hundredths % 100:02d}%"


def sha1_file(path):
    return hashlib.sha1(path.read_bytes()).hexdigest()


def resolve_verified_hashes(report, *, explicit_hashes=None, build_dir=None):
    """Return {label: sha1} only when every expected RMCP01 binary hash is present and verified."""
    candidates = {}
    if isinstance(report.get("verified_hashes"), dict):
        for k, v in report["verified_hashes"].items():
            if isinstance(v, str):
                candidates[k] = v.strip().lower()
    if build_dir is not None:
        for label, rel_path, _ in EXPECTED_HASHES:
            target = build_dir / rel_path
            if target.is_file():
                candidates[label] = sha1_file(target).lower()
    if explicit_hashes:
        for k, v in explicit_hashes.items():
            candidates[k] = v.strip().lower()

    verified = {}
    for label, _, expected in EXPECTED_HASHES:
        actual = candidates.get(label)
        if actual != expected:
            return None
        verified[label] = actual
    return verified


def is_fully_complete(report, verified_hashes):
    """True only when all code is linked from source, fully matched, and build hashes are verified."""
    if not verified_hashes:
        return False
    measures = report.get("measures") or {}
    total = number(measures, "total_code")
    linked = number(measures, "complete_code")
    matched = number(measures, "matched_code")
    if total <= 0 or linked != total or matched != total:
        return False
    units = report.get("units") or []
    code_units = [u for u in units if number(u.get("measures") or {}, "total_code") > 0]
    if code_units:
        for unit in code_units:
            um = unit.get("measures") or {}
            u_total = number(um, "total_code")
            u_matched = number(um, "matched_code")
            meta = unit.get("metadata") or {}
            if not meta.get("complete") or u_matched != u_total:
                return False
    return True


def _add_rect_path(buckets, color, x, y, w, h):
    buckets.setdefault(color, []).append(f"M{x} {y}h{w}v{h}h-{w}z")


def _add_shine(buckets, x, y, r, color):
    for k in range(-r, r + 1):
        w = int(0.45 * r * (1 - abs(k) / r) ** 3)
        _add_rect_path(buckets, color, x - w, y + k, 2 * w + 1, 1)
        _add_rect_path(buckets, color, x + k, y - w, 1, 2 * w + 1)


def _road_center(x):
    return 138.0 + 5.0 * math.sin((x - 24.0) * 0.013)


def _road_radius(x):
    return 10.0 + 1.8 * math.sin(x * 0.022)


def _road_pt(side, v):
    """Map slanted road coordinates (side = x + 5*v, v in [-1, 1]) to (x, y)."""
    x = side - 5.0 * v
    y = _road_center(x) + v * _road_radius(x)
    return x, y


def _ribbon_path(s0, s1, v0=-1.0, v1=1.0, steps=None):
    """Build a closed curved SVG path bounded by exact slanted seams side=s0 and side=s1."""
    if s1 <= s0:
        return ""
    if steps is None:
        steps = max(2, min(80, int(math.ceil((s1 - s0) / 8.0))))
    top = [_road_pt(s0 + (s1 - s0) * i / steps, v0) for i in range(steps + 1)]
    bot = [_road_pt(s0 + (s1 - s0) * i / steps, v1) for i in range(steps, -1, -1)]
    pts = top + bot
    head = f"M{pts[0][0]:.2f} {pts[0][1]:.2f}"
    body = "".join(f"L{px:.2f} {py:.2f}" for px, py in pts[1:])
    return head + body + "Z"


def _rail_polyline(s0, s1, sign, offset_px=2.4, steps=None):
    """Build a curved stroke path floating offset_px outside the top (sign=-1) or bottom (sign=+1) road edge."""
    if s1 <= s0:
        return ""
    if steps is None:
        steps = max(2, min(80, int(math.ceil((s1 - s0) / 8.0))))
    pts = []
    for i in range(steps + 1):
        s = s0 + (s1 - s0) * i / steps
        x = s - 5.0 * sign
        y = _road_center(x) + sign * (_road_radius(x) + offset_px)
        pts.append((x, y))
    return f"M{pts[0][0]:.2f} {pts[0][1]:.2f}" + "".join(f"L{px:.2f} {py:.2f}" for px, py in pts[1:])


def _defs_section(marker, done):
    """Build SVG <defs> for sky sunset horizon, curved iridescent glass gradients, blurs, and tile sheen."""
    # Iridescent arc gradient stops mapped across [ROAD_START, x_grad_end]
    x_end = ROAD_END if done else max(ROAD_START + 1.0, marker)
    arc_stops = "".join(
        f'<stop offset="{i / (len(ARC_STOPS) - 1) * 100:.2f}%" stop-color="{c}"/>'
        for i, c in enumerate(ARC_STOPS)
    )
    # Slightly darker-at-edges vertical sky base (0.59x of design.py rows), plus warm center horizon radial glow
    # Soft midnight-to-violet sky matching Mario Circuit Peach's Castle night backdrop
    sky_base_stops = (
        '<stop offset="0%" stop-color="#040618"/>'
        '<stop offset="28%" stop-color="#0c0a29"/>'
        '<stop offset="56%" stop-color="#2c1656"/>'
        '<stop offset="78%" stop-color="#652f7e"/>'
        '<stop offset="100%" stop-color="#763883"/>'
    )
    # Soft centered violet-magenta horizon glow behind Peach's Castle silhouette
    sky_horizon_stops = (
        '<stop offset="0%" stop-color="#8b3ab8" stop-opacity="0.78"/>'
        '<stop offset="40%" stop-color="#5d2994" stop-opacity="0.48"/>'
        '<stop offset="74%" stop-color="#2c1659" stop-opacity="0.20"/>'
        '<stop offset="100%" stop-color="#0b0924" stop-opacity="0"/>'
    )
    # Vertical glass profiles (lavender matched glass, smoked dark glass, specular gloss overlay)
    lav_stops = (
        '<stop offset="0%" stop-color="#b0a9fd"/>'
        '<stop offset="25%" stop-color="#927eee"/>'
        '<stop offset="52%" stop-color="#6354c3"/>'
        '<stop offset="78%" stop-color="#504199"/>'
        '<stop offset="100%" stop-color="#9587ec"/>'
    )
    dark_glass_stops = (
        '<stop offset="0%" stop-color="#514f89"/>'
        '<stop offset="25%" stop-color="#343267"/>'
        '<stop offset="52%" stop-color="#23234a"/>'
        '<stop offset="78%" stop-color="#1d1b3b"/>'
        '<stop offset="100%" stop-color="#353561"/>'
    )
    # Specular vertical glass sheen layered over rainbow panes
    glass_sheen_stops = (
        '<stop offset="0%" stop-color="#ffffff" stop-opacity="0.56"/>'
        '<stop offset="9%" stop-color="#ffffff" stop-opacity="0.32"/>'
        '<stop offset="22%" stop-color="#ffffff" stop-opacity="0.16"/>'
        '<stop offset="46%" stop-color="#0b0920" stop-opacity="0.06"/>'
        '<stop offset="74%" stop-color="#09071c" stop-opacity="0.22"/>'
        '<stop offset="90%" stop-color="#ffffff" stop-opacity="0.18"/>'
        '<stop offset="100%" stop-color="#ffffff" stop-opacity="0.42"/>'
    )
    # Subsystem tile subtle top-to-bottom lighting gradients (matching design.py sheen)
    tile_grads = (
        '<linearGradient id="tLinked" x1="0" y1="0" x2="0" y2="1">'
        '<stop offset="0%" stop-color="#a293ff"/><stop offset="100%" stop-color="#8473f0"/></linearGradient>'
        '<linearGradient id="tMatched" x1="0" y1="0" x2="0" y2="1">'
        '<stop offset="0%" stop-color="#5b4fbc"/><stop offset="100%" stop-color="#453b99"/></linearGradient>'
        '<linearGradient id="tRemain" x1="0" y1="0" x2="0" y2="1">'
        '<stop offset="0%" stop-color="#303054"/><stop offset="100%" stop-color="#22223e"/></linearGradient>'
    )
    return "\n".join([
        f'<linearGradient id="skyBase" x1="0" y1="0" x2="0" y2="1">{sky_base_stops}</linearGradient>',
        f'<radialGradient id="skyHorizon" cx="422" cy="96" rx="300" ry="76" gradientUnits="userSpaceOnUse">{sky_horizon_stops}</radialGradient>',
        f'<linearGradient id="arcGrad" x1="{ROAD_START:.1f}" y1="126" x2="{x_end:.1f}" y2="148" gradientUnits="userSpaceOnUse">{arc_stops}</linearGradient>',
        f'<linearGradient id="lavGlass" x1="0" y1="123" x2="0" y2="154" gradientUnits="userSpaceOnUse">{lav_stops}</linearGradient>',
        f'<linearGradient id="darkGlass" x1="0" y1="123" x2="0" y2="154" gradientUnits="userSpaceOnUse">{dark_glass_stops}</linearGradient>',
        f'<linearGradient id="glassSheen" x1="0" y1="123" x2="0" y2="154" gradientUnits="userSpaceOnUse">{glass_sheen_stops}</linearGradient>',
        '<radialGradient id="starAura" cx="50%" cy="50%" r="50%">'
        '<stop offset="0%" stop-color="#ffbe55" stop-opacity="0.72"/>'
        '<stop offset="45%" stop-color="#ff8c28" stop-opacity="0.30"/>'
        '<stop offset="100%" stop-color="#ff8c28" stop-opacity="0"/></radialGradient>',
        '<radialGradient id="cupGlow" cx="50%" cy="50%" r="50%">'
        '<stop offset="0%" stop-color="#ffb33d" stop-opacity="0.48"/>'
        '<stop offset="55%" stop-color="#ffb33d" stop-opacity="0.16"/>'
        '<stop offset="100%" stop-color="#ffb33d" stop-opacity="0"/></radialGradient>',
        '<filter id="softGlow" x="-20%" y="-80%" width="140%" height="260%">'
        '<feGaussianBlur stdDeviation="5.5"/></filter>',
        '<filter id="starShadow" x="-30%" y="-30%" width="160%" height="160%">'
        '<feDropShadow dx="0" dy="1.8" stdDeviation="1.8" flood-color="#612241" flood-opacity="0.75"/></filter>',
        tile_grads,
    ])


def _hill_wave_path(height_fn, base_y=SKY_HEIGHT, step=8):
    """Build a closed rolling-hill SVG path across x=0..WIDTH down to base_y."""
    pts = [f"M0 {base_y}"]
    for x in range(0, WIDTH + step, step):
        cx = min(WIDTH, x)
        pts.append(f"L{cx} {height_fn(cx):.1f}")
    pts.append(f"L{WIDTH} {base_y}Z")
    return "".join(pts)


def _draw_sky_and_city(done):
    """Draw the starry violet Mario Circuit sky, layered hills, Peach's Castle, foreground ridge, and finish fireworks."""
    rng = random.Random(14)
    parts = [
        '<g clip-path="url(#skyClip)">',
        f'<rect x="0" y="0" width="{WIDTH}" height="{SKY_HEIGHT}" fill="url(#skyBase)"/>',
        f'<rect x="0" y="0" width="{WIDTH}" height="{SKY_HEIGHT}" fill="url(#skyHorizon)"/>',
        '<g shape-rendering="crispEdges">',
    ]

    # Full-width starfield (580 stars across 0..844, clearing only metric text boxes)
    pixel_buckets = {}
    star_palette = ("#414386", "#7461ae", "#b8c3ef", "#775da8")
    for _ in range(580):
        sx, sy = rng.randrange(WIDTH), rng.randrange(112)
        if not ((sx < 170 or sx > 682) and 18 < sy < 74):
            _add_rect_path(pixel_buckets, rng.choice(star_palette), sx, sy, 1, 1)

    glints = (
        (291, 29), (377, 18), (542, 42), (620, 19), (675, 75),
        (44, 83), (181, 15), (204, 61), (746, 10), (649, 48),
        (788, 80), (565, 12), (112, 8), (249, 58),
    )
    for gx, gy in glints:
        _add_shine(pixel_buckets, gx, gy, 3, "#fffac4")

    # Shooting stars (fade opacity rather than darkening RGB toward black)
    shooting_tail_parts = []
    for sx, sy in ((343, 45), (593, 35)):
        for i in range(1, 32):
            op = (1.0 - i / 32.0) ** 1.3 * 0.72
            shooting_tail_parts.append(
                f'<rect x="{sx + i}" y="{sy - i // 3}" width="1" height="1" fill="#dcd2ff" opacity="{op:.2f}"/>'
            )
        _add_shine(pixel_buckets, sx, sy, 2, "#eeecff")

    for color, cmds in pixel_buckets.items():
        parts.append(f'<path d="{"".join(cmds)}" fill="{color}"/>')
    parts.extend(shooting_tail_parts)
    parts.append("</g>")  # end stars crispEdges

    # Finish-only fireworks in sky (behind castle spire & hills, clear of spire & cup)
    if done:
        fw_defs = (
            (236, 49, 36, "#ffbc64"),
            (338, 31, 18, "#fb96ef"),
            (534, 35, 24, "#7df7ff"),
            (632, 46, 39, "#ff997a"),
        )
        for x0, y0, r, c in fw_defs:
            parts.append(f'<circle cx="{x0}" cy="{y0}" r="{r * 1.05:.1f}" fill="{c}" opacity="0.16" filter="url(#softGlow)"/>')
        fw_buckets = {}
        for x0, y0, r, c in fw_defs:
            for j in range(23):
                angle = 2 * math.pi * j / 23.0
                for i in range(2, 14):
                    t = i / 14.0
                    px = round(x0 + r * t * math.cos(angle), 1)
                    py = round(y0 + r * t * math.sin(angle) + t * t * 9.0, 1)
                    sz = 1.0 if i < 12 else 1.55
                    col = c if i < 13 else "#fff2ca"
                    fw_buckets.setdefault(col, []).append(f"M{px} {py}h{sz}v{sz}h-{sz}z")
        for fwc, fwcmds in fw_buckets.items():
            parts.append(f'<path d="{"".join(fwcmds)}" fill="{fwc}"/>')

    # Layered rolling Mushroom Kingdom hills across full width (dipping softly behind castle center)
    def far_hill(x):
        center_dip = 11.0 * math.exp(-((x - 422.0) / 190.0) ** 2)
        return 94.0 + center_dip + 7.5 * math.sin(x * 0.023 + 0.6) + 4.5 * math.cos(x * 0.058 - 0.8)

    def mid_hill(x):
        center_dip = 6.0 * math.exp(-((x - 422.0) / 210.0) ** 2)
        return 104.0 + center_dip + 6.5 * math.sin(x * 0.031 - 1.1) + 4.0 * math.cos(x * 0.074 + 0.4)

    parts.append(f'<path d="{_hill_wave_path(far_hill)}" fill="#4c2a75"/>')
    parts.append(f'<path d="{_hill_wave_path(mid_hill)}" fill="#311c5c"/>')

    # Iconic Mario Circuit rounded pill-hills flanking Peach's Castle
    pill_hills = (
        (307, 96, 15, 36),
        (327, 87, 15, 45),
        (347, 94, 16, 38),
        (362, 102, 14, 30),
        (473, 86, 16, 46),
        (488, 86, 15, 46),
        (511, 97, 15, 35),
        (533, 100, 15, 32),
    )
    parts.append('<g shape-rendering="crispEdges">')
    for hx, hy, hw, hh in pill_hills:
        r = hw / 2.0
        parts.append(f'<rect x="{hx}" y="{hy}" width="{hw}" height="{hh}" rx="{r:.1f}" fill="#261b48"/>')
        # Subtle 1px left rim light on each pill hill
        parts.append(f'<rect x="{hx + 2}" y="{hy + 5}" width="1" height="6" fill="#4f3982"/>')

    # Centered Peach's Castle (cx = 422) — portable pixel-art shapes matching circuit.png
    # 1. Main keep walls and wide hipped roof
    parts.append('<polygon points="391,74 453,74 466,86 378,86" fill="#342165"/>')
    parts.append('<polygon points="428,74 453,74 466,86 436,86" fill="#231650"/>')
    parts.append('<rect x="380" y="86" width="84" height="42" fill="#181141"/>')
    parts.append('<rect x="380" y="86" width="38" height="42" fill="#22174f"/>')
    # Central projecting portico column
    parts.append('<rect x="407" y="82" width="30" height="46" fill="#1a1244"/>')
    parts.append('<rect x="407" y="82" width="11" height="46" fill="#261955"/>')

    # 2. Tall central spire (lower tier, upper drum, conical roof, flagpole + pink pennant)
    # Lower spire tier
    parts.append('<rect x="409" y="58" width="26" height="17" fill="#181141"/>')
    parts.append('<rect x="409" y="58" width="10" height="17" fill="#251953"/>')
    parts.append('<rect x="408" y="57" width="28" height="2" fill="#362268"/>')
    parts.append('<polygon points="410,57 414,53 430,53 434,57" fill="#2e1d5c"/>')
    # Upper spire drum
    parts.append('<rect x="414" y="38" width="16" height="16" fill="#181141"/>')
    parts.append('<rect x="414" y="38" width="6" height="16" fill="#251953"/>')
    parts.append('<rect x="413" y="37" width="18" height="2" fill="#362268"/>')
    # Conical spire roof
    parts.append('<polygon points="422,25 431,38 413,38" fill="#20144a"/>')
    parts.append('<polygon points="422,25 422,38 413,38" fill="#311f61"/>')
    # Spire flagpole and waving pink pennant
    parts.append('<rect x="421" y="17" width="1" height="10" fill="#150e38"/>')
    parts.append('<polygon points="422,18 431,20 422,23" fill="#f78d9e"/>')
    parts.append('<polygon points="422,22 430,20.5 422,23.5" fill="#c45a79"/>')

    # 3. Flanking side towers (left cx=378, right cx=466) with conical roofs & pink pennants
    for tx, wall_l, wall_r, roof_l, roof_r in (
        (378, "#251953", "#181141", "#352166", "#21154d"),
        (466, "#20154b", "#140e39", "#311e61", "#1c1244"),
    ):
        parts.append(f'<rect x="{tx - 11}" y="86" width="22" height="44" fill="{wall_r}"/>')
        parts.append(f'<rect x="{tx - 11}" y="86" width="9" height="44" fill="{wall_l}"/>')
        parts.append(f'<rect x="{tx - 12}" y="85" width="24" height="2" fill="#38236b"/>')
        parts.append(f'<polygon points="{tx},73 {tx + 12},86 {tx - 12},86" fill="{roof_r}"/>')
        parts.append(f'<polygon points="{tx},73 {tx},86 {tx - 12},86" fill="{roof_l}"/>')
        parts.append(f'<rect x="{tx - 1}" y="64" width="1" height="11" fill="#150e38"/>')
        parts.append(f'<polygon points="{tx},65 {tx + 10},67.5 {tx},70" fill="#f78d9e"/>')
        parts.append(f'<polygon points="{tx},69 {tx + 9},68 {tx},70.5" fill="#c45a79"/>')

    # 4. Gold-lit arched windows (spire top, spire mid pair, side towers, main keep pairs)
    win_coords = (
        (421, 49, 3, 5),  # upper spire
        (417, 66, 3, 5),  # mid spire left
        (424, 66, 3, 5),  # mid spire right
        (377, 89, 3, 5),  # left tower
        (465, 89, 3, 5),  # right tower
        (391, 95, 2, 4),  # left wing 1
        (397, 95, 2, 4),  # left wing 2
        (445, 95, 2, 4),  # right wing 1
        (451, 95, 2, 4),  # right wing 2
    )
    for wx, wy, ww, wh in win_coords:
        parts.append(f'<rect x="{wx}" y="{wy}" width="{ww}" height="{wh}" rx="1" fill="#ffd98e"/>')
        parts.append(f'<rect x="{wx}" y="{wy + wh - 1}" width="{ww}" height="1" fill="#e8a35c"/>')

    # 5. Dark grand entrance archway (cx=422, y=103..126)
    parts.append('<path d="M415 126V110a7 7 0 0 1 14 0v16Z" fill="#0b0923"/>')

    # 6. Centered circular Peach Crown Medallion (cx=422, cy=89)
    parts.append('<g shape-rendering="geometricPrecision">')
    parts.append('<circle cx="422" cy="89" r="8.2" fill="#24164c" stroke="#8a6ab8" stroke-width="1.3"/>')
    parts.append('<circle cx="422" cy="89" r="6.4" fill="#2c1b59"/>')
    # Golden 3-point crown inside medallion
    parts.append('<polygon points="417.5,92.5 416.8,86.2 419.6,88.8 422,84.8 424.4,88.8 427.2,86.2 426.5,92.5" fill="#ffe285"/>')
    parts.append('<rect x="417.6" y="91.5" width="8.8" height="1.4" fill="#e5a24d"/>')
    parts.append('<circle cx="422" cy="89.8" r="0.8" fill="#f78d9e"/>')
    parts.append("</g>")

    # 7. Dark foreground stepped foliage ridge with scattered warm lights right behind the curved road
    ridge_rng = random.Random(29)
    ridge_cmds = []
    light_buckets = {}
    light_palette = ("#ffd8a0", "#ffe6ba", "#c59cf7")
    x = 0
    while x < WIDTH:
        w = ridge_rng.randint(4, 9)
        base_y = 114 + int(4.5 * math.sin(x * 0.014 - 0.4) + 2.0 * math.cos(x * 0.041))
        top_y = base_y + ridge_rng.randint(-3, 2)
        ridge_cmds.append(f"M{x} {top_y}h{w}v{SKY_HEIGHT - top_y + 2}h-{w}z")
        if ridge_rng.random() < 0.34:
            lx = x + ridge_rng.randrange(max(1, w - 1))
            ly = top_y + ridge_rng.randint(2, 6)
            _add_rect_path(light_buckets, ridge_rng.choice(light_palette), lx, ly, 1, 1)
        x += w
    parts.append(f'<path d="{"".join(ridge_cmds)}" fill="#0e0c26"/>')
    for lc, lcmds in light_buckets.items():
        parts.append(f'<path d="{"".join(lcmds)}" fill="{lc}"/>')

    parts.append("</g>")  # end crispEdges
    parts.append("</g>")  # end skyClip
    return "\n".join(parts)


def _draw_curved_glass_road(linked, matched, total, done):
    """Draw Design D's curved iridescent beveled glass road, slanted pane seams, trail, checkers, and star."""
    if done:
        marker = ROAD_END
        match_pos = ROAD_END
        built_end = CHECKER_START
        matched_end = CHECKER_START
    elif total <= 0:
        marker = ROAD_START
        match_pos = ROAD_START
        built_end = ROAD_START
        matched_end = ROAD_START
    else:
        raw_marker = ROAD_START + ROAD_SPAN * (linked / total)
        raw_match = ROAD_START + ROAD_SPAN * (matched / total)
        # Keep incomplete bars cleanly short of the checkered finish line
        max_incomplete = CHECKER_START - 2.0
        marker = min(max_incomplete, raw_marker) if linked < total else CHECKER_START
        match_pos = min(max_incomplete, max(marker, raw_match)) if matched < total else CHECKER_START
        if linked > 0:
            marker = max(marker, ROAD_START + 2.5)
        if matched > linked:
            match_pos = max(match_pos, marker + 1.0)
        built_end = min(marker, CHECKER_START)
        matched_end = min(match_pos, CHECKER_START)

    # Exact pane seam anchor: phase = side - match_pos => match_pos is ALWAYS an exact slanted pane seam!
    seam_anchor = ROAD_END if done else match_pos
    k_min = math.floor((ROAD_START - seam_anchor) / PANE_STEP)
    k_max = math.ceil((CHECKER_START - seam_anchor) / PANE_STEP)
    seams = [seam_anchor + k * PANE_STEP for k in range(k_min, k_max + 1)]

    parts = ["<g>"]

    # 1. Soft blurred iridescent under-road aura along built section
    if built_end > ROAD_START + 1.0:
        aura_path = _ribbon_path(ROAD_START, built_end, 0.35, 1.85)
        parts.append(f'<path d="{aura_path}" fill="url(#arcGrad)" opacity="0.34" filter="url(#softGlow)"/>')

    # 2. Tinted glass underside thickness lip (3px below bottom edge)
    if built_end > ROAD_START:
        parts.append(f'<path d="{_ribbon_path(ROAD_START, built_end, 1.0, 1.32)}" fill="url(#arcGrad)" opacity="0.38"/>')
    if matched_end > built_end:
        parts.append(f'<path d="{_ribbon_path(built_end, matched_end, 1.0, 1.32)}" fill="#5c4ec2" opacity="0.42"/>')
    if CHECKER_START > matched_end:
        parts.append(f'<path d="{_ribbon_path(matched_end, CHECKER_START, 1.0, 1.32)}" fill="#1b1a38" opacity="0.55"/>')

    # 3. Main curved glass road body (3 slanted-seam-bounded regions, NEVER vertical rectangles!)
    full_glass_clip = _ribbon_path(ROAD_START, CHECKER_START, -1.0, 1.0)
    parts.append(f'<clipPath id="glassBodyClip"><path d="{full_glass_clip}"/></clipPath>')
    parts.append('<g clip-path="url(#glassBodyClip)">')

    # Base dark smoked glass across full road up to checkered flag
    parts.append(f'<path d="{full_glass_clip}" fill="url(#darkGlass)"/>')

    # Matched lavender glass ending EXACTLY on the slanted pane seam side == matched_end
    if matched_end > ROAD_START:
        lav_start = built_end if built_end > ROAD_START else ROAD_START
        if matched_end > lav_start:
            parts.append(f'<path d="{_ribbon_path(lav_start, matched_end, -1.0, 1.0)}" fill="url(#lavGlass)"/>')

    # Built-from-source iridescent rainbow glass ending EXACTLY on the slanted seam side == built_end
    if built_end > ROAD_START:
        parts.append(f'<path d="{_ribbon_path(ROAD_START, built_end, -1.0, 1.0)}" fill="url(#arcGrad)"/>')

    # Diagonal upper-half glass reflection band (roads.py: v < -0.14 + 0.11*cos(side*0.04))
    gloss_steps = 72
    gloss_top = [_road_pt(ROAD_START + (CHECKER_START - ROAD_START) * i / gloss_steps, -1.0) for i in range(gloss_steps + 1)]
    gloss_mid = []
    for i in range(gloss_steps, -1, -1):
        s = ROAD_START + (CHECKER_START - ROAD_START) * i / gloss_steps
        v_cut = -0.14 + 0.11 * math.cos(s * 0.04)
        gloss_mid.append(_road_pt(s, v_cut))
    g_pts = gloss_top + gloss_mid
    g_d = f"M{g_pts[0][0]:.2f} {g_pts[0][1]:.2f}" + "".join(f"L{px:.2f} {py:.2f}" for px, py in g_pts[1:]) + "Z"
    parts.append(f'<path d="{g_d}" fill="#d6e2ff" opacity="0.11"/>')

    # Vertical specular glass sheen across entire ribbon
    parts.append(f'<path d="{full_glass_clip}" fill="url(#glassSheen)"/>')

    # Subtle per-pane left-to-right bevel tint & crisp slanted glass pane seams
    seam_dark_cmds = []
    seam_hi_cmds = []
    pane_tint_cmds = []
    for idx in range(len(seams) - 1):
        s0 = max(ROAD_START, seams[idx])
        s1 = min(CHECKER_START, seams[idx + 1])
        if s1 - s0 > 3.0:
            # Subtle bright facet on left third of each glass pane
            pane_tint_cmds.append(_ribbon_path(s0, min(s1, s0 + (s1 - s0) * 0.42), -1.0, 1.0, steps=2))
    if pane_tint_cmds:
        parts.append(f'<path d="{"".join(pane_tint_cmds)}" fill="#ffffff" opacity="0.065"/>')

    for s in seams:
        if ROAD_START - 1.0 <= s <= CHECKER_START + 1.0:
            x0, y0 = _road_pt(s, -1.05)
            x1, y1 = _road_pt(s, 1.05)
            seam_dark_cmds.append(f"M{x0:.2f} {y0:.2f}L{x1:.2f} {y1:.2f}")
            hx0, hy0 = _road_pt(s + 1.8, -1.05)
            hx1, hy1 = _road_pt(s + 1.8, 1.05)
            seam_hi_cmds.append(f"M{hx0:.2f} {hy0:.2f}L{hx1:.2f} {hy1:.2f}")

    if seam_dark_cmds:
        parts.append(f'<path d="{"".join(seam_dark_cmds)}" stroke="#09071d" stroke-opacity="0.56" stroke-width="1.65" fill="none"/>')
    if seam_hi_cmds:
        parts.append(f'<path d="{"".join(seam_hi_cmds)}" stroke="#ffffff" stroke-opacity="0.34" stroke-width="1.05" fill="none"/>')

    # Luminous accent seam right along the matched lavender slanted cutoff (side == matched_end)
    if not done and matched_end > built_end and matched_end < CHECKER_START:
        mx0, my0 = _road_pt(matched_end, -1.05)
        mx1, my1 = _road_pt(matched_end, 1.05)
        parts.append(f'<line x1="{mx0:.2f}" y1="{my0:.2f}" x2="{mx1:.2f}" y2="{my1:.2f}" stroke="#d8ceff" stroke-opacity="0.72" stroke-width="1.6"/>')

    # Crisp glass inner edge highlights (top v=-0.92, bottom v=+0.90)
    parts.append(f'<path d="{_rail_polyline(ROAD_START, CHECKER_START, -1.0, offset_px=-0.7)}" stroke="#ffffff" stroke-opacity="0.62" stroke-width="1.15" fill="none"/>')
    parts.append(f'<path d="{_rail_polyline(ROAD_START, CHECKER_START, 1.0, offset_px=-0.9)}" stroke="#ffffff" stroke-opacity="0.38" stroke-width="1.0" fill="none"/>')

    parts.append("</g>")  # end glassBodyClip

    # 4. Slanted curved checkered finish flag across [CHECKER_START, ROAD_END] (5 cols x 4 rows)
    chk_light, chk_dark = [], []
    col_w = CHECKER_WIDTH / 5.0
    for c_idx in range(5):
        cs0 = CHECKER_START + c_idx * col_w
        cs1 = cs0 + col_w
        for r_idx in range(4):
            cv0 = -1.0 + r_idx * 0.5
            cv1 = cv0 + 0.5
            p = _ribbon_path(cs0, cs1, cv0, cv1, steps=2)
            # Parity matches roads.py ((side - end)//4.6 + floor((v+1)*2)) % 2
            ((chk_light if (c_idx + r_idx) % 2 == 1 else chk_dark)).append(p)
    parts.append(f'<path d="{"".join(chk_light)}" fill="#f2e8ff"/>')
    parts.append(f'<path d="{"".join(chk_dark)}" fill="#241d45"/>')

    # 5. Floating luminous outer glass rails (2.4px outside top and bottom edges)
    if built_end > ROAD_START:
        parts.append(f'<path d="{_rail_polyline(ROAD_START, built_end, -1.0, 2.4)}" stroke="#c19fef" stroke-opacity="0.88" stroke-width="1.1" fill="none"/>')
        parts.append(f'<path d="{_rail_polyline(ROAD_START, built_end, 1.0, 2.4)}" stroke="#c19fef" stroke-opacity="0.80" stroke-width="1.1" fill="none"/>')
    if ROAD_END > built_end:
        parts.append(f'<path d="{_rail_polyline(built_end, ROAD_END, -1.0, 2.4)}" stroke="#565397" stroke-opacity="0.85" stroke-width="1.05" fill="none"/>')
        parts.append(f'<path d="{_rail_polyline(built_end, ROAD_END, 1.0, 2.4)}" stroke="#565397" stroke-opacity="0.78" stroke-width="1.05" fill="none"/>')

    # 6. Warm golden star trail, sparkles, and tilted pixel star
    star_x = 778.0 if done else max(43.0, min(768.0, marker))
    star_y = _road_center(star_x) - 3.0

    # Trailing warm golden glow + 3 delicate diverging streaks behind the star
    trail_span = min(145.0, max(0.0, star_x - ROAD_START))
    if trail_span > 8.0 and (done or linked > 0):
        t0 = star_x - trail_span
        # Warm orange-gold linear gradient fading toward left tail
        parts.append(
            f'<defs><linearGradient id="trailFade" x1="{t0:.1f}" y1="0" x2="{star_x:.1f}" y2="0" gradientUnits="userSpaceOnUse">'
            f'<stop offset="0%" stop-color="#ffb84d" stop-opacity="0"/>'
            f'<stop offset="60%" stop-color="#ffc966" stop-opacity="0.45"/>'
            f'<stop offset="100%" stop-color="#fff0b8" stop-opacity="0.88"/>'
            f'</linearGradient></defs>'
        )
        # Soft amber trail haze hugging the road curve
        parts.append(f'<path d="{_ribbon_path(t0, star_x, -0.65, 0.65, steps=20)}" fill="url(#trailFade)" opacity="0.42" filter="url(#softGlow)"/>')
        # Three delicate curved light ribbons (roads.py offset = -1, 0, +1)
        for off in (-1.0, 0.0, 1.0):
            s_pts = []
            n_st = 28
            for i in range(n_st + 1):
                px = t0 + trail_span * i / n_st
                dx = star_x - px
                py = _road_center(px) + off * (1.7 + 0.066 * dx) + math.sin(0.033 * dx) * off * 2.0
                s_pts.append((px, py))
            d_str = f"M{s_pts[0][0]:.2f} {s_pts[0][1]:.2f}" + "".join(f"L{a:.2f} {b:.2f}" for a, b in s_pts[1:])
            parts.append(f'<path d="{d_str}" stroke="url(#trailFade)" stroke-width="1.25" fill="none"/>')

        # Deterministic stardust dots trailing behind the star (seed 8 matching roads.py)
        dust_rng = random.Random(8)
        dust_buckets = {}
        for _ in range(53):
            a = dust_rng.random()
            px = star_x - a * min(156.0, star_x - ROAD_START)
            py = _road_center(px) + dust_rng.uniform(-1.0, 1.0) * (10.0 + a * 12.0)
            r = dust_rng.choice((0.6, 0.8, 1.1, 1.4))
            c = dust_rng.choice(("#ffd96b", "#fff4c7", "#ffd18b"))
            dust_buckets.setdefault(c, []).append(f"M{px:.1f} {py:.1f}h{r:.1f}v{r:.1f}h-{r:.1f}z")
        for dc, dcmds in dust_buckets.items():
            parts.append(f'<path d="{"".join(dcmds)}" fill="{dc}" opacity="0.88"/>')

    # Ambient road-side cross sparkles (roads.py)
    spark_cmds = []
    for px, off, r in ((146, -10, 2), (343, 8, 2), (515, -15, 2), (548, 13, 3), (566, -11, 1.8), (619, -13, 2)):
        py = _road_center(px) + off
        spark_cmds.append(f"M{px - r:.1f} {py:.1f}h{r * 2 + 1:.1f}v1h-{r * 2 + 1:.1f}z")
        spark_cmds.append(f"M{px:.1f} {py - r:.1f}h1v{r * 2 + 1:.1f}h-1z")
    parts.append(f'<path d="{"".join(spark_cmds)}" fill="#fff4cc"/>')

    # Warm radial aura directly behind the star
    parts.append(f'<circle cx="{star_x:.1f}" cy="{star_y + 2:.1f}" r="34" fill="url(#starAura)"/>')

    # Tilted pixel-art star with plum drop shadow
    parts.append(_draw_star(star_x, star_y))

    parts.append("</g>")
    return "\n".join(parts)


def _draw_star(cx, cy):
    """Portable vector version of the starlight star with bevel, reflected highlight, and eyes."""
    outer_pts = (
        "44,6 50,6 53,9 63,31 87,33 91,36 91,41 72,59 77,83 74,88 69,88 "
        "47,76 25,88 20,88 17,84 22,59 3,41 3,36 7,33 31,31 41,9"
    )
    face_pts = "44,10 50,10 61,34 87,37 68,57 73,82 47,70 21,82 26,57 7,37 33,34"
    hi_pts = "7,37 33,34 44,10 49,10 37,39 14,43"
    sh_pts = "26,57 30,62 47,58 66,55 87,37 68,57 73,82 47,70 21,82"
    scale = 0.45
    return (
        f'<g filter="url(#starShadow)">'
        f'<g transform="translate({cx:.1f},{cy:.1f}) rotate(-11) scale({scale:.3f}) translate(-47,-48)" '
        f'stroke-linejoin="round" stroke-linecap="round">'
        f'<polygon points="{outer_pts}" transform="translate(0,3)" fill="#261243" stroke="#261243" stroke-width="9"/>'
        f'<polygon points="{outer_pts}" transform="translate(0,3)" fill="#f76527" stroke="#f76527" stroke-width="5.5"/>'
        f'<polygon points="{outer_pts}" transform="translate(0,1)" fill="#ffb127" stroke="#ffb127" stroke-width="3.2"/>'
        f'<polygon points="{outer_pts}" fill="#fff48e"/>'
        f'<polygon points="{face_pts}" fill="#ffda32"/>'
        f'<polygon points="{hi_pts}" fill="#fffbc0"/>'
        f'<polygon points="{sh_pts}" fill="#ffa51b"/>'
        f'<rect x="36" y="38" width="6.5" height="17" rx="3" fill="#301442"/>'
        f'<rect x="37" y="40" width="2.5" height="4.5" fill="#ffffff"/>'
        f'<rect x="52" y="38" width="6.5" height="17" rx="3" fill="#301442"/>'
        f'<rect x="53" y="40" width="2.5" height="4.5" fill="#ffffff"/>'
        f"</g></g>"
    )


def _draw_laurel_gold_cup():
    """Portable gold trophy cup with golden backglow and flanking laurel wreaths (matching arc-1.0000.png)."""
    parts = [
        '<g>',
        '<circle cx="763" cy="47" r="62" fill="url(#cupGlow)"/>',
        # Pixel gold cup (44x38 grid scaled 2x -> 88x76 at x=719, y=8)
        '<g transform="translate(719,8) scale(2)" shape-rendering="crispEdges">'
        '<rect x="5" y="7" width="9" height="10" rx="4" fill="none" stroke="#ffad36" stroke-width="3"/>'
        '<rect x="6" y="6" width="8" height="1" fill="#fff2a5"/>'
        '<rect x="29" y="7" width="9" height="10" rx="4" fill="none" stroke="#ffad36" stroke-width="3"/>'
        '<rect x="30" y="6" width="8" height="1" fill="#fff2a5"/>'
        '<rect x="19" y="18" width="6" height="13" fill="#ffac23"/>'
        '<rect x="20" y="21" width="2" height="8" fill="#fff588"/>'
        '<polygon points="9,5 34,5 32,15 29,20 25,23 18,23 14,20 11,15" fill="#e57b29"/>'
        '<polygon points="10,5 32,5 29,16 26,20 18,20 14,16" fill="#ffcd31"/>'
        '<polygon points="12,6 16,6 18,17 15,15" fill="#fff890"/>'
        '<rect x="8" y="3" width="28" height="3" fill="#ffac29"/>'
        '<rect x="8" y="3" width="28" height="1" fill="#fffaba"/>'
        '<polygon points="22,7 24,11 28,11 25,14 26,18 22,16 18,18 19,14 16,11 20,11" fill="#b75424"/>'
        '<rect x="16" y="28" width="12" height="2" fill="#ffce40"/>'
        '<rect x="12" y="30" width="20" height="2" fill="#f69c2a"/>'
        '<rect x="11" y="32" width="22" height="2" fill="#673444"/>'
        '<rect x="10" y="34" width="24" height="2" fill="#ffca44"/>'
        '<path d="M1 3h5v1h-5zM3 1h1v5h-1zM37 21h5v1h-5zM39 19h1v5h-1zM32 27h5v1h-5zM34 25h1v5h-1z" fill="#fff4a5"/>'
        "</g>",
    ]
    # Flanking golden laurel wreaths (exact geometry from roads.py lines 25-31)
    light_leaves, dark_leaves = [], []
    for side in (-1, 1):
        for j in range(6):
            a = 0.14 + j * 0.19
            px = 763.0 + side * 55.0 * math.cos(a)
            py = 40.0 + 40.0 * math.sin(a)
            for leaf in (-1, 1):
                b = a + leaf * 0.68
                dx = side * 9.0 * math.sin(b)
                dy = -9.0 * math.cos(b)
                pts = (
                    (px, py),
                    (px + dx * 0.55 + dy * 0.21, py + dy * 0.55 - dx * 0.21),
                    (px + dx, py + dy),
                    (px + dx * 0.55 - dy * 0.21, py + dy * 0.55 + dx * 0.21),
                )
                d_str = f"M{pts[0][0]:.2f} {pts[0][1]:.2f}" + "".join(f"L{u:.2f} {v:.2f}" for u, v in pts[1:]) + "Z"
                (light_leaves if leaf > 0 else dark_leaves).append(d_str)
    parts.append(f'<path d="{"".join(dark_leaves)}" fill="#e49846"/>')
    parts.append(f'<path d="{"".join(light_leaves)}" fill="#ffdf83"/>')
    parts.append("</g>")
    return "\n".join(parts)


def _split_tiles(items, x, y, w, h):
    """Binary space partition weighted by byte size (exact layout from design.py)."""
    if not items or w <= 0 or h <= 0:
        return
    if len(items) == 1:
        yield x, y, w, h, items[0]
        return
    total = sum(item["size"] for item in items)
    if total <= 0:
        return
    half = total / 2.0
    running = 0
    best_idx = 1
    best_diff = float("inf")
    for idx in range(1, len(items)):
        running += items[idx - 1]["size"]
        diff = abs(running - half)
        if diff < best_diff:
            best_diff = diff
            best_idx = idx
    left_sum = sum(item["size"] for item in items[:best_idx])
    frac = left_sum / total
    if w > h:
        a = w * frac
        yield from _split_tiles(items[:best_idx], x, y, a, h)
        yield from _split_tiles(items[best_idx:], x + a, y, w - a, h)
    else:
        b = h * frac
        yield from _split_tiles(items[:best_idx], x, y, w, b)
        yield from _split_tiles(items[best_idx:], x, y + b, w, h - b)


def _subsystem_label(key):
    if key in SUBSYSTEM_LABELS:
        return SUBSYSTEM_LABELS[key]
    return key.replace("_", " ").capitalize()


def _group_subsystems(report):
    """Group real code-bearing source units by subsystem folder, top 12 + Other."""
    raw_units = [
        {
            "name": unit["name"],
            "size": number(unit["measures"], "total_code"),
            "matched": number(unit["measures"], "matched_code"),
            "linked": bool(unit["metadata"].get("complete")),
        }
        for unit in report.get("units", [])
        if unit.get("metadata", {}).get("source_path") and number(unit["measures"], "total_code") > 0
    ]
    if not raw_units:
        raw_units = [
            {
                "name": unit["name"],
                "size": number(unit["measures"], "total_code"),
                "matched": number(unit["measures"], "matched_code"),
                "linked": bool(unit.get("metadata", {}).get("complete")),
            }
            for unit in report.get("units", [])
            if number(unit["measures"], "total_code") > 0
        ]
    groups = {}
    for item in raw_units:
        segs = item["name"].split("/")
        key = segs[1] if len(segs) > 1 else segs[0]
        groups.setdefault(key, []).append(item)

    ordered = sorted(groups.items(), key=lambda kv: -sum(u["size"] for u in kv[1]))
    result = []
    for key, items in ordered[:12]:
        result.append((_subsystem_label(key), sorted(items, key=lambda u: -u["size"])))
    if len(ordered) > 12:
        other_items = []
        for _, items in ordered[12:]:
            other_items.extend(items)
        result.append(("Other", sorted(other_items, key=lambda u: -u["size"])))
    return result


def _draw_subsystems(report):
    """Draw the grouped lower section 'Code by subsystem' (no tiny text inside tiles, exact 3-item legend)."""
    measures = report["measures"]
    total = number(measures, "total_code")
    linked = number(measures, "complete_code")

    parts = [
        f'<text x="20" y="185" font-size="17" font-weight="600" fill="{TEXT}">Code by subsystem</text>',
        f'<text x="824" y="184" font-size="14" font-weight="500" text-anchor="end" fill="{MUTED}">'
        f"{linked:,} of {total:,} bytes built</text>",
    ]

    groups = _group_subsystems(report)
    if groups:
        total_grouped = sum(sum(u["size"] for u in items) for _, items in groups)
        # Partition into 3 rows matching the subsystem districts layout: 4, 5, rest
        n = len(groups)
        if n >= 10:
            row_slices = [groups[0:4], groups[4:9], groups[9:]]
        elif n >= 5:
            mid = (n + 1) // 2
            row_slices = [groups[:mid], groups[mid:]]
        else:
            row_slices = [groups]

        y = 198.0
        for row in row_slices:
            row_bytes = sum(sum(u["size"] for u in items) for _, items in row)
            if row_bytes <= 0 or total_grouped <= 0:
                continue
            row_height = row_bytes / total_grouped * 200.0 + 26.0
            avail_w = 804.0 - 8.0 * (len(row) - 1)
            x = 20.0
            for label, items in row:
                grp_bytes = sum(u["size"] for u in items)
                grp_w = grp_bytes / row_bytes * avail_w
                # Group label above tiles (only clip if super narrow)
                parts.append(
                    f'<text x="{x:.1f}" y="{y + 14:.1f}" font-size="13" font-weight="500" fill="#bebedf">'
                    f"{escape(label)}</text>"
                )
                tile_top = y + 21.0
                tile_h = max(4.0, row_height - 26.0)
                for l, t, tw, th, unit in _split_tiles(items, x, tile_top, grp_w, tile_h):
                    if tw < 0.35 or th < 0.35:
                        continue
                    gap = min(0.84, tw * 0.12, th * 0.12)
                    ix, iy = l + gap * 0.5, t + gap * 0.5
                    iw, ih = tw - gap, th - gap
                    if iw <= 0.2 or ih <= 0.2:
                        continue
                    share = 1.0 if unit["linked"] else min(1.0, unit["matched"] / unit["size"])
                    pct_str = format_percent(unit["size"] if unit["linked"] else unit["matched"], unit["size"], compact_complete=True)
                    status = "linked" if unit["linked"] else "not linked"
                    tip = escape(f'{unit["name"]}: {pct_str} matched, {status} ({unit["size"]:,} bytes)')
                    parts.append(f"<g><title>{tip}</title>")
                    if unit["linked"]:
                        parts.append(f'<rect x="{ix:.2f}" y="{iy:.2f}" width="{iw:.2f}" height="{ih:.2f}" fill="url(#tLinked)"/>')
                        if min(iw, ih) > 4.0:
                            parts.append(f'<rect x="{ix:.2f}" y="{iy:.2f}" width="{iw:.2f}" height="0.7" fill="#c4baff" opacity="0.45"/>')
                    else:
                        rem_h = ih * (1.0 - share)
                        mat_h = ih - rem_h
                        if rem_h > 0.15:
                            parts.append(f'<rect x="{ix:.2f}" y="{iy:.2f}" width="{iw:.2f}" height="{rem_h:.2f}" fill="url(#tRemain)"/>')
                        if mat_h > 0.15:
                            parts.append(f'<rect x="{ix:.2f}" y="{iy + rem_h:.2f}" width="{iw:.2f}" height="{mat_h:.2f}" fill="url(#tMatched)"/>')
                        if min(iw, ih) > 4.0:
                            parts.append(f'<rect x="{ix:.2f}" y="{iy:.2f}" width="{iw:.2f}" height="0.6" fill="#9a96d6" opacity="0.22"/>')
                    parts.append("</g>")
                x += grp_w + 8.0
            y += row_height

    # Exact bottom legend labels in required order: Linked, Matched, Not matched yet
    legend = (
        (20, LINKED, "Linked"),
        (146, MATCHED, "Matched"),
        (292, REMAINING, "Not matched yet"),
    )
    for lx, lfill, label in legend:
        parts.append(
            f'<rect x="{lx}" y="496" width="11" height="11" fill="{lfill}" stroke="{LEGEND_BORDER}" stroke-width="0.9"/>'
            f'<text x="{lx + 19}" y="506.5" font-size="14" font-weight="500" fill="#e3e2fa">{label}</text>'
        )
    return "\n".join(parts)


def _draw_verified_hashes_footer(verified_hashes):
    """Draw verified PAL (RMCP01) SHA-1 hashes cleanly beneath the compact finish banner."""
    parts = [
        '<line x1="20" y1="171" x2="824" y2="171" stroke="#282353" stroke-width="1"/>',
        '<text x="824" y="190" font-size="12" font-weight="600" text-anchor="end" fill="#a89fd4">'
        "Verified PAL (RMCP01) SHA-1</text>",
        '<text x="824" y="208" font-size="11.5" font-weight="500" text-anchor="end" fill="#7c75a8">'
        "Byte-for-byte match</text>",
    ]
    for idx, (label, _, _) in enumerate(EXPECTED_HASHES):
        sha1 = verified_hashes[label]
        y = 190 + idx * 19
        parts.append(
            f'<text x="20" y="{y}" font-size="12.5" font-family="{FONT_MONO}" fill="#54efae">✓</text>'
            f'<text x="36" y="{y}" font-size="12.5" font-weight="600" font-family="{FONT_MONO}" fill="{TEXT}">'
            f"{escape(label)}</text>"
            f'<text x="136" y="{y}" font-size="12.5" font-family="{FONT_MONO}" fill="{MUTED}">{escape(sha1)}</text>'
        )
    return "\n".join(parts)


def draw(report, verified_hashes=None):
    measures = report["measures"]
    total = number(measures, "total_code")
    linked = number(measures, "complete_code")
    matched = max(number(measures, "matched_code"), linked)
    done = is_fully_complete(report, verified_hashes)

    height = FINISH_HEIGHT if done else PROGRESS_HEIGHT
    built_pct = format_percent(linked, total, compact_complete=done)
    # Compact "100%" on right only when integer-equal matched == total (never rounded!)
    matched_pct = format_percent(matched, total, compact_complete=(total > 0 and matched == total))
    title_text = (
        "100% of Mario Kart Wii (RMCP01) code is built from source, matched, and hash-verified"
        if done
        else f"{built_pct} of the game's code is built from source ({matched_pct} matched)"
    )

    marker_est = ROAD_END if done else (ROAD_START + ROAD_SPAN * (linked / total) if total > 0 else ROAD_START)

    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {WIDTH} {height}" font-family="{FONT_SANS}">',
        f"<title>{escape(title_text)}</title>",
        "<defs>",
        f'<clipPath id="cardClip"><rect width="{WIDTH}" height="{height}" rx="10"/></clipPath>',
        f'<clipPath id="skyClip"><rect x="0" y="0" width="{WIDTH}" height="{SKY_HEIGHT}"/></clipPath>',
        _defs_section(marker_est, done),
        "</defs>",
        '<g clip-path="url(#cardClip)">',
        f'<rect width="{WIDTH}" height="{height}" fill="{BACKGROUND}"/>',
        _draw_sky_and_city(done),
    ]

    if done:
        # 3-layer embossed gold "100%" matching arc-1.0000.png
        for dy, fill in ((3.0, "#894762"), (1.5, "#eb8d32"), (0.0, "#ffe985")):
            parts.append(
                f'<text x="19" y="{54 + dy:.1f}" font-size="46" font-weight="800" fill="{fill}">100%</text>'
            )
        parts.append(f'<text x="22" y="78" font-size="16" font-weight="600" fill="{TEXT}">Built and matched</text>')
        parts.append(_draw_laurel_gold_cup())
    else:
        parts.append(f'<text x="21" y="50" font-size="39" font-weight="700" fill="#ffe483">{built_pct}</text>')
        parts.append(f'<text x="22" y="72" font-size="16" font-weight="600" fill="{TEXT}">Built from source</text>')
        parts.append(
            f'<text x="822" y="50" font-size="36" font-weight="700" text-anchor="end" fill="#e1d6ff">'
            f"{matched_pct}</text>"
            f'<text x="822" y="72" font-size="16" font-weight="600" text-anchor="end" fill="{TEXT}">Matched</text>'
        )

    parts.append(_draw_curved_glass_road(linked, matched, total, done))

    if done:
        parts.append(_draw_verified_hashes_footer(verified_hashes))
    else:
        parts.append(_draw_subsystems(report))

    parts.append("</g>")
    parts.append("</svg>\n")
    return "\n".join(parts)


def table(report):
    categories = {category["id"]: category for category in report["categories"]}
    rows = [
        ("**Whole game**", report["measures"]),
        ("`main.dol`", categories["dol"]["measures"]),
        ("`StaticR.rel`", categories["modules"]["measures"]),
    ]
    rows += [(label, categories[key]["measures"]) for key, label in CATEGORIES if key in categories]
    lines = ["| | Built from source | Matched | Files done |", "|---|---:|---:|---:|"]
    for label, measures in rows:
        total = number(measures, "total_code")
        built = number(measures, "complete_code")
        matched = max(number(measures, "matched_code"), built)
        lines.append(
            f"| {label} | {format_percent(built, total)} | {format_percent(matched, total)} | "
            f"{number(measures, 'complete_units'):,} / {number(measures, 'total_units'):,} |"
        )
    return "\n".join(lines) + "\n"


def _parse_hash_args(items):
    parsed = {}
    for item in items or ():
        if "=" not in item:
            raise SystemExit(f"Expected LABEL=SHA1 for --verified-hash, got: {item}")
        k, v = item.split("=", 1)
        parsed[k.strip()] = v.strip().lower()
    return parsed


# GitHub strips query strings when redirecting relative README image URLs.
PROGRESS_IMAGE = re.compile(r'(<img src="docs/)(progress(?:-[0-9a-f]{16})?\.svg)(")')


def version_progress_image(text, readme, svg):
    match = PROGRESS_IMAGE.search(text)
    if not match:
        raise SystemExit("README.md has no progress image")

    contents = svg.read_bytes()
    version = hashlib.sha256(contents).hexdigest()[:16]
    directory = readme.parent / "docs"
    directory.mkdir(exist_ok=True)
    previous = directory / match[2]
    current = directory / f"progress-{version}.svg"
    if current.exists():
        if current.read_bytes() != contents:
            raise SystemExit(f"Unexpected contents in {current}")
    else:
        current.write_bytes(contents)

    # Updates may be committed with git commit -a. Register the path without staging
    # its contents, and leave standalone exports outside the index.
    if readme == README and svg == IMAGE and (ROOT / ".git").exists():
        subprocess.run(["git", "add", "--intent-to-add", "--", current.relative_to(ROOT)],
                       cwd=ROOT, check=True)

    if previous not in (current, svg) and previous.name != "progress.svg" and previous.is_file():
        digest = hashlib.sha256(previous.read_bytes()).hexdigest()[:16]
        if previous.name == f"progress-{digest}.svg":
            previous.unlink()

    return text[:match.start(2)] + current.name + text[match.end(2):]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("report", type=Path, help="objdiff report written by ninja")
    parser.add_argument("--svg-out", type=Path, default=IMAGE, help="destination path for the progress SVG")
    parser.add_argument("--readme", type=Path, default=README, help="README.md to update")
    parser.add_argument("--no-readme", action="store_true", help="skip updating README.md")
    parser.add_argument("--build-dir", type=Path, default=ROOT / "build" / "RMCP01",
                        help="build directory to verify RMCP01 binary SHA-1 hashes")
    parser.add_argument("--no-disk-hashes", action="store_true",
                        help="do not inspect build-dir binaries for SHA-1 verification")
    parser.add_argument("--verified-hash", action="append", metavar="LABEL=SHA1",
                        help="explicitly pass a verified binary hash (repeatable)")
    args = parser.parse_args()

    report = json.loads(args.report.read_text())
    verified_hashes = resolve_verified_hashes(
        report,
        explicit_hashes=_parse_hash_args(args.verified_hash),
        build_dir=None if args.no_disk_hashes else args.build_dir,
    )

    args.svg_out.parent.mkdir(parents=True, exist_ok=True)
    args.svg_out.write_text(draw(report, verified_hashes=verified_hashes))

    if not args.no_readme:
        text, count = TABLE.subn(lambda match: match[1] + table(report) + match[2], args.readme.read_text())
        if count != 1:
            raise SystemExit("README.md has no progress table markers")
        args.readme.write_text(version_progress_image(text, args.readme, args.svg_out))


if __name__ == "__main__":
    main()
