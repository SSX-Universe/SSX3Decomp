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

## 3. Review

From the main checkout, on a clean `main`:

```sh
python3 scripts/review_queue.py list
python3 scripts/review_queue.py show 12          # notes, history, automatic checks, full diff
python3 scripts/review_queue.py accept 12        # merge + rebuild + check_func + verify_build, or roll back
python3 scripts/review_queue.py reject 12 --notes "use the real member names from psp_class.py"
```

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
