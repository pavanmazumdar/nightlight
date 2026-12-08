---
name: nightly
description: One unattended nightly cycle: plan, implement one story, review it, report. Usage /nightly.
---
Run one cycle. Nobody is available to answer questions.

1. Run `/plan-board`. If it answers `none`, stop and report why.
2. Start the `implementer` subagent with that issue number.
3. If it opened a PR, start the `pr-reviewer` subagent with the PR number. If the verdict is REQUEST CHANGES, start `implementer` once more on the same branch with the findings, then run `pr-reviewer` again. Stop after that second review.
4. Post the final reviewer verdict as a PR comment (`gh pr comment`).
5. Report: story, PR link, verdict, creative decisions to review, anything blocked.

Never merge. Never approve on a human's behalf. At most one story per run.
