#ifndef ASYNCFILE_H
#define ASYNCFILE_H

// Stand-in for EA's C asynchronous file library (ASYNCFILE_*), until its real header is reconstructed.
// Prototypes from the PSP build's debug info.

#ifdef __cplusplus
extern "C" {
#endif

void ASYNCFILE_init(int requests, int memtype);
void ASYNCFILE_restore(void);
int ASYNCFILE_load(const char* name, int memtype);
int ASYNCFILE_loadat(const char* name, void* address, int maxsize);
int ASYNCFILE_getstatus(int handle);
int ASYNCFILE_release(int handle, void** address, int* size);
int ASYNCFILE_cancel(int handle);

#ifdef __cplusplus
}
#endif

#endif /* ASYNCFILE_H */
