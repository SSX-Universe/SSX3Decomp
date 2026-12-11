#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E4040", CDVD_init);
#ifdef SKIP_ASM
// An ISO 9660 directory record.
typedef struct {
    signed char Unknown00;      // the length of the record
    signed char Unknown01;
    unsigned int Unknown02;     // the sector
    unsigned int Unknown06;
    unsigned int Unknown0A;     // the size
    unsigned int Unknown0E;
    char Unknown12[7];
    unsigned char Unknown19;
    char Unknown1A;
    char Unknown1B;
    short Unknown1C;
    short Unknown1E;
    signed char Unknown20;      // the length of the name
    char Unknown21[1];
} __attribute__((packed)) tUnknownDirRecord;

typedef struct {
    char Unknown00[0x9C];
    tUnknownDirRecord Unknown9C; // the root directory
} __attribute__((packed)) tUnknownVolume;

typedef struct {
    char Unknown000[0x100];     // the path
    unsigned int Unknown100;    // the sector
    unsigned int Unknown104;    // the size
} tUnknownFileEntry;

typedef struct {
    char* Unknown0;             // the name
    unsigned int Unknown4;      // the sector
    unsigned int Unknown8;      // the size
    char* UnknownC;             // the path
} tUnknownBuiltinFile;

typedef struct {
    int Unknown00;
    void* (*Unknown04)(const char* name, int size, int flags); // allocates
    void (*Unknown08)(void* block);                            // frees
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    int Unknown18;
    int Unknown1C;
    tUnknownBuiltinFile* Unknown20;                            // a built-in file list
} tUnknown00450C10;

typedef struct {
    char* Unknown0; // the root directory's name
    int Unknown4;   // the name length
    int Unknown8;   // the media mode
    int UnknownC;
} tUnknown00450C58;

typedef struct {
    int Unknown00;
    unsigned int Unknown04;     // the number of files
    int Unknown08;              // the reader thread
    int Unknown0C;              // the semaphore
    int Unknown10;
    int Unknown14;
    int Unknown18;              // whether the table is sorted
    unsigned char Unknown1C[4]; // the read mode
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;              // the sector
    int Unknown30;
    char* Unknown34;
    void* Unknown38;            // the file table
    char* Unknown3C;            // the sector buffer
} tUnknown00519C40;

typedef struct {
    int Unknown00;
    void (*Unknown04)(void);    // the function
    void* Unknown08;            // the stack
    int Unknown0C;              // its size
    void* Unknown10;            // the global pointer
    int Unknown14;              // the priority
    int Unknown18;
    unsigned int Unknown1C;
    unsigned int Unknown20;
} tUnknownThreadParam;

typedef struct {
    int Unknown00;
    int Unknown04;              // the maximum count
    int Unknown08;              // the first count
    int Unknown0C;
    unsigned int Unknown10;
    unsigned int Unknown14;
} tUnknownSemaParam;

extern tUnknown00450C10 gFileSysOpts;
extern tUnknown00450C58 cdoptions;
extern tUnknownFileEntry* cdfilelist __attribute__((section(".data")));
extern unsigned int cdnumfiles __attribute__((section(".data")));     // the number of files listed
extern int cdhashseed __attribute__((section(".data")));              // the hash seed
extern tUnknown00519C40 gDiscState;
extern char D_00495DE0[];           // "Named Dir"
extern char D_00495DF0[];           // "/"
extern char cdsectorbuffer[];           // the sector buffer
extern char D_0051A480[];           // the callback thread's stack
extern char D_0051AC80[];           // the reader thread's stack
extern char cdcurrentpath[];           // the current path
extern int D_004A30F0[];             // the global pointer

void MEM_fill(void* dest, int value, int size);
void MEM_clear(void* dest, int size);
int sceCdInit(int mode);
void sceCdMmode(int mode);
int sceCdDiskReady(int mode);
int sceCdGetDiskType(void);
int sceCdGetToc(void* toc);
void FlushCache(int mode);
char* strcpy(char* dest, const char* source);
char* strcat(char* dest, const char* source);
int strlen(const char* string);
int strncmp(const char* a, const char* b, int count);
tUnknownDirRecord* CDVD_readsector(void);                                   // reads the current sector
void CDVD_scandir(unsigned int sector, unsigned int count);              // lists a directory
int CDVD_buildfiletable(tUnknownFileEntry* list, void* table, int count, int seed); // builds the file table
int CreateSema(void* param);
int CreateThread(void* param);
int StartThread(int thread, void* arg);
void sceCdInitEeCB(int priority, void* stack, int size);
int sceCdCallback(void* function);
void CDVD_readerthread(void);           // the reader thread
void CDVD_readcallback(void);           // the read callback
void CDVD_checkread(void);           // checks for a failed read
void SYNCTASK_add(void (*task)(void), int a, int b);

