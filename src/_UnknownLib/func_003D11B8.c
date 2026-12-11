#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D11B8", PATH_status);
#ifdef SKIP_ASM
// The status block.
typedef struct {
    int Unknown00;          // the node
    int Unknown04;
    int Unknown08;          // the part
    unsigned int Unknown0C; // the position
    unsigned int Unknown10;
    unsigned int Unknown14;
    unsigned int Unknown18; // the length
    unsigned int Unknown1C;
    unsigned int Unknown20;
    int Unknown24;
    int Unknown28;
} tUnknownPathStatus;

typedef struct {
    int Unknown00; // the node
    int Unknown04;
    int Unknown08; // the part
    int Unknown0C; // the request
} tUnknownPathRequest;

typedef struct {
    int Unknown0;
    unsigned int Unknown4; // bits 20-23: a divisor; bits 24-27: a multiplier
} tUnknownPathNode;

typedef struct {
    char Unknown00[0x20];
    unsigned int Unknown20_0 : 14;
    unsigned int Unknown20_14 : 5; // the number of requests
    unsigned int Unknown20_19 : 13;
    char Unknown24[0x36 - 0x24];
    short Unknown36;               // the node
    char Unknown38[0x54 - 0x38];
    int Unknown54;                 // the sound
    char Unknown58[0xDC - 0x58];
    char UnknownDC[0xFC - 0xDC];   // the name
    tUnknownPathRequest* UnknownFC;
} tUnknownPathVoice;

typedef struct {
    char Unknown00[0x34];
    char* Unknown34;  // the path data
    short* Unknown38; // the node offsets, in words
} tUnknownPathPlayer;

extern unsigned char D_0044F42C;        // the path system is up
extern int D_0044F430;                  // the selected id
extern int D_0044F43C;                  // debug flags
extern tUnknownPathPlayer* D_0044F420;  // the selected slot
extern char D_00495B10[];               // "( %.8s ) PATH_status - currentrequest %d not found"

int PATHI_switchproject(int index);
tUnknownPathVoice* PATHI_gettrackptr(unsigned int id);
int PATHI_switchvoice(unsigned int id);
int func_002AF2F0(int sound, int* offset, int* length, int unknown);
void PATHI_printf(const char* format, ...);

// Fills a status block for the path voice an id names: the node, part and position (PATH_status in the DevvyDont
// decomp; name kept func_). Returns the current request, -8 without a voice or request, a sound error, or -18 when the
// system is not ready.
int PATH_status(unsigned int id, tUnknownPathStatus* info)
{
    int ret;
    tUnknownPathVoice* pathVoice;
    tUnknownPathPlayer* pathPlayer;
    tUnknownPathNode* nodeFormat;
    unsigned int i;
    unsigned int total;
    unsigned int perChannel;
    int off;
    int len;

    ret = -8;
    if (D_0044F42C == 0 || D_0044F430 != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    info->Unknown00 = -1;
    info->Unknown04 = -1;
    info->Unknown08 = -1;
    info->Unknown0C = 0;
    info->Unknown10 = 0;
    info->Unknown14 = 0;
    info->Unknown18 = 0;
    info->Unknown20 = 0;
    info->Unknown1C = 0;
    info->Unknown24 = -1;
    info->Unknown28 = -1;
    pathVoice = PATHI_gettrackptr(id);
    if (pathVoice == 0) {
        goto done;
    }
    if (PATHI_switchvoice(id & 0xFF000000) != 0) {
        ret = func_002AF2F0(pathVoice->Unknown54, &off, &len, 0);
        if (ret >= 0) {
            info->Unknown18 = len;
            info->Unknown0C = off + len;
            info->Unknown24 = pathVoice->Unknown36;
            for (i = 0; i < pathVoice->Unknown20_14; i++) {
                if (pathVoice->UnknownFC[i].Unknown0C == ret) {
                    pathPlayer = D_0044F420;
                    info->Unknown00 = pathVoice->UnknownFC[i].Unknown00;
                    total = info->Unknown0C;
                    info->Unknown08 = pathVoice->UnknownFC[i].Unknown08;
                    nodeFormat = (tUnknownPathNode*)(pathPlayer->Unknown34 + pathPlayer->Unknown38[info->Unknown00] * 4);
                    perChannel = total;
                    if (nodeFormat->Unknown4 & 0xF00000) {
                        info->Unknown10 = total / ((nodeFormat->Unknown4 >> 20) & 0xF);
                        perChannel = total / ((nodeFormat->Unknown4 >> 20) & 0xF);
                        if (nodeFormat->Unknown4 & 0xF000000) {
                            info->Unknown14 = total / (((nodeFormat->Unknown4 >> 24) & 0xF) * ((nodeFormat->Unknown4 >> 20) & 0xF));
                            total = total / (((nodeFormat->Unknown4 >> 24) & 0xF) * ((nodeFormat->Unknown4 >> 20) & 0xF));
                        }
                    }
                    if (perChannel != 0) {
                        info->Unknown1C = info->Unknown18 % perChannel;
                    } else {
                        info->Unknown1C = 0;
                    }
                    if (total != 0) {
                        info->Unknown20 = info->Unknown18 % total;
                    } else {
                        info->Unknown20 = 0;
                    }
                    goto done;
                }
            }
            if (D_0044F43C & 0x100) {
                PATHI_printf(D_00495B10, pathVoice->UnknownDC, ret);
            }
        }
    }
done:
    D_0044F430 = 0;
    D_0044F420 = 0;
    return ret;
}
#endif
