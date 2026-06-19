#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

cat <<'PROMPT'
You are working in Tent of Trials, a multi-language trading and risk platform.

Required workflow:
- Always run `python3 build.py` after changes and include the diagnostic artifacts in your PR.
- Include `diagnostic/build-XXX.logd` in PR notes.
- Include `diagnostic/build-XXX.json` if present.
- Use `.github/pull_request_template.md` for the submission.

Where to start:
- Whole repo: README.md, then build.py.
- Backend: backend/Cargo.toml.
- Frontend: frontend/package.json.
- Market: market/main.go.
- Frailbox: frailbox/main.c and frailbox/Makefile.
- Compliance: compliance/ComplianceAuditor.java.
- Tools: the specific script plus build.py references.

Known pitfalls:
- Some docs are legacy. Verify against code.
- build.py may expose missing toolchains or old module paths.
- Keep changes scoped. The tent already has enough poles.
PROMPT

echo
echo "Repository root: ${repo_root}"
echo

if command -v openclaw >/dev/null 2>&1; then
  exec openclaw "$repo_root"
elif command -v hermes >/dev/null 2>&1; then
  exec hermes "$repo_root"
else
  echo "Neither openclaw nor hermes was found on PATH."
  echo "Copy the context above into your agent, then start it from: ${repo_root}"
fi
