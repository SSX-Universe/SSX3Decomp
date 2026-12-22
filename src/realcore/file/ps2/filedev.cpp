#include "common.h"
#include "filesys.h"
#include "synctask.h"
#include "sifdev.h"
#include "string.h"

// EA realcore's file device layer: the PS2 disc (through CDVD_*) and the host (through sce* file I/O). File name from
// the PSP build (file/psp/filedev.cpp), which has the same functions in the same order.

// This unit's .data: the disc device prefix, the host file FILEDEV_readexec last read and where, the file systems,
// and the host prefixes FILESYS_setcurrentpath recognises.
char* CDdevicename = "cd:";
int hostreadfd = -1; // descriptive name
int currentfilesystem = 0;
int availablefilesystems = 0;
int hostreadpos = 0;
const char* REAL_filedevice = "host0:"; // PSP name (filevars.cpp there: "host1:", read by FILESYS_getopts)
int D_00450C54 = 0; // unreferenced
// The host read FILEDEV_readexec runs (its .bss, at 0x00519C20).
volatile FILEDEV_READREQ gReadRequest;

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_init__Fii);
#ifdef SKIP_ASM
// Starts the read task and picks the device: the host always, the disc too (and first) when names is nonzero.
// The PSP build also creates two mutexes, starts FILEDEV_yield and only uses the disc if UMDVD_init succeeds.
void FILEDEV_init(int handles, int names)
{
    availablefilesystems = 0;
    SYNCTASK_add((void*)FILEDEV_readexec, 0, 0); // GCC 2.95 refuses reinterpret_cast from a function pointer
    availablefilesystems |= 2;
    if (names != 0) {
        availablefilesystems |= 1;
        currentfilesystem = 1;
    } else {
        currentfilesystem = 2;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_resolvename__FPCcPcPi);
#ifdef SKIP_ASM
// Turns a file name into a device path and says which device it is on, 1 disc or 2 host (FILEDEV_resolvename in
// DevvyDont's decomp and the PSP map). The default device is the current file system. A name with a ':' must start
// with the disc prefix (dropped) or the host root (dropped); any other prefix is refused (empty out) on a disc
// default, or unless its third character is the ':'. Host paths get the host root back in front, a name not starting
// with a slash or '~' gets the current directory in front, and backslashes become slashes. A refused name returns
// before kind is written.
void FILEDEV_resolvename(const char* name, char* path, int* fs)
{
    int k;
    path[0] = 0;
    k = currentfilesystem;
    if (strchr(name, 58) != 0) {
        int n = strlen(REAL_filedevice);
        if (strncmp(name, CDdevicename, 3) == 0) {
            k = 1;
            name += 3;
        } else if (strncmp(name, REAL_filedevice, n) == 0) {
            name += n;
            k = 2;
        } else {
            if (currentfilesystem == 1)
                return;
            if (name[2] != 58)
                return;
        }
    }
    if (k == 2) {
        strcat(path, REAL_filedevice);
    }
    if (name[0] != 92 && name[0] != 47 && name[0] != 0x7E) {
        strcat(path, currentdirectory);
    }
    strcat(path, name);
    for (; *path != 0; path++) {
        if (*path == 92) {
            *path = 47;
        }
    }
    if (fs != 0) {
        *fs = k;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_open__FPCcUiPi);
#ifdef SKIP_ASM
// Opens a file on the disc or the host. The handle gets the device in its top byte. On the host, mode 1 reads and
// 0, 2 and 6 write (the three sceOpen flag sets differ in the create, truncate and append bits). Returns 1 on success.
int FILEDEV_open(const char* path, unsigned int mode, int* handle)
{
    char name[0x100];
    int device;
    int flags;

    FILEDEV_resolvename(path, name, &device);
    if (device == 1) {
        if (CDVD_findfile(name, mode, handle) == 0) {
            return 0;
        }
        *handle |= 0x1000000;
        return 1;
    }
    if (device != 2) {
        return 0;
    }
    switch (mode & 7) {
    case 1:
        flags = SCE_RDONLY;
        break;
    case 0:
        flags = SCE_RDWR | SCE_APPEND;
        break;
    case 2:
        flags = SCE_RDWR | SCE_CREAT;
        break;
    case 6:
        flags = SCE_RDWR | SCE_CREAT | SCE_TRUNC;
        break;
    default:
        *handle = -1;
        return 0;
    }
    *handle = sceOpen(name, flags);
    if (*handle < 0) {
        *handle = 0;
        return 0;
    }
    *handle |= device << 24;
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_close__Fi);
#ifdef SKIP_ASM
// Closes a device file; the top byte of handle is the device (2 for the host, the only one that needs closing here).
int FILEDEV_close(int handle)
{
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;

    if (device == 2) {
        sceClose(fd);
        if (hostreadfd == fd) {
            hostreadfd = -1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_readreq__FiPvii);
#ifdef SKIP_ASM
// Starts a read of size bytes at offset: at once on the disc (device 1, the fd's top byte), else queued for the
// sync task (returning 1).
int FILEDEV_readreq(int fd, void* data, int offset, int size)
{
    int handle = fd & 0xFFFFFF;
    int device = fd >> 24;

    if (device == 1) {
        return CDVD_readstep(handle, data, offset, size);
    } else {
        gReadRequest.Unknown00 = 1;
        gReadRequest.fd = handle;
        gReadRequest.data = data;
        gReadRequest.offset = offset;
        gReadRequest.size = size;
        return 1;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_readexec__Fv);
#ifdef SKIP_ASM
// Does the host read FILEDEV_readreq queued: seeks unless the file is already there, reads, remembers where the
// file now is and finishes the running file operation with whether everything was read. Returns 0.
int FILEDEV_readexec(void)
{
    if (gReadRequest.Unknown00 != 0) {
        if (hostreadfd != gReadRequest.fd || hostreadpos != gReadRequest.offset) {
            sceLseek(gReadRequest.fd, gReadRequest.offset, SCE_SEEK_SET);
        }
        {
            int ok = sceRead(gReadRequest.fd, gReadRequest.data, gReadRequest.size) == gReadRequest.size;
            hostreadfd = gReadRequest.fd;
            hostreadpos = gReadRequest.offset + gReadRequest.size;
            gReadRequest.Unknown00 = 0;
            iFILESYS_CommandCompleteCallback(ok);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_write__FiPvii);
#ifdef SKIP_ASM
// Writes size bytes of data at offset in the device file fd, then finishes the running file operation. Returns 0.
int FILEDEV_write(int fshandle, void* buf, int offset, int bytes)
{
    fshandle &= 0xFFFFFF;
    sceLseek(fshandle, offset, SCE_SEEK_SET);
    sceWrite(fshandle, buf, bytes);
    iFILESYS_CommandCompleteCallback(1);
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_getsize__Fi);
#ifdef SKIP_ASM
// The size of a device file; the top byte of handle is the device (1 for the disc).
int FILEDEV_getsize(int handle)
{
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;
    int size;

    if (device == 1) {
        size = CDVD_getentry(fd, 0, 0, 0);
    } else {
        size = sceLseek(fd, 0, SCE_SEEK_END);
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filedev", FILEDEV_getstartsector__Fi);
#ifdef SKIP_ASM
// Takes a handle (type in the top byte, entry index in the low 24 bits); for type 1 gives the entry's sector
// (CDVD_getentry's last output), else 0.
int FILEDEV_getstartsector(int handle)
{
    int value;
    int type = handle >> 24;
    int index = handle & 0xFFFFFF;
    if (type == 1) {
        CDVD_getentry(index, 0, 0, &value);
    } else {
        value = 0;
    }
    return value;
}
#endif
