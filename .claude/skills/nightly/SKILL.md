---
name: nightly
description: One unattended nightly cycle: plan, implement one story, review it, report. Usage /nightly.
---
Run one cycle. Nobody is available to answer questions.

Time budget: 30 minutes total. First run `date +%s` and keep it as START; the deadline is START + 1800. Pass the deadline to every subagent.

1. Run `/plan-board`. If it answers `none`, stop and report why.
2. Start the `implementer` subagent with that issue number and the deadline (epoch seconds).
3. If it opened a PR, start the `pr-reviewer` subagent with the PR number. If the verdict is REQUEST CHANGES and `date +%s` is before START + 1200, start `implementer` once more on the same branch with the findings and the deadline, then run `pr-reviewer` again. Otherwise skip the retry. Never run more than two reviews.
4. Post the final reviewer verdict as a PR comment (`gh pr comment`).
5. Report: story, PR link, verdict, creative decisions to review, anything blocked.

Never merge. Never approve on a human's behalf. At most one story per run.
