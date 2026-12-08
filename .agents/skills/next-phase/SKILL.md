---
name: next-phase
description: Resume the next unfinished phase efficiently and prepare a plan.
---

# Next Phase

1. Read AGENTS.md and RESUME.md.
2. Read only the phase tracker, current handoff, and relevant
   sections of NOTES.md.
3. Read the latest completion report only if needed.
4. Do not read historical reports or full class tables unless
   the current task requires their evidence.
5. Check Git branch and working-tree status.
6. Identify the next unfinished phase.
7. Propose small, independently testable subphases.
8. Specify acceptance criteria and unresolved dependencies.

## Token efficiency

- Prefer targeted file searches and small excerpts.
- Do not dump entire source files, JSON tables, or logs.
- Use concise summaries of tool output.
- Run focused tests during development and full regression
  suites at milestone completion.
- Reuse existing findings before invoking the `rea` CLI (Ghidra provider).
- Run `rea` directly via bash (never register the REA MCP server) and save
  verbose outputs or evidence bundles to `recon/` instead of dumping them
  into context.
- Do not repeat completed investigations.
- Keep reports concise, but preserve necessary evidence.
- Follow all safety and verification rules in AGENTS.md.

Stop after presenting the plan. Wait for approval.
