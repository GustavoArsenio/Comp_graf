# 04 — Deterministic Validation

Discover actual commands from repository guidance, manifests, scripts, CI and tool configuration. Prefer existing commands and the repository's documented single test entry point. Do not invent commands or claim execution without tool evidence.

Run applicable checks, respecting repository ordering and prerequisites:

1. Formatter / format check.
2. Linter and static analysis.
3. Type checker.
4. Unit and regression tests.
5. Integration tests, if applicable and safe in the available environment.
6. Build or compilation.
7. Complexity review or benchmarks when relevant to performance requirements.

Run focused checks during implementation and broader applicable checks before reporting. Review the final diff. Do not execute destructive, production or externally mutating operations merely to validate a change.

## Failure handling

- Fix failures caused by the change and rerun affected checks.
- Investigate unrelated or pre-existing failures; label them as pre-existing only when supported by evidence.
- If prerequisites, permissions or tools are missing, report the limitation. Do not install dependencies or bypass safeguards solely to force a passing result.
- If a fix requires a changed architecture, return to assessment and plan.
- Stop if blocked or no meaningful progress is possible; report unresolved failures.

## Evidence and report

Use PASS only for successful execution, FAIL for failed execution, NOT RUN for applicable checks not executed (give reason), and N/A for non-applicable checks (give reason). Report actual command and exit status when available, plus relevant test counts or measured metrics. Never fabricate results or imply an unrun check passed.

Final report:
- Changes and affected files.
- Selected data structures and design patterns (or none), with concise rationale.
- Validation results and evidence.
- Remaining failures, blockers, assumptions or deviations.
