#ifndef SYNCTASK_H
#define SYNCTASK_H

// EA realcore synchronous tasks (C library).
// Clears the task table.
extern "C" void SYNCTASK_init(void);
extern "C" void SYNCTASK_run(int unknown);
// Clears the slot that holds func. The PSP build has no SYNCTASK_del, so the argument type is the slot's.
extern "C" void SYNCTASK_del(void* func);
// Unnamed library function (the PSP build calls sceKernelCheckCallback in its place).
extern "C" void THREAD_yield(int unknown);

#endif /* SYNCTASK_H */
