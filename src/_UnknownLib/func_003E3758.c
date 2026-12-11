#include "common.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003E3758", CDVD_scandir);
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
} tUnknownCdRecord;

// The CD file system state, as seen from cdstate (0x20 into it).
typedef struct {
    char Unknown00[0xC];
    int Sector;
} tUnknownCdState;

// One entry of the raw file list (0x108 bytes).
typedef struct {
    char Path[0x100];
    int Sector;
    int Size;
} tUnknownCdFile;

extern tUnknownCdState cdstate;
extern tUnknownCdFile* cdfilelist __attribute__((section(".data"))); // the raw file list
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
    tUnknownCdRecord* record;
    tUnknownCdFile* file;
    tUnknownCdState* state = &cdstate;
    char* path = cdcurrentpath;

    sectors--;
    savedSector = state->Sector;
    state->Sector = sector;
    record = CDVD_readsector();
    record = (tUnknownCdRecord*)((char*)record + record->Length);
    record = (tUnknownCdRecord*)((char*)record + record->Length);
    for (;;) {
        for (; record->Length != 0; record = (tUnknownCdRecord*)((char*)record + record->Length)) {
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
