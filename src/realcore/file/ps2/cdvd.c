#include "common.h"
#include "string.h"
#include "eekernel.h"
#include "libcdvd.h"
#include "stdlib.h"
#include "ctype.h"
#include "filesys.h"

// EA realcore's PS2 disc file system: an ISO 9660 directory walk into a hashed, sorted file table, and the reads
// behind FILEDEV_* for device 1 (C; the PSP build's equivalent is file/psp/dvd_umd.cpp).

// An ISO 9660 directory record.
typedef struct __attribute__((packed)) {
    /* 0x00 */ signed char Length;
    /* 0x01 */ char Unknown01;
    /* 0x02 */ int Sector;
    /* 0x06 */ char Unknown06[4];
    /* 0x0A */ unsigned int Size;
    /* 0x0E */ char Unknown0E[0xB];
    /* 0x19 */ unsigned char Flags; // 2: a directory
    /* 0x1A */ char Unknown1A[6];
    /* 0x20 */ signed char NameLength;
    /* 0x21 */ char Name[1];
} tCdRecord;

// The primary volume descriptor; only the root directory's record is named.
typedef struct __attribute__((packed)) {
    /* 0x00 */ char Unknown00[0x9C];
    /* 0x9C */ tCdRecord Root;
} tCdVolume;

// One entry of the raw file list (0x108 bytes).
typedef struct {
    /* 0x000 */ char Path[0x100];
    /* 0x100 */ int Sector;
    /* 0x104 */ int Size;
} tCdFile;

// One entry of the sorted file table: the path's hash, then the path (cdoptions.NameLength bytes).
typedef struct {
    /* 0x0 */ unsigned int Hash;
    /* 0x4 */ unsigned int Sector;
    /* 0x8 */ int Size;
    /* 0xC */ char Name[4];
} tCdEntry;

// A file built into the executable's list (gFileSysOpts.Unknown20), used instead of the disc's directories.
typedef struct {
    /* 0x0 */ char* Name;
    /* 0x4 */ unsigned int Sector;
    /* 0x8 */ unsigned int Size;
    /* 0xC */ char* Path;
} tCdBuiltinFile;

// The read in progress.
typedef struct {
    /* 0x00 */ int Chunk;     // the bytes of this step
    /* 0x04 */ int Remaining; // the bytes after it
    /* 0x08 */ int Head;      // where the data starts in the sector
    /* 0x0C */ int Sector;
    /* 0x10 */ int Sectors;
    /* 0x14 */ char* Dest;
} tCdRead;

// The CD file system state.
typedef struct {
    /* 0x00 */ int Flags;    // 1: through the sector buffer; 2: reading; 4: failed; 8: wake the reader
    /* 0x04 */ unsigned int Count; // the number of files in the table
    /* 0x08 */ int Thread;   // the reader thread
    /* 0x0C */ int Sema;
    /* 0x10 */ int Retries;  // read retries left
    /* 0x14 */ int Cached;   // the sector in the sector buffer
    /* 0x18 */ int HashSeed; // the seed the table was hashed with
    /* 0x1C */ sceCdRMode ReadMode;
    /* 0x20 */ tCdRead Read;
    /* 0x38 */ char* Table;
    /* 0x3C */ char* Buffer; // the sector buffer
} tCdState;

tCdState gDiscState; // the CD file system state (bx/ps2main reads its flags)
tCdOptions cdoptions = { "", 0x100, 0, 0 };
tCdFile* cdfilelist = 0;       // the raw file list
unsigned int cdnumfiles = 0;   // the number of files in it
int hashseed = 0x1505;       // the first hash seed (PSP name: UMDVD_init's, same value)
// The unit's .bss (0x00519C80 to 0x0051ED84), in retail's order.
#ifdef SKIP_ASM
static char cdsectorbuffer[0x800] __attribute__((aligned(64)));  // the sector buffer
static char cdcallbackstack[0x800]; // descriptive name: the callback thread's stack
static char cdreaderstack[0x4000];  // descriptive name: the reader thread's stack
static char cdcurrentpath[0x100];   // the path the directory walk is at
static int hashcollision;           // fi_cmp counts the equal hashes in it (name from the PSP dvd_umd.cpp)
#endif
extern char D_00495DE0[];      // "Named Dir"
extern char D_00495DF0[];      // "/"
extern int D_004A30F0[];       // the global pointer

