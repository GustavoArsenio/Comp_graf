# 01 — Architecture Assessment

Before editing code, inspect the relevant requirements, repository guidance, existing modules, call sites, tests and configuration. Identify data relationships, access patterns, invariants, responsibilities, side effects and external boundaries.

## Data structures

Evaluate relevant candidates; do not introduce them mechanically.

| Candidate | Suitable when |
|---|---|
| Array / List | Ordered sequences, iteration |
| Hash Map | Lookup by key, indexing |
| Set | Uniqueness, membership |
| Stack | LIFO, nesting, history |
| Queue / Deque | FIFO, buffering, scheduling |
| Heap / Priority Queue | Repeated priority selection |
| Tree | Hierarchy, recursive composition, ordered indexing when appropriate |
| Trie | Prefix search |
| Graph | Dependencies, many-to-many relationships |

Compare relevant operations, expected input size, time/space complexity, mutation cost, invariants and maintenance cost. Consider existing standard-library structures first. A tree is not justified merely by nested data. Do not build a custom structure if a suitable existing one meets requirements.

## Design patterns

| Pattern | Problem addressed |
|---|---|
| Strategy | Interchangeable algorithms |
| Factory / Builder | Nontrivial creation or construction |
| Adapter / Facade | Interface mismatch or subsystem complexity |
| Repository | Persistence boundary |
| Composite | Uniform handling of hierarchical components |
| Observer | Event subscriptions |
| State / State Machine | Explicit states and legal transitions |
| Command | Encapsulated operations |
| Chain of Responsibility | Ordered handlers |
| Decorator | Composable behavior |
| Visitor | Operations over heterogeneous structures |

Prefer existing project conventions, composition over inheritance, and simple functions over unnecessary classes. Apply KISS and YAGNI. Use no pattern if a direct implementation is clearer. A state machine is a behavioral model, not a general-purpose data structure.

## Assessment output (before edits)

- Problem, responsibilities and constraints.
- Relevant structure candidates, selection and reason; or no structural change.
- Pattern candidates, selection and reason; or none.
- Expected complexity of critical operations, if relevant; state assumptions.
- Files/modules and contracts affected; risks and validation approach.

For a trivial change, keep the assessment to a few lines. Do not redesign unrelated code.
