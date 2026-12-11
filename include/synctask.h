#ifndef SYNCTASK_H
#define SYNCTASK_H

// EA realcore synchronous tasks (C library).
// Clears the task table.
extern "C" void SYNCTASK_init(void);
// Runs every task that is due, passing arg and the ticks since it was due; returns the OR of their results.
extern "C" int SYNCTASK_run(int arg);
// Puts func in the task table (or updates its slot). interval -1 is stored as 0 and 0 as 1; the task first runs
// delay ticks from now.
extern "C" void SYNCTASK_add(void* func, int interval, int delay);
// Clears the slot that holds func. The PSP build has no SYNCTASK_del, so the argument type is the slot's.
extern "C" void SYNCTASK_del(void* func);
// Runs the sync tasks for up to ticks ticks, stopping early when one returns nonzero.
extern "C" int SYNCTASK_runticks(int ticks);

#endif /* SYNCTASK_H */
