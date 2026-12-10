#include "common.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003E3758", func_003E3758);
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

// The CD file system state, as seen from D_00519C60 (0x20 into it).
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

extern tUnknownCdState D_00519C60;
extern tUnknownCdFile* D_00450C68 __attribute__((section(".data"))); // the raw file list
extern int D_00450C6C __attribute__((section(".data")));             // the number of files in it
extern char D_0051EC80[];          // the path the walk is at
extern char D_00519C80[];          // the sector buffer

void* func_003E3618(void); // reads the current sector into the buffer
void MEM_copy(void* dest, void* source, int count);

// 85.19%: same behaviour, see docs/problematic_functions.md. EA realcore CD file code (C).
// Walks a CD directory (sector and number of sectors), recursing into subdirectories, and appends every file to the
// raw file list with its full path, sector and size.
void func_003E3758(int sector, int sectors)
{
    char name[0x10];
    char saved[0x100];
    char copy[0x800];
    int savedSector;
    tUnknownCdRecord* record;
    tUnknownCdFile* file;
    tUnknownCdState* state = &D_00519C60;
    char* path = D_0051EC80;

    sectors--;
    savedSector = state->Sector;
    state->Sector = sector;
    record = func_003E3618();
    record = (tUnknownCdRecord*)((char*)record + record->Length);
    record = (tUnknownCdRecord*)((char*)record + record->Length);
    for (;;) {
        while (record->Length != 0) {
            if (record->Flags & 2) {
                memcpy(name, record->Name, record->NameLength);
                name[record->NameLength] = '/';
                name[record->NameLength + 1] = 0;
                strcpy(saved, D_0051EC80);
                strcat(D_0051EC80, name);
                MEM_copy(copy, D_00519C80, 0x800);
                func_003E3758(record->Sector, (record->Size + 0x7FF) >> 11);
                MEM_copy(D_00519C80, copy, 0x800);
                strcpy(D_0051EC80, saved);
                record = (tUnknownCdRecord*)((char*)record + record->Length);
                continue;
            }
                MEM_copy(name, record->Name, record->NameLength - 2);
                name[record->NameLength - 2] = 0;
                if (name[record->NameLength - 3] == '.') {
                    name[record->NameLength - 3] = 0;
                }
                file = &D_00450C68[D_00450C6C];
                strcpy(file->Path, D_0051EC80);
                strcat(file->Path, name);
                file->Sector = record->Sector;
                file->Size = record->Size;
                D_00450C6C++;
            record = (tUnknownCdRecord*)((char*)record + record->Length);
        }
        if (sectors == 0) {
            break;
        }
        sectors--;
        state->Sector++;
        record = func_003E3618();
    }
    state->Sector = savedSector;
}
#endif
