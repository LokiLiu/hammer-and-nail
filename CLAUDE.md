# CLAUDE.md

## Project Purpose

Tent of Trials is a multi-language trading and risk platform with a Rust backend,
React frontend, Go market engine, C/C++ sandbox runtime, Java compliance tool,
and legacy utilities that have survived several architecture rewrites.

Assume the repository is real, inconsistent, and occasionally dramatic. Read the
nearest code before standardizing anything.

## Non-Negotiable Build Workflow

Always run `python3 build.py` after changes and include the diagnostic artifacts in your PR.

Use `.github/pull_request_template.md` for every submission. If a toolchain is
missing, include the exact failure from the generated metadata.

## Tech Stack By Directory

- `backend/`: Rust service. Start with `backend/Cargo.toml`.
- `frontend/`: Vite + React + TypeScript. Start with `frontend/package.json`.
- `market/`: Go market engine. Start with `market/main.go`.
- `frailbox/`: C sandbox runtime. Start with `frailbox/main.c` and `frailbox/Makefile`.
- `compliance/`: Java compliance auditor. Start with `compliance/ComplianceAuditor.java`.
- `tools/`: Python/Lua operational scripts. Check whether the script is referenced from docs or `build.py`.
- `docs/`: Treat legacy warnings as signal, not decoration.
- `diagnostic/`: Build artifacts required for bounty PRs.

## Known Pitfalls

- Some docs describe old infrastructure. Trust source files and `build.py`.
- `build.py` may expose missing toolchains or fossilized module paths.
- Diagnostic logs are part of the contribution workflow.
- Keep changes scoped. The tent already has enough poles.
