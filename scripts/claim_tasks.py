#!/usr/bin/env python3
"""Claim (or release) task-server tasks for work done outside the agent loop, so agents don't pick them up.

    python3 scripts/claim_tasks.py <unit> [symbol ...]              claim every open task in the unit, or the
                                                                    listed ones
    python3 scripts/claim_tasks.py --release <unit> [symbol ...]    give your claims in the unit back
    python3 scripts/claim_tasks.py --list                           show what you hold

--agent NAME sets who holds them (default: manager). Tasks another agent holds or has submitted are left alone
and reported. Claims are leases (they lapse like an agent's, see LEASE_SECONDS in the server), so claim just
before starting a unit; `server.py sync` marks the tasks done once the functions have C++ on main.
"""
import os, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools", "decomp_server"))
import server  # noqa: E402


def main():
    args = sys.argv[1:]
    agent = "manager"
    if "--agent" in args:
        i = args.index("--agent")
        agent = args[i + 1]
        del args[i:i + 2]
    conn = server.db()
    if "--list" in args:
        for r in conn.execute("SELECT id, unit, symbol FROM tasks WHERE state='claimed' AND agent=? ORDER BY unit, id",
                              (agent,)):
            print(f"{r['id']:6} {r['unit']:40} {r['symbol']}")
        return
    release = "--release" in args
    args = [a for a in args if a != "--release"]
    if not args:
        sys.exit(__doc__)
    unit, symbols = args[0], args[1:]
    rows = conn.execute("SELECT id, symbol, state, agent FROM tasks WHERE unit=?", (unit,)).fetchall()
    if symbols:
        known = {r["symbol"] for r in rows}
        for s in symbols:
            if s not in known:
                print(f"not in the queue: {s}")
        rows = [r for r in rows if r["symbol"] in symbols]
    done = skipped = 0
    for r in rows:
        if release:
            if r["state"] == "claimed" and r["agent"] == agent:
                conn.execute("UPDATE tasks SET state='open', agent=NULL, claimed_at=NULL WHERE id=?", (r["id"],))
                server.add_note(conn, r["id"], agent, "released")
                done += 1
        elif r["state"] == "open" or (r["state"] == "claimed" and r["agent"] == agent):
            conn.execute("UPDATE tasks SET state='claimed', agent=?, claimed_at=? WHERE id=?",
                         (agent, time.time(), r["id"]))
            if r["state"] == "open":
                server.add_note(conn, r["id"], agent, "claimed")
            done += 1
        elif r["state"] in ("claimed", "submitted"):
            print(f"left alone ({r['state']} by {r['agent']}): {r['symbol']}")
            skipped += 1
    conn.commit()
    print(f"{'released' if release else 'claimed'} {done} task(s) in {unit} for {agent}"
          + (f", {skipped} held by others" if skipped else ""))


if __name__ == "__main__":
    main()
