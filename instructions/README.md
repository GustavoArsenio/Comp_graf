# Clean Code instructions for local coding agents

Extract this ZIP at the repository root. It creates files under `instructions/` and does not include a root `AGENTS.md` or change existing project configuration. Review existing files with the same paths before extracting to avoid overwriting them.

Use `00-agent-prompt.md` as the persistent agent instruction, or paste its contents into your local agent's system/developer prompt if supported. The agent must be able to read repository files and execute validation commands. If it cannot read files, load the corresponding stage instructions into its context yourself before each stage. A chat model without tools cannot run checks or edit the repository.

The staged prompt requests incremental file reads; actual context eviction, selective injection and enforcement depend on your agent/orchestrator. The Markdown alone cannot enforce stages or reduce context usage automatically.

All agent instructions are in English. The rules are language-agnostic and use repository-specific commands and conventions. No external dependencies are required by this package. The prompt has not been benchmarked on a specific 9B model.
