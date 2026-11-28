---
name: work-item
description: Implement one GitHub story end to end. Usage /work-item <issue-number>. Plans, implements on a branch, runs tests, pushes, and writes a summary for review.
---
Implement exactly one story. Argument: the GitHub issue number.

1. `gh issue view <n>`: read the story and acceptance criteria. If criteria are missing or ambiguous, ask the user before coding.
2. Create branch `story/<n>-<slug>` from latest `main`. Never commit to `main`.
3. Plan briefly (files to touch, tests to add). Keep scope to the story; log extra ideas as new issues instead.
4. Implement with tests. Follow CLAUDE.md rules.
5. Run the build and tests from CLAUDE.md. Do not report success unless they pass; report failures plainly.
6. Commit, push, and (when the user has asked for PRs) open a PR whose body uses the PR template and says `Closes #<n>`.
7. Give the user a summary: what changed, how it was verified, acceptance-criteria checklist, open risks.
8. Hand off review to the `pr-reviewer` agent (a separate context). Do not review your own work.
