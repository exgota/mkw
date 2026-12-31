# Workspace tools

For a checkout of this snapshot, follow the [build guide](../BUILD.md) and run `python3 scripts/verify_build.py` from the repository root.

The scripts in this directory are for a separate development workspace. They expect a checkout named `mkw/` alongside the scripts. The regression verifier also depends on a local baseline report. The baseline, game files and queue database are excluded from releases.

See the [queue guide](QUEUE.md) for the optional SQLite workflow and [LICENSE](LICENSE) for the workspace tools license.
