#include "common.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003D2350", PATH_addmapfile);
#ifdef SKIP_ASM
// A path data file's header ('PFDx', version 4); the node offsets follow it.
typedef struct {
    int magic;                  // 0x00
    unsigned char version;      // 0x04
    char Unknown05[7];
    unsigned char project;      // 0x0C
    unsigned char Unknown0D;    // 0x0D
    char Unknown0E;
    unsigned char Unknown0F;    // 0x0F
    unsigned char Unknown10;    // 0x10
    char Unknown11;
    unsigned short nodes;       // 0x12
    char Unknown14[0xC];
} tUnknownPathHeader;

// A path player slot.
typedef struct {
    char Unknown00[0xC];
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    int Unknown18;
    char Unknown1C[0x14];
    int id;                     // 0x30
    tUnknownPathHeader* file;   // 0x34: non-zero while the slot is in use
    short* nodeOffsets;         // 0x38
    char* Unknown3C;
    short* Unknown40;
    char* Unknown44;
    int* Unknown48;
    int* Unknown4C;
    char* Unknown50;
    char* Unknown54;
    char Unknown58[0xDC - 0x58];
    int UnknownDC[16];
    char Unknown11C[0x928 - 0x11C];
} tUnknownPathPlayer;

extern tUnknownPathPlayer D_00517610[];
extern int D_0044F430;                   // the selected id
extern unsigned char D_0044F42C;         // set once the library is initialised
extern tUnknownPathPlayer* D_0044F420;   // the selected slot

int PATHI_init(void);
int PATHI_switchvoice(int id);

// 96.51%: same behaviour, see docs/problematic_functions.md. EA path library (C).
// Gives a path data file a free player slot and finds its tables. Returns the file's project number, -1 when there
// is no free slot or the file is not a path file, or -18 while another slot is selected.
int PATH_addmapfile(tUnknownPathHeader* file)
{
    int result = -1;
    int slot = 4;
    int same;
    int project;
    int i;

    if (!D_0044F42C) {
        PATHI_init();
    }
    if (D_0044F430) {
        return -0x12;
    }
    same = 0;
    project = file->project;
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].file == 0) {
            if (slot == 4) {
                slot = i;
            }
        } else if (D_00517610[i].file->project == project) {
            same++;
        }
    }
    if (slot < 4 && file->magic == 0x50464478 && file->version == 4) {
        tUnknownPathPlayer* player;
        tUnknownPathHeader* data;
        char* node;
        short* offsets;

        memset(&D_00517610[slot], 0, sizeof(tUnknownPathPlayer));
        D_00517610[slot].file = file;
        D_00517610[slot].id = (0x10000000 << same) | (0x1000000 << project);
        PATHI_switchvoice(D_00517610[slot].id);
        player = D_0044F420;
        data = player->file;
        offsets = (short*)(data + 1);
        player->nodeOffsets = offsets;
        player->Unknown3C = (char*)(offsets + data->nodes);
        node = (char*)data + offsets[data->nodes - 1] * 4;
        player->Unknown40 = (short*)((int)(node + ((*(unsigned int*)(node + 4) >> 10) & 0x7C) + 0x13) & ~3);
        player->Unknown44 = (char*)(((int)(player->Unknown40 + data->Unknown0F) + 3) & ~3);
        node = (char*)data + player->Unknown40[data->Unknown0F - 1] * 4;
        player->Unknown48 = (int*)(((int)(node + (((*(unsigned short*)(node + 0xE) & 0x3F) << 4) + 0x10)) + 3) & ~3);
        player->Unknown4C = (int*)data + player->Unknown48[data->Unknown10];
        player->Unknown50 = (char*)(player->Unknown4C + data->Unknown0D + 1);
        player->Unknown54 = (char*)((int*)data + player->Unknown4C[data->Unknown0D]);
        for (i = 0; i < 16; i++) {
            player->UnknownDC[i] = 0;
        }
        D_0044F420->Unknown0C = 50;
        D_0044F420->Unknown10 = 10;
        D_0044F420->Unknown14 = 1000;
        D_0044F420->Unknown18 = 1;
        result = project;
    }
    D_0044F430 = 0;
    D_0044F420 = 0;
    return result;
}
#endif
