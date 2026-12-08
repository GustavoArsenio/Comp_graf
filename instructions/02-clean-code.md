# 02 — Clean Code and Planning

## Plan

Identify the smallest implementation that satisfies requirements. List affected files, responsibilities, public contracts, tests and applicable validation commands. Preserve existing conventions and avoid speculative changes.

## Code quality

- SRP: one cohesive responsibility per function/module.
- SOLID: preserve contracts, keep interfaces focused, isolate unstable dependencies at boundaries, and extend stable behavior when useful. Do not introduce interfaces solely to satisfy an acronym.
- DRY: remove duplicated knowledge/business rules, not coincidental syntax.
- KISS/YAGNI: use simple solutions; avoid speculative abstractions.
- High cohesion, low coupling, explicit boundaries and side effects.
- Prefer specific domain names; avoid vague names such as `data`, `handler`, `Manager`, `Helper` or `Utils` unless context makes them precise.
- Functions: target 4–20 lines. Files: target under 500 lines. Review larger units for multiple responsibilities; do not split solely to meet a number.
- Prefer early returns; target at most two levels of control-flow nesting. Preserve readability when an exception is justified.
- Use explicit types at public interfaces and boundaries where supported. Avoid `any`, unrestricted dictionaries and ambiguous contracts. Allow clear local inference and language idioms.
- Prefer pure functions when useful. Avoid hidden mutable global state and boolean flags that select unrelated behavior.
- Use named domain constants for meaningful magic values.
- Follow project/framework module structure. Keep domain logic separate from infrastructure and presentation where applicable. Avoid circular dependencies and unrelated restructuring.
- Inject external dependencies through constructors or parameters when practical. Wrap third-party libraries only when isolation, replaceability or testing justifies it. Prefer existing dependencies or standard library.

## Comments and documentation

- Preserve accurate comments and intent; update or remove obsolete ones.
- Explain WHY, constraints and invariants, not obvious syntax.
- Document public contracts and non-obvious algorithms; include a usage example when useful.
- Cite issue IDs or commit SHAs only when verified.

Treat numerical style limits as review heuristics, not hard correctness requirements. Do not introduce new dependencies, abstractions or public contract changes without a task-specific reason.
