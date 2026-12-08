# 03 — Implementation and Refactoring

Use the approved-by-task assessment and plan (no additional approval is implied or required unless repository rules or user instructions require it).

1. Inspect relevant callers, contracts, tests and existing changes. Do not overwrite unrelated user changes.
2. For refactoring, inspect or add characterization tests when feasible. For bugs, add a regression test that reproduces the bug when feasible.
3. Implement small, cohesive changes. Reuse existing modules and patterns. Apply `02-clean-code.md` rules.
4. If evidence invalidates the architectural decision, revisit assessment and plan before changing approach.
5. Add or update behavior tests for new or changed functionality. Preserve existing behavior unless the task requires otherwise.
6. Review the diff for unnecessary changes, duplicated knowledge and obsolete code introduced or exposed by the task.

## Errors

Validate untrusted inputs at boundaries; enforce domain invariants. Use specific errors, preserve causes, handle them at the correct layer and never silently swallow them. Include expected shape and relevant offending value only when safe. Never expose secrets, credentials or sensitive data. Avoid exceptions for normal flow when the language provides a clearer idiom.

## Tests

Cover normal, boundary and failure cases where relevant. Test observable behavior, not private implementation details. Mock external I/O at explicit boundaries; prefer named reusable fakes when useful. Keep tests fast, independent, repeatable, self-validating and timely (FIRST). Never weaken tests or assertions to hide defects.

## Formatting and logging

Use repository-configured formatters. If none, prefer ecosystem defaults already available. Do not reformat unrelated files or install tooling without justification. Use existing logging infrastructure, structured logging for observability where supported, appropriate levels and safe context. Plain text is appropriate for user-facing CLI output. Never log secrets.
