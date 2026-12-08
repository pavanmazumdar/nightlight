---
name: plan-board
description: Triage open story issues and pick the one to build next. Read and label only; never edits code. Usage /plan-board.
---
Pick at most one story for the implementer. Use `gh` only; do not edit files.

1. `gh issue list --state open --label story --json number,title,labels,body` and `gh pr list --state open --json number,headRefName,body`.
2. Skip any story that already has an open PR (branch `story/<n>-*` or `Closes #<n>`), is labelled `needs-author`, or depends on an unfinished story.
3. Mark as `needs-author` (create the label if missing, add a one-line comment saying why) any story that:
   - has missing or ambiguous acceptance criteria, or
   - needs story, narrative, music or level-layout content from the author.
   Game feel, tuning, look and placeholder art do not block: the implementer flags them.
4. From what is left, choose the lowest-numbered story. Prefer small ones.
5. Reply with exactly one line: the issue number, or `none` and the reason.
