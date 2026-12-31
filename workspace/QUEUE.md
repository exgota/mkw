# Local work queue

Run these commands from the workspace root. After building, initialize the local database with `python3 work_queue.py seed --source-backed-only`. The queue coordinates assignments without editing source files or publishing changes. For the build checks see [BRIEF.md](BRIEF.md).

```sh
python3 work_queue.py status
python3 work_queue.py status --status open --category modules --limit 5
python3 work_queue.py status --events 10 --json
```

## One assignment

Only run a claim when work is authorized. Give each worker a distinct name. The example takes one existing source file in the modules category and reads its unit name and temporary token from the JSON response.

```sh
assignment=$(python3 work_queue.py claim --worker worker-1 --category modules --source-backed-only --json) || exit 1
unit=$(printf '%s' "$assignment" | python3 -c 'import json,sys; print(json.load(sys.stdin)["unit_name"])')
token=$(printf '%s' "$assignment" | python3 -c 'import json,sys; print(json.load(sys.stdin)["lease_token"])')
```

A lease lasts 1,800 seconds by default. Renew it before expiry if needed. If renewal fails, stop editing and contact the coordinator. Do not continue working under a stale token.

```sh
python3 work_queue.py renew --unit "$unit" --token "$token" --lease 1800
```

Choose exactly one of the following actions. Release a blocked assignment or submit work for review. Either consumes the token. Keep notes short and omit raw game data.

```sh
python3 work_queue.py release --unit "$unit" --token "$token" --reason "Needs shared header review"
```

```sh
python3 work_queue.py submit --unit "$unit" --token "$token" --note "Ready for integration checks"
```

## Coordinator

Review the submitted change and run the [verification checks](BRIEF.md) separately. Use the actual unit name from the review list. Choose approval or reopening. These commands record the decision only. They do not enforce reviewer identity.

```sh
python3 work_queue.py status --status review
python3 work_queue.py approve --unit "$unit" --reviewer lead
# Or return the assignment for more work
python3 work_queue.py reopen --unit "$unit" --reviewer lead --reason "Coverage regressed"
```

Refresh after an accepted build. The queue shows the default objdiff snapshot from the last seed. Use the verifier for the current relocation checks and linked coverage.

```sh
python3 work_queue.py reseed --source-backed-only
python3 work_queue.py reap
```

## How the queue behaves

- SQLite serializes claims with `BEGIN IMMEDIATE`. Lease time is checked after acquiring the write lock. A new claim can reclaim expired work. The optional `reap` command frees expired leases explicitly. Status hides tokens.
- Seed and reseed refresh metadata from the report and project configuration. Claimed, review and done rows keep their state. Open rows marked complete advance to done. Removed entries retain their history.
- Keep `--source-backed-only` on seeds and claims for this batch. Without it, the queue also admits incomplete named units missing a source or object path. Generated units require `--include-auto`. Completed units can be imported as done with `--include-complete`.
- Automatic selection prefers a source with both object paths. Within a tier it favors fewer attempts, then higher similarity, fewer unmatched bytes and alphabetical order. The optional `--unit` selects a specific open row directly.
- All commands accept `--json` and `--db PATH`. Only seed and reseed initialize a new database. Use a disposable database for experiments. Always use the same local database for real assignments.
- A successful operation returns 0. Invalid leases and state transitions return 1. An empty automatic selection or a command-line syntax error returns 2. Inspect stderr before retrying.
