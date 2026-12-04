#ifndef SYNCTASK_H
#define SYNCTASK_H

// EA realcore synchronous tasks (C library).
// Clears the task table.
extern "C" void SYNCTASK_init(void);
extern "C" void SYNCTASK_run(int unknown);
// Unnamed library function (the PSP build calls sceKernelCheckCallback in its place).
extern "C" void THREAD_yield(int unknown);

#endif /* SYNCTASK_H */
