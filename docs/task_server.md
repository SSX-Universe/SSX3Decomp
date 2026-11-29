# Task server: farming functions out to local agents

A small local server hands out one function at a time to decompilation agents (local AI models or
people), collects their submissions, and queues them for review. Nothing reaches `main` until a reviewer
accepts it, and accepting re-verifies the match and the byte-identical build.

```
 task server  ──next──▶  agent (own worktree, own branch)  ──submit / giveup──▶  task server
 (queue, leases,                                                                     │
  notes, submissions)  ◀──────── accept / reject (with notes) ───────── reviewer ◀──┘
```

Everything runs in WSL from this repository. It's standard-library Python, with no extra packages.

## 1. Start the server

```sh
python3 tools/decomp_server/server.py init     # build the queue from src/ (re-run any time to refresh)
python3 tools/decomp_server/server.py serve    # http://127.0.0.1:8765
```

- The queue holds every `INCLUDE_ASM` stub in `src/` that has no C++ yet. Named functions and small ones
  come first; functions listed in `docs/problematic_functions.md` are skipped.
- `init` also marks tasks done when their function has gained C++ (for example after you merge by hand).
- Leases expire after 4 hours (`DECOMP_LEASE_SECONDS`), and the task goes back into the queue.
- Settings: `DECOMP_HOST`, `DECOMP_PORT`, `DECOMP_MAX_INSTRUCTIONS` (bigger functions are queued last).
- State is in `tools/decomp_server/state.db` (git-ignored). `server.py stats` prints the counts.

## 2. Set up an agent

Each agent gets its own git worktree, so agents never touch your checkout or each other's:

```sh
python3 scripts/agent_client.py setup ../ssx3-agent-1
```

This creates the worktree, links the game files, compiler, objdiff and venv from this checkout, and builds
it once. Then point the agent at that folder, with [agent_task_prompt.md](agent_task_prompt.md) as its
instructions. The agent runs, from inside its worktree:

```sh
. venv/bin/activate
python3 scripts/agent_client.py next                       # claim a task, get the brief
python3 scripts/agent_client.py check                      # does it match?
python3 scripts/agent_client.py submit --notes "..."       # or: submit --partial / giveup / release
```

The agent's name defaults to its folder name (override with `DECOMP_AGENT`). `DECOMP_SERVER` changes the
server address.

`submit` sends the commit itself along with the submission: a `git bundle` of the commit and a
`git format-patch` copy (body limit 5 MB). Agents can then run on another machine with no shared git remote.
The agent's `main` should match `origin/main`, so pull it before starting and after each landed batch.

## 3. Review

From the main checkout, on a clean `main`:

```sh
python3 scripts/review_queue.py list
python3 scripts/review_queue.py show 12          # notes, history, automatic checks, full diff
python3 scripts/review_queue.py accept 12        # merge + rebuild + check_func + verify_build, or roll back
python3 scripts/review_queue.py reject 12 --notes "use the real member names from psp_class.py"
python3 scripts/review_queue.py accept-batch 12 13 15   # several at once: one rebuild + one full-link verify
```

`accept` rebuilds everything and runs a full-link verify for each submission. For a batch use `accept-batch`:
it merges all of them, rebuilds once, re-checks each function (re-merging without any that fail), then
verifies once. If the ELF isn't identical it restores `main`; accept those one at a time to find the culprit.

If the submitted commit isn't in the local repo, `show` and `accept` first try `git fetch origin <branch>`.
If that fails, they fetch the submission's bundle from the server, which gives the same SHA. If the bundle's
base commit is missing locally too, they apply the patch with `git am --3way` onto its base or onto `main`.

`show` flags common problems automatically:
- edits outside the allowed paths;
- removed `INCLUDE_ASM` lines;
- decompiler-style names, `extern "C"`, `nullptr`, `goto`, raw offset arithmetic and tabs;
- a missing `#ifdef SKIP_ASM`.

The reviewer still reads the code against [decomp_workflow.md](decomp_workflow.md) and
[style_guide.md](style_guide.md).

`accept` takes a function only if it matches. Pass `--allow-partial` for a partial match that behaves the
same, and make sure it's logged in `problematic_functions.md`. If the merged result doesn't match or the
ELF changes, `main` is reset to where it was. Accepted work isn't pushed; push when you're ready.

A rejected submission sends its task back to the queue with the review notes attached, and the next
agent to claim it sees them. Tasks given up with `giveup` stay `stuck` until you look at them; their notes
are in `show` and in the task history.

### Split proposals

Agents propose splits with `agent_client.py propose-split` (format and evidence rules in
`docs/agent_task_prompt.md`); `review_queue.py list` says when some are pending. `review_queue.py splits` shows
them with their evidence. `accept-split ID` applies one with `merge_unknown.py`, regenerates, runs the full-link
verify and the lost-match check, and commits it (not pushed), restoring main if anything fails; then push and
run `server.py sync`. Mode `other` is applied by hand and marked with `accept-split ID --manual`.
`reject-split ID --notes ".."` turns one down.

## Manager work outside the queue

The project manager (a person, or the main Claude session) may decompile, rename and merge directly
without going through the queue. The system stays in sync:

- **Claim before you start**, so agents don't pick up the same functions:
  `python3 scripts/claim_tasks.py <unit> [symbol ...]` (the whole unit if no symbols are given). Tasks an
  agent already holds or has submitted are left alone and listed. After committing, give back what you
  didn't finish with `python3 scripts/claim_tasks.py --release <unit>`; `--list` shows what you hold.
  Claims lapse after the server's lease time (4 hours) like an agent's.
- The pre-commit hook runs `server.py sync` when `state.db` exists, so a function that gains C++ in a
  direct commit is marked done. If a function you're working on is claimed by an agent, release it first
  or tell the agent.
- `server.py reopen ID [note]` puts a stuck, skipped or done task back in the queue; `server.py note ID text`
  adds a note an agent will see when it claims the task.
- After adding new file splits (new `cpp` segments), run `server.py sync` so their functions are queued.