// realmem.h and synctask.h are C++-only for now.
void MEM_copy(void* dest, const void* source, int count);
void MEM_fill(void* dest, unsigned int val, int count);
void MEM_clear(void* dest, int count);
void SYNCTASK_add(void* func, int interval, int delay);
void SYNCTASK_del(void* func);

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_alarmsignal);
#ifdef SKIP_ASM
// A handler's tail: signals the semaphore in its third argument, then switches interrupts back on.
void CDVD_alarmsignal(int id, unsigned short time, void* sema)
{
    iSignalSema((int)sema);
    __asm__ volatile("sync");
    __asm__ volatile("ei");
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_sleep);
#ifdef SKIP_ASM
// Sleeps on a semaphore that an alarm signals.
void CDVD_sleep(int time)
{
    struct SemaParam param;
    int sema;
    unsigned short ticks = time;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    SetAlarm(ticks, CDVD_alarmsignal, (void*)sema);
    WaitSema(sema);
    DeleteSema(sema);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readsector);
#ifdef SKIP_ASM
// Reads the disc sector in the state's sector word into the sector buffer and returns the buffer. Retries until the
// read reports no error, sleeping between polls; after ten failures the CD library is initialised again.
char* CDVD_readsector(void)
{
    int tries = 10;
    int busy;
    int ok;
    do {
        if (tries == 0) {
            sceCdInit(SCECdINIT);
            tries = 10;
            sceCdMmode(cdoptions.MediaMode);
        }
        sceCdDiskReady(0);
        while (sceCdRead(gDiscState.Read.Sector, 1, cdsectorbuffer, &gDiscState.ReadMode) == 0) {
            CDVD_sleep(0x1E0);
        }
        do {
            busy = sceCdSync(1);
            CDVD_sleep(0x1E0);
        } while (busy != 0);
        ok = sceCdGetError() == 0;
        if (!ok) {
            tries--;
        }
    } while (!ok);
    return cdsectorbuffer;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_hashname);
#ifdef SKIP_ASM
// A hash of a non-empty string, last character first.
int CDVD_hashname(const char* name, int hash)
{
    const char* p = name + strlen(name) - 1;
    do {
        int c = *p;
        p--;
        hash = hash * 33 + c;
    } while (p >= name);
    return hash;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_scandir);
