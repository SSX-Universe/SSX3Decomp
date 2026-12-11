#include "common.h"
#include "string.h"

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_hashname);
#ifdef SKIP_ASM
unsigned int strlen(const char* s);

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
// An ISO 9660 directory record.
typedef struct __attribute__((packed)) {
    signed char Length;
    char Unknown01;
    int Sector;
    char Unknown06[4];
    unsigned int Size;
    char Unknown0E[0xB];
    unsigned char Flags; // 2: a directory
    char Unknown1A[6];
    signed char NameLength;
    char Name[1];
} tCdRecord;

// The CD file system state, as seen from cdstate (0x20 into it).
typedef struct {
    char Unknown00[0xC];
    int Sector;
} tCdState;

// One entry of the raw file list (0x108 bytes).
typedef struct {
    char Path[0x100];
    int Sector;
    int Size;
} tCdFile;

extern tCdState cdstate;
extern tCdFile* cdfilelist __attribute__((section(".data"))); // the raw file list
extern int cdnumfiles __attribute__((section(".data")));             // the number of files in it
extern char cdcurrentpath[];          // the path the walk is at
extern char cdsectorbuffer[];          // the sector buffer

void* CDVD_readsector(void); // reads the current sector into the buffer
void MEM_copy(void* dest, void* source, int count);

// 86.36%: same behaviour, see docs/problematic_functions.md. EA realcore CD file code (C).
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
    tCdState* state = &cdstate;
    char* path = cdcurrentpath;

    sectors--;
    savedSector = state->Sector;
    state->Sector = sector;
    record = CDVD_readsector();
    record = (tCdRecord*)((char*)record + record->Length);
    record = (tCdRecord*)((char*)record + record->Length);
    for (;;) {
        for (; record->Length != 0; record = (tCdRecord*)((char*)record + record->Length)) {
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
        }
        if (sectors == 0) {
            break;
        }
        sectors--;
        state->Sector++;
        record = CDVD_readsector();
    }
    state->Sector = savedSector;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", fi_cmp);
#ifdef SKIP_ASM
extern int D_0051ED80[];

// Compares two unsigned words, counting the equal pairs in D_0051ED80.
int fi_cmp(const unsigned int* a, const unsigned int* b)
{
    long difference = (long)*a - (long)*b;
    if (difference < 0) {
        return -1;
    }
    if (difference > 0) {
        return 1;
    }
    D_0051ED80[0]++;
    return 0;
}
#endif
