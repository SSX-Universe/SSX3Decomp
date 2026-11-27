#ifndef SYNCTASK_H
#define SYNCTASK_H

// EA realcore synchronous tasks (C library).
extern "C" void SYNCTASK_run(int unknown);
// Unnamed library function (the PSP build calls sceKernelCheckCallback in its place).
extern "C" void func_003E5398(int unknown);

#endif /* SYNCTASK_H */