#ifdef SKIP_ASM
// EA realcore CD file code (C).
// Walks a CD directory (sector and number of sectors), recursing into subdirectories, and appends every file to the
// raw file list with its full path, sector and size.
void CDVD_scandir(int sector, int sectors)
{
    char name[0x10];
    char saved[0x100];
    char copy[0x800];
    int savedSector;
    tCdRecord* record;
    tCdFile* file;
    tCdRead* state = &gDiscState.Read;

    savedSector = state->Sector;
    state->Sector = sector;
    record = (tCdRecord*)CDVD_readsector();
    sectors--;
    // Skip the "." and ".." records.
    record = (tCdRecord*)((char*)record + record->Length);
    record = (tCdRecord*)((char*)record + record->Length);
    while (1) {
        if (record->Length == 0) {
            if (sectors != 0) {
                sectors--;
                state->Sector++;
                record = (tCdRecord*)CDVD_readsector();
                continue;
            }
            break;
        }
        if (record->Flags & 2) {
            memcpy(name, record->Name, record->NameLength);
            name[record->NameLength] = '/';
            name[record->NameLength + 1] = 0;
            strcpy(saved, cdcurrentpath);
            strcat(cdcurrentpath, name);
            MEM_copy(copy, cdsectorbuffer, 0x800);
            CDVD_scandir(record->Sector, (record->Size + 0x7FF) >> 11);
            MEM_copy(cdsectorbuffer, copy, 0x800);
            strcpy(cdcurrentpath, saved);
        } else {
            MEM_copy(name, record->Name, record->NameLength - 2);
            name[record->NameLength - 2] = 0;
            if (name[record->NameLength - 3] == '.') {
                name[record->NameLength - 3] = 0;
            }
            file = &cdfilelist[cdnumfiles];
            strcpy(file->Path, cdcurrentpath);
            strcat(file->Path, name);
            file->Sector = record->Sector;
            file->Size = record->Size;
            cdnumfiles++;
        }
        record = (tCdRecord*)((char*)record + record->Length);
    }
    state->Sector = savedSector;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", fi_cmp);
#ifdef SKIP_ASM
// Compares two table entries by hash (an unsigned word), counting the equal pairs in hashcollision.
int fi_cmp(const void* a, const void* b)
{
    long difference = (long)*(const unsigned int*)a - (long)*(const unsigned int*)b;
    if (difference < 0) {
        return -1;
    }
    if (difference > 0) {
        return 1;
    }
    hashcollision++;
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_buildfiletable);
#ifdef SKIP_ASM
// Builds the sorted CD file table from the raw directory list and returns the hash seed it settled on (devvy
// CDVD_buildFileTable). Each 0x108-byte source entry (path, sector at +0x100, size at +0x104) becomes
// {hash, sector, size, path} in entries of path length + 12 bytes; equal hashes make the seed seed * 101 + 7 and start over.
int CDVD_buildfiletable(char* source, char* dest, int count, int seed)
{
    int done = 0;
    char* destEntry;
    do {
        char* sourceEntry;
        destEntry = dest;
        sourceEntry = source;
        if (count > 0) {
            int i = count;
            do {
                int size;
                *(int*)destEntry = CDVD_hashname(sourceEntry, seed);
                ((int*)destEntry)[1] = *(int*)(sourceEntry + 0x100);
                ((int*)destEntry)[2] = *(int*)(sourceEntry + 0x104);
                if (cdoptions.NameLength > 0) {
                    strcpy(destEntry + 0xC, sourceEntry);
                }
                size = cdoptions.NameLength;
                i--;
                sourceEntry += 0x108;
                destEntry += size + 0xC;
            } while (i != 0);
        }
        hashcollision = 0;
        qsort(dest, count, cdoptions.NameLength + 0xC, fi_cmp);
        if (hashcollision != 0) {
            seed = seed * 101 + 7;
        } else {
            done = 1;
        }
    } while (!done);
    return seed;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readcallback);
#ifdef SKIP_ASM
// The CD library's callback: wakes the reader thread.
int CDVD_readcallback(void)
{
    return iSignalSema(gDiscState.Sema);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_issueread);
#ifdef SKIP_ASM
// Issues the CD read of the current step (CDVD_issueStepRead in DevvyDont's decomp): the sectors from the step's
// sector go into the sector buffer when flag bit 0 is set, else straight into the destination. Up to three tries,
// sleeping and syncing between them; sets flag 2 (reading) on success, flags 2 and 4 (failed, for the recovery in
// CDVD_checkread) otherwise.
void CDVD_issueread(void)
{
    tCdRead* read = &gDiscState.Read;
    tCdState* state = &gDiscState;
    char* readBuf;
    int ok;
    int i;

    if (state->Flags & 1) {
        readBuf = state->Buffer;
    } else {
        readBuf = read->Dest;
    }
    ok = 0;
    for (i = 0; i < 3; i++) {
        if (sceCdRead(read->Sector, read->Sectors, readBuf, &gDiscState.ReadMode) != 0) {
            gDiscState.Flags |= 2;
            ok = 1;
            break;
        }
        CDVD_sleep((unsigned short)(i + 1));
        sceCdSync(0);
    }
    if (!ok) {
        gDiscState.Flags |= 6;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readerthread);
#ifdef SKIP_ASM
// The CD reader thread: waits on the semaphore for each finished CD command and moves the current disc read on
// (CDVD_readerThread in DevvyDont's decomp). Never returns.
void CDVD_readerthread(void)
{
    tCdRead* read = &gDiscState.Read;

    while (1) {
        int flags;
        WaitSema(gDiscState.Sema);
        if (sceCdGetError() != 0 || (gDiscState.Flags & 8)) {
            flags = gDiscState.Flags & ~8;
            gDiscState.Flags = flags;
            if (flags & 2) {
                if (--gDiscState.Retries > 0) {
                    CDVD_issueread();
                } else {
                    gDiscState.Flags = flags | 4;
                }
            }
            continue;
        }
        if (gDiscState.Flags & 1) {
            gDiscState.Flags &= ~1;
            gDiscState.Cached = read->Sector;
            MEM_copy(read->Dest, gDiscState.Buffer + read->Head, read->Chunk);
        }
        if (read->Remaining > 0) {
            read->Dest += read->Chunk;
            read->Head = 0;
            read->Sector += read->Sectors;
            if (read->Remaining < 0x800) {
                read->Chunk = read->Remaining;
                gDiscState.Flags |= 1;
                read->Sectors = 1;
            } else if (((int)read->Dest & 0x3F) != 0) {
                read->Chunk = 0x800;
                gDiscState.Flags |= 1;
                read->Sectors = 1;
            } else {
                int bytes = read->Remaining & -0x800;
                gDiscState.Flags &= ~1;
                read->Sectors = bytes >> 11;
                read->Chunk = bytes;
            }
            read->Remaining -= read->Chunk;
            CDVD_issueread();
        } else {
            gDiscState.Flags &= ~2;
            iFILESYS_CommandCompleteCallback(1);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_recoverread);
#ifdef SKIP_ASM
// Recovers a failed disc read synchronously and restarts the callback thread (CDVD_recoverRead in the DevvyDont
// decomp).
int CDVD_recoverread(void)
{
    tCdRead req;
    int tries;
    int busy;

    tries = 0;
    sceCdCallback(0);
    MEM_copy(&req, &gDiscState.Read, 0x18);
    do {
        tries++;
        while (sceCdInit(SCECdINIT) == 0) {
            CDVD_sleep(7200);
            while (sceCdInit(SCECdEXIT) == 0) {
                CDVD_sleep(7200);
            }
        }
        sceCdMmode(cdoptions.MediaMode);
        CDVD_sleep((unsigned short)(tries * 0x1E0));
        while (sceCdRead(0x10, 1, gDiscState.Buffer, &gDiscState.ReadMode) == 0) {
            CDVD_sleep((unsigned short)(tries * 0x1E0));
        }
        do {
            busy = sceCdSync(1);
            CDVD_sleep((unsigned short)(tries * 0x1E0));
        } while (busy != 0);
        if (sceCdGetError() == 0 && req.Sectors > 0) {
            do {
                sceCdDiskReady(0);
                while (sceCdRead(req.Sector, 1, (gDiscState.Flags & 1) ? gDiscState.Buffer : req.Dest,
                                 &gDiscState.ReadMode) == 0) {
                    CDVD_sleep((unsigned short)(tries * 0x1E0));
                }
                do {
                    busy = sceCdSync(1);
                    CDVD_sleep((unsigned short)(tries * 0x1E0));
                } while (busy != 0);
                if (sceCdGetError() != 0) {
                    CDVD_sleep(7200);
                    break;
                }
                req.Sector++;
                req.Sectors--;
                req.Dest += 0x800;
                req.Chunk -= 0x800;
            } while (req.Sectors > 0);
        }
    } while (sceCdGetError() != 0);
    sceCdInitEeCB(11, cdcallbackstack, 0x800);
    sceCdCallback(CDVD_readcallback);
    SignalSema(gDiscState.Sema);
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_checkread);
#ifdef SKIP_ASM
// The synchronous task: recovers a read that failed (flags 2 and 4).
int CDVD_checkread(void)
{
    if ((gDiscState.Flags & 6) == 6) {
        gDiscState.Flags &= ~6;
        CDVD_recoverread();
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_init);
#ifdef SKIP_ASM
// Starts the CD file system and builds its file table of up to n files; returns the number of files, or 0
// (CDVD_initFileSystem in the DevvyDont decomp).
unsigned int CDVD_init(unsigned int n, void* files)
{
    struct ThreadParam tp;
    struct SemaParam sp;
    unsigned char toc[0x1000];
    char path[0x100];
    char name[0x10];
    int ok;
    tCdBuiltinFile* builtinFile;
    tCdFile* dirEntry;
    char* pathChar;
    tCdVolume* pvd;
    tCdRecord* rec;

    ok = 0;
    MEM_fill(&gDiscState, 0, 0x40);
    MEM_fill(files, 0, (cdoptions.NameLength + 0xC) * n);
    if (sceCdInit(SCECdINIT) == 0) {
        return 0;
    }
    sceCdMmode(cdoptions.MediaMode);
    sceCdDiskReady(0);
    if (sceCdGetDiskType() == SCECdPS2CD || sceCdGetDiskType() == SCECdPS2DVD) {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    sceCdDiskReady(0);
    sceCdGetToc(toc);
    gDiscState.ReadMode.spindlctrl = 1;
    gDiscState.Read.Sector = 0x10;
    gDiscState.ReadMode.trycount = 0;
    gDiscState.ReadMode.datapattern = SCECdSecS2048;
    FlushCache(0);
    cdfilelist = (tCdFile*)gFileSysOpts.malloc(D_00495DE0, n * 264, 0);
    MEM_clear(cdfilelist, n * 264);
    if (gFileSysOpts.Unknown20 != 0) {
        builtinFile = (tCdBuiltinFile*)gFileSysOpts.Unknown20;
        dirEntry = cdfilelist;
        while (*builtinFile->Name != 0) {
            strcpy(path, builtinFile->Path + 7);
            for (pathChar = path; *pathChar != 0; pathChar++) {
                if (*pathChar == '\\') {
                    *pathChar = '/';
                }
            }
            strcpy(name, builtinFile->Name);
            name[strlen(builtinFile->Name) - 2] = 0;
            strcat(path, name);
            strcpy(dirEntry->Path, path);
            dirEntry->Sector = builtinFile->Sector;
            dirEntry->Size = builtinFile->Size;
            cdnumfiles++;
            dirEntry++;
            builtinFile++;
        }
    } else {
        pvd = (tCdVolume*)CDVD_readsector();
        cdcurrentpath[1] = 0;
        cdcurrentpath[0] = '/';
        if (*cdoptions.Root != 0) {
            gDiscState.Read.Sector = pvd->Root.Sector;
            for (rec = (tCdRecord*)CDVD_readsector(); (char*)rec <= cdsectorbuffer + 0x800;
                 rec = (tCdRecord*)((char*)rec + rec->Length)) {
                if (strncmp(rec->Name, cdoptions.Root, rec->NameLength) == 0) {
                    strcat(cdcurrentpath, cdoptions.Root);
                    strcat(cdcurrentpath, D_00495DF0);
                    CDVD_scandir(rec->Sector, (rec->Size + 0x7FF) >> 11);
                    break;
                }
            }
        } else {
            CDVD_scandir(pvd->Root.Sector, (pvd->Root.Size + 0x7FF) >> 11);
        }
    }
    if (n < cdnumfiles) {
        gFileSysOpts.free(cdfilelist);
        cdfilelist = 0;
        cdnumfiles = 0;
        return 0;
    }
    gDiscState.Table = files;
    gDiscState.Count = cdnumfiles;
    gDiscState.HashSeed = CDVD_buildfiletable((char*)cdfilelist, files, cdnumfiles, hashseed);
    gFileSysOpts.free(cdfilelist);
    cdnumfiles = 0;
    sp.initCount = 0;
    sp.maxCount = 0x20;
    cdfilelist = 0;
    gDiscState.Sema = CreateSema(&sp);
    tp.entry = (void (*)(void*))CDVD_readerthread;
    tp.stack = cdreaderstack;
    tp.gpReg = D_004A30F0;
    tp.stackSize = 0x4000;
    tp.initPriority = 0xC;
    tp.option = 0;
    gDiscState.Thread = CreateThread(&tp);
    StartThread(gDiscState.Thread, 0);
    sceCdInitEeCB(11, cdcallbackstack, 0x800);
    sceCdCallback(CDVD_readcallback);
    gDiscState.Buffer = cdsectorbuffer;
    SYNCTASK_add(CDVD_checkread, 0, 0);
    return gDiscState.Count;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_restore);
#ifdef SKIP_ASM
// Stops the CD file system: the sync task, the callback, the reader thread and its semaphore.
void CDVD_restore(void)
{
    SYNCTASK_del(CDVD_checkread);
    sceCdCallback(0);
    TerminateThread(gDiscState.Thread);
    DeleteThread(gDiscState.Thread);
    DeleteSema(gDiscState.Sema);
    sceCdInit(SCECdEXIT);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_findfile);
#ifdef SKIP_ASM
// 99.75%: first-byte load and slash test use different registers, see docs/problematic_functions.md.
// Looks a path up in the disc's hashed file table and gives its 1-based entry number (CDVD_findFileNumber in
// DevvyDont's decomp). Builds an upper-cased copy of the path with a backslash turned into '/' and exactly
// one leading '/', hashes it and binary-searches the table. Returns 1 and the number in *index when found, 0 otherwise.
int CDVD_findfile(const char* path, unsigned int mode, int* index)
{
    char buffer[256];
    int key;
    char* bufferCursor;
    const char* pathCursor;
    char* found;
    char current;

    pathCursor = path;
    current = *pathCursor++;
    buffer[0] = '/';
    bufferCursor = buffer + 1;
    if (current != '/') {
        pathCursor = path;
    }
    while (*pathCursor != 0) {
        current = *pathCursor;
        if (current == 0x5C) {
            *bufferCursor = '/';
        } else {
            int c = current;
            int upper = c - 0x20;
            if (!islower(c)) {
                upper = c;
            }
            *bufferCursor = upper;
        }
        pathCursor++;
        bufferCursor++;
    }
    *bufferCursor = 0;
    key = CDVD_hashname(buffer, gDiscState.HashSeed);
    found = bsearch(&key, gDiscState.Table, gDiscState.Count, cdoptions.NameLength + 0xC, fi_cmp);
    if (found == 0) {
        *index = 0;
        return 0;
    }
    *index = (unsigned int)(found - gDiscState.Table) / (unsigned int)(cdoptions.NameLength + 0xC) + 1;
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readstep);
#ifdef SKIP_ASM
// Plans the next step of a read: whole sectors straight to the destination when it is aligned for DMA, else one
// sector through the buffer.
static inline void NextStep(tCdRead* read, int count)
{
    if (count < 0x800) {
        read->Sectors = 1;
        gDiscState.Flags |= 1;
        read->Chunk = count;
    } else if ((int)read->Dest & 0x3F) {
        read->Sectors = 1;
        gDiscState.Flags |= 1;
        read->Chunk = 0x800;
    } else {
        gDiscState.Flags &= ~1;
        read->Chunk = count & ~0x7FF;
        read->Sectors = read->Chunk / 0x800;
    }
}

// The size is clamped in place with an if on entry->Size - offset: the arm is two insns, so the first jump pass
// can't turn it into a conditional move, and the branch keeps offset % 0x800 out of the first block, which lets GCSE
// share offset + 0x7ff with the later offset / 0x800.
// Starts reading from a file (a table index from 1), taking what it can from the sector already in the buffer.
// Returns the number of bytes the read will give.
int CDVD_readstep(int file, void* data, int offset, int size)
{
    tCdEntry* entry = (tCdEntry*)(gDiscState.Table + (file - 1) * (cdoptions.NameLength + 0xC));
    tCdRead* read = &gDiscState.Read;

    if (entry->Size - offset < size) {
        size = entry->Size - offset;
    }

    read->Head = offset % 0x800;
    read->Dest = data;
    if (read->Head != 0) {
        read->Sectors = 1;
        gDiscState.Flags |= 1;
        read->Chunk = read->Head + size > 0x800 ? 0x800 - read->Head : size;
    } else {
        NextStep(read, size);
    }
    read->Remaining = size - read->Chunk;
    read->Sector = entry->Sector + offset / 0x800;
    if (read->Sector == gDiscState.Cached && read->Chunk <= 0x800) {
        MEM_copy(read->Dest, gDiscState.Buffer + read->Head, read->Chunk);
        if (read->Remaining > 0) {
            read->Head = 0;
            read->Dest += read->Chunk;
            read->Sector++;
            NextStep(read, read->Remaining);
            read->Remaining -= read->Chunk;
        } else {
            gDiscState.Flags &= ~2;
            iFILESYS_CommandCompleteCallback(1);
            return size;
        }
    }
    gDiscState.Flags |= 0xA;
    gDiscState.Retries = 3;
    SignalSema(gDiscState.Sema);
    return size;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_getentry);
#ifdef SKIP_ASM
// Copies out one entry's name and values; index is from 1. Returns the size.
int CDVD_getentry(int index, char* name, int* first, int* second)
{
    int size = cdoptions.NameLength;
    tCdEntry* entry = (tCdEntry*)(gDiscState.Table + (index - 1) * (size + 0xC));
    if (name) {
        strncpy(name, entry->Name, size);
    }
    if (first) {
        *first = entry->Size;
    }
    if (second) {
        *second = entry->Sector;
    }
    return entry->Size;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_findentry);
#ifdef SKIP_ASM
// Looks the name up and gives its table entry, 0 if it isn't there.
char* CDVD_findentry(const char* name)
{
    int index;
    if (CDVD_findfile(name, 0, &index)) {
        return gDiscState.Table + (index - 1) * (cdoptions.NameLength + 0xC);
    }
    return 0;
}
#endif
