#ifndef SIFDEV_H
#define SIFDEV_H

// Sony's EE file I/O (sifdev.h, C). Only what decompiled code calls is declared.

#ifdef __cplusplus
extern "C" {
#endif

// sceOpen flags (the SDK's names and values).
#define SCE_RDONLY 0x0001
#define SCE_WRONLY 0x0002
#define SCE_RDWR 0x0003
#define SCE_APPEND 0x0100
#define SCE_CREAT 0x0200
#define SCE_TRUNC 0x0400

// sceLseek origins.
#define SCE_SEEK_SET 0
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2

int sceOpen(const char* path, int flags, ...);
int sceClose(int fd);
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void* buf, int nbyte);
int sceWrite(int fd, const void* buf, int nbyte);
int sceSifLoadModule(const char* filename, int args, const char* argp);
// Stops a loaded IOP module (its result goes to *result); sceSifUnloadModule then removes it.
int sceSifStopModule(int modid, int args, const char* argp, int* result);
int sceSifUnloadModule(int modid);
// The IOP heap: set it up, and allocate from it (null when there is no room).
void sceSifInitIopHeap(void);
// Resets the IOP file system.
int sceFsReset(void);
void* sceSifAllocIopHeap(int size);
int sceSifFreeIopHeap(void* addr);

// Device control call (sceDevctl("dev9x:", 0x4402, ...) shuts DEV9 down).
int sceDevctl(const char* devname, int cmd, const void* arg, unsigned int arglen, void* bufp, unsigned int buflen);
// Finds a loaded IOP module by name (negative when not loaded).
int sceSifSearchModuleByName(const char* name);

#ifdef __cplusplus
}
#endif

#endif /* SIFDEV_H */
