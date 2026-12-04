# ClickerGame: working rules for Claude

C++17 clicker game using SFML 3.1.0. A solo, learning-focused project, being turned into an incremental clicker with levels and upgrades.

## Git: the user is in control
- **Never commit, push or merge.** That includes `git push origin --delete`, or anything else that changes GitHub. Give the user the command to run instead.
- Creating local branches is fine and wanted.
- After each task, stage the changes. **Do not suggest a commit message** until we have reviewed the code of that step together and the user is happy with both the changes and the review. The review covers only the changes since the last commit, not the whole session. Then suggest the message; the user commits.
- Commit messages are a single message with no `Co-Authored-By` line. This overrides the default attribution.
- Don't remind the user to push after each task. The user pushes the branch only at the end of a session or when they intend to merge it. Mention `git push` only at those points.
- Use one long-running branch per big theme, with a micro commit per task. Don't open a PR per task or per session. Suggest a PR description only when the whole theme is done. Recommend "Create a merge commit", not squash.
- `docs/refactor-plan.md` and `docs/decisions.md` are tracked project records (our plan and decisions). Never commit them as their own commit. Stage them together with the code change of the step they belong to.

## How to work with me
- Plan first, then wait for my explicit "go" before changing any code, creating branches or spawning subagents. Once I say go, work autonomously: make the routine decisions and get the code working. Don't ask me to approve every edit.
- **Any design decision we haven't already discussed:** ask me before deciding, not after. I want to understand it, and choose if I don't like your option. Ask in plain chat, not with the question-popup tool, so I can ask follow-ups.
- After each step, stop and give a **short** explanation focused on the decisions and why, plus the alternatives you didn't take. No line-by-line walkthroughs or long rename lists. Use clickable file:line links.
- Record every agreed decision about the game's design and code in `docs/decisions.md` (Chose / Instead of / Why). Not admin or workflow things like git, PRs or how we work together; those go in this file.
- I often forget how to run the game, so remind me when I need to test.

## Code quality
- Best practice but minimal. Don't over-engineer. No shortcuts from YouTube or beginner tutorials.
- Fix potential edge cases when you find them, even if nothing in the game triggers them yet.
- Avoid workarounds when there's a solid fix. Take the time to fix the cause; the goal is always good, solid code.
- Prefer one file per job, as long as that isn't over-engineering.
- Follow the conventions already in the code. Don't introduce a new convention or language feature (e.g. namespaces, `static constexpr` members) without asking me first, and don't call something an existing pattern unless it was in the code before the refactor. Per-object values are plain private members set in `initVariables()`.
- Naming: PascalCase types; camelCase functions, parameters and locals; `m_` + camelCase members (`m_hpMax`); no `this->`. Tabs, short `//` comments.
- Add new `.cpp` files to `add_executable` in `CMakeLists.txt`.
- Standard library and SFML headers go in `src/stdafx.h` (the precompiled header), never as `#include <...>` in individual files.
- Files include only what they use, and include it directly rather than relying on another header to bring it in (a `.cpp` need not repeat its own header's includes).
- Build with `cmake --build build --config Debug`, and leave no new warnings.

## Current work
- The decoupling refactor (`docs/refactor-plan.md`) and the title screen theme are finished and merged. Step 8 (events) was deferred, see `docs/decisions.md`.
- Current theme: saving and new games, on the `saving` branch. The Games screen is built; saving itself is not (see `docs/project-summary.md`). Splitting up `Game.cpp` is a later, separate branch.
- Keep using one subagent per task with you as the controller, to keep your context clean. Use cheaper models when a task doesn't need the best one. You run the builds and tests yourself, not the subagents. Run tasks one at a time, not in parallel.

## Later
- Levels and a larger upgrade system.
- Possibly move content to JSON once the game gets bigger.
