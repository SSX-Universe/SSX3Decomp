#include "common.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003D25F0", PATH_createstream);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0 : 8;
    unsigned int Unknown1 : 8;
    unsigned int Unknown2 : 16;
} tUnknownPathLevel;

typedef struct {
    char Unknown00[0xC];
    int Unknown0C;
} tUnknownPathChunk;

// A streamed path track. It lives at the start of the memory the caller gives, followed by its chunk records and
// then the stream's own memory.
typedef struct {
    char Unknown00;             // the track number
    char Unknown01;
    char Unknown02;
    char Unknown03;
    char Unknown04;
    char Unknown05[7];
    signed char Unknown0C;
    signed char Unknown0D;
    signed char Unknown0E;
    char Unknown0F[5];
    signed char Unknown14;
    signed char Unknown15;
    signed char Unknown16;
    char Unknown17[5];
    signed char Unknown1C;
    signed char Unknown1D;
    char Unknown1E[2];
    unsigned int Unknown20_0 : 4;
    int Unknown20_4 : 5;        // the channel
    unsigned int Unknown20_9 : 5;
    unsigned int chunks : 5;    // 0x20 bit 14
    unsigned int Unknown20_19 : 13;
    int Unknown24;
    char Unknown28[4];
    short Unknown2C;
    signed char Unknown2E;
    char Unknown2F;
    char Unknown30[4];
    tUnknownPathLevel level[3]; // 0x34
    char Unknown40[0x54 - 0x40];
    int sound;                  // 0x54: the stream
    int Unknown58;
    char path[0x80];            // 0x5C
    char name[0x20];            // 0xDC: the stream's name
    tUnknownPathChunk* chunkList; // 0xFC
    int Unknown100;
    char Unknown104[0xC];
} tUnknownPathTrack; // 0x110

typedef struct {
    char Unknown00[0x2C];
    char Unknown2C;
    char Unknown2D[0x58 - 0x2D];
    tUnknownPathTrack* tracks[24]; // 0x58
} tUnknownPathPlayer;

extern unsigned char D_0044F42C;         // set once the library is initialised
extern char D_0044F42E;
extern int D_0044F430;                   // the selected id
extern tUnknownPathPlayer* D_0044F420;   // the selected player
extern char D_00495B90[];                // the stream name format (a number and a file name)

int PATHI_switchvoice(int id);
int PATHI_switchproject(int index);
int PATH_numtracks(int mask);
void PATHI_servicetask(void);
void PATHI_servicetimer(void);
void func_002AE048(void (*first)(void), void (*second)(void));
int PATHI_createplayer__FPcP11SNDPLAYOPTSiiT0i(char* name, void* opts, int chunks, int maxChunks, char* mem, int size);
int sprintf(char* out, const char* format, ...);

// 87.85%: same behaviour, see docs/problematic_functions.md. EA path library (C).
// Makes a track for the voice named by id (bits 0-23: the track; bits 24-31: the player) that streams the file at
// path. Returns 0, -13 when the track is taken, -18 when the library is not ready, or the stream's error.
int PATH_createstream(int id, char* path, int priority, void* opts, int chunks, int maxChunks, char* mem, int size)
{
    unsigned int track = 0;
    unsigned int player;
    int result;
    int i;
    unsigned char* c = (unsigned char*)mem; // the start of mem, then the walk through the path and the name

    if (!D_0044F42C || D_0044F430 || !PATHI_switchproject(-1)) {
        return -0x12;
    }
    // The lowest set bit of the track mask.
    while (track < 24 && (((int)((long)id >> track) ^ 1) & 1)) {
        track++;
    }
    player = id & 0xFF000000;
    PATHI_switchvoice(id & (int)player);

    result = -0xD;
    if (D_0044F420->tracks[track] == 0) {
        tUnknownPathTrack* self = (tUnknownPathTrack*)mem;
        int ch;
        int used;
        tUnknownPathLevel level;

        memset(self, 0, sizeof(tUnknownPathTrack));
        mem += sizeof(tUnknownPathTrack);
        self->chunkList = (tUnknownPathChunk*)mem;
        mem += chunks * sizeof(tUnknownPathChunk);
        used = mem - (char*)c;
        mem += 0x10 - used % 0x10;
        size -= mem - (char*)c;
        memset(self->chunkList, 0, chunks * sizeof(tUnknownPathChunk));
        for (i = 0; i < chunks; i++) {
            self->chunkList[i].Unknown0C = -1;
        }

        self->Unknown00 = track;
        self->Unknown02 = 0;
        self->Unknown01 = D_0044F420->Unknown2C;
        self->Unknown04 = D_0044F42E;
        self->Unknown24 = (unsigned short)priority;
        level.Unknown0 = -1;
        level.Unknown1 = 0;
        level.Unknown2 = 0xFFFF;
        self->level[0] = level;
        self->level[1] = level;
        self->level[2] = level;
        self->level[0].Unknown0 = 0x7F;
        self->Unknown2E = -1;
        self->Unknown2C = -1;
        self->Unknown100 = 2;
        self->Unknown0E = -1;
        self->Unknown0C = -1;
        self->Unknown0D = -1;
        self->Unknown16 = -1;
        self->Unknown14 = -1;
        self->Unknown15 = -1;
        self->Unknown1C = -1;
        self->Unknown1D = -1;
        self->chunks = (unsigned char)chunks;
        if (priority < 0x32) {
            self->Unknown2F = 1;
        } else {
            self->Unknown20_4 = -1;
        }

        strcpy(self->path, path);
        for (c = (unsigned char*)path + strlen(path); c >= (unsigned char*)path; c--) {
            if (*c == '\\' || *c == '/' || *c == ':') {
                break;
            }
        }
        // The lowest set bit of the player mask.
        i = 0;
        while (i < 4 && ((int)(((long)player >> (i + 28)) & 1)) == 0) {
            i++;
        }
        sprintf(self->name, D_00495B90, i + 1, c + 1);
        // Keep the leading letters and digits; pad with spaces to 11 characters.
        ch = 'a';
        for (c = (unsigned char*)self->name + 1; c < (unsigned char*)self->name + sizeof(self->name); c++) {
            ch = (ch != 0 && *c != 0) ? (*c | 0x20) : 0;
            if ((unsigned int)(ch - 'a') < 26 || (unsigned int)(ch - '0') < 10) {
                continue;
            }
            ch = 0;
            if (c >= (unsigned char*)self->name + 0xC) {
                *c = 0;
                break;
            }
            *c = ' ';
        }

        D_0044F420->tracks[track] = self;
        if (PATH_numtracks(0x0F000000) == 1) {
            func_002AE048(PATHI_servicetask, PATHI_servicetimer);
        }
        self->name[0xB] = 0;
        self->sound = PATHI_createplayer__FPcP11SNDPLAYOPTSiiT0i(self->name, opts, chunks, maxChunks, mem, size);
        if (self->sound < 0) {
            D_0044F420->tracks[track] = 0;
            result = self->sound;
        } else {
            self->Unknown58 = -1;
            result = 0;
        }
    }
    D_0044F430 = 0;
    D_0044F420 = 0;
    return result;
}
#endif