// Starts the CD file system and builds its file table of up to n files; returns the number of files, or 0
// (CDVD_initFileSystem in the DevvyDont decomp; name kept func_).
unsigned int CDVD_init(unsigned int n, void* files)
{
    tUnknownThreadParam tp;
    tUnknownSemaParam sp;
    char toc[0x1000];
    char path[0x100];
    char name[0x10];
    int ok;
    tUnknownBuiltinFile* builtinFile;
    tUnknownFileEntry* dirEntry;
    char* pathChar;
    tUnknownVolume* pvd;
    tUnknownDirRecord* rec;

    ok = 0;
    MEM_fill(&gDiscState, 0, 0x40);
    MEM_fill(files, 0, (cdoptions.Unknown4 + 0xC) * n);
    if (sceCdInit(0) == 0) {
        return 0;
    }
    sceCdMmode(cdoptions.Unknown8);
    sceCdDiskReady(0);
    if (sceCdGetDiskType() == 18 || sceCdGetDiskType() == 20) {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    sceCdDiskReady(0);
    sceCdGetToc(toc);
    gDiscState.Unknown1C[1] = 1;
    gDiscState.Unknown2C = 0x10;
    gDiscState.Unknown1C[0] = 0;
    gDiscState.Unknown1C[2] = 0;
    FlushCache(0);
    cdfilelist = gFileSysOpts.Unknown04(D_00495DE0, n * 264, 0);
    MEM_clear(cdfilelist, n * 264);
    if (gFileSysOpts.Unknown20 != 0) {
        builtinFile = gFileSysOpts.Unknown20;
        dirEntry = cdfilelist;
        while (*builtinFile->Unknown0 != 0) {
            strcpy(path, builtinFile->UnknownC + 7);
            for (pathChar = path; *pathChar != 0; pathChar++) {
                if (*pathChar == '\\') {
                    *pathChar = '/';
                }
            }
            strcpy(name, builtinFile->Unknown0);
            name[strlen(builtinFile->Unknown0) - 2] = 0;
            strcat(path, name);
            strcpy(dirEntry->Unknown000, path);
            dirEntry->Unknown100 = builtinFile->Unknown4;
            dirEntry->Unknown104 = builtinFile->Unknown8;
            cdnumfiles++;
            dirEntry++;
            builtinFile++;
        }
    } else {
        pvd = (tUnknownVolume*)CDVD_readsector();
        cdcurrentpath[1] = 0;
        cdcurrentpath[0] = '/';
        if (*cdoptions.Unknown0 != 0) {
            gDiscState.Unknown2C = pvd->Unknown9C.Unknown02;
            for (rec = CDVD_readsector(); (char*)rec <= cdsectorbuffer + 0x800; rec = (tUnknownDirRecord*)((char*)rec + rec->Unknown00)) {
                if (strncmp(rec->Unknown21, cdoptions.Unknown0, rec->Unknown20) == 0) {
                    strcat(cdcurrentpath, cdoptions.Unknown0);
                    strcat(cdcurrentpath, D_00495DF0);
                    CDVD_scandir(rec->Unknown02, (rec->Unknown0A + 0x7FF) >> 11);
                    break;
                }
            }
        } else {
            CDVD_scandir(pvd->Unknown9C.Unknown02, (pvd->Unknown9C.Unknown0A + 0x7FF) >> 11);
        }
    }
    if (n < cdnumfiles) {
        gFileSysOpts.Unknown08(cdfilelist);
        cdfilelist = 0;
        cdnumfiles = 0;
        return 0;
    }
    gDiscState.Unknown38 = files;
    gDiscState.Unknown04 = cdnumfiles;
    gDiscState.Unknown18 = CDVD_buildfiletable(cdfilelist, files, cdnumfiles, cdhashseed);
    gFileSysOpts.Unknown08(cdfilelist);
    cdnumfiles = 0;
    sp.Unknown08 = 0;
    sp.Unknown04 = 0x20;
    cdfilelist = 0;
    gDiscState.Unknown0C = CreateSema(&sp);
    tp.Unknown04 = CDVD_readerthread;
    tp.Unknown08 = D_0051AC80;
    tp.Unknown10 = D_004A30F0;
    tp.Unknown0C = 0x4000;
    tp.Unknown14 = 0xC;
    tp.Unknown20 = 0;
    gDiscState.Unknown08 = CreateThread(&tp);
    StartThread(gDiscState.Unknown08, 0);
    sceCdInitEeCB(11, D_0051A480, 0x800);
    sceCdCallback(CDVD_readcallback);
    gDiscState.Unknown3C = cdsectorbuffer;
    SYNCTASK_add(CDVD_checkread, 0, 0);
    return gDiscState.Unknown04;
}
#endif
