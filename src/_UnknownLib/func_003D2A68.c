#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2A68", PATH_destroy);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x30];
    unsigned int Id;  // the path id (class and group bits)
    void* Data;       // 0 when the slot is free
    char Unknown38[0x20];
    struct tUnknownPathVoice* Voices[24];
    int UnknownB8; // cleared with the slot
    char UnknownBC[0x928 - 0xBC];
} tUnknownPathPlayer;

struct tUnknownPathVoice {
    char Unknown00[0x54];
    int Sound;
};

extern unsigned char D_0044F42C; // the path system is up
extern int pflock;           // the selected path id
extern tUnknownPathPlayer* pfstate; // the selected path player
extern tUnknownPathPlayer pfstates[];

int PATHI_switchproject(int index);       // selects a player
int PATH_numtracks(unsigned int mask); // counts the voices the mask names
void PATHI_sortprojects(void);           // sorts the players
void pathxSND_destroy(void);           // shuts the path sound system down
void pathxSND_close(int sound);      // closes a voice's sound

static inline int isOff(unsigned int mask, int bit)
{
    return ((mask >> bit) & 1) == 0;
}

// Closes the first path voice a mask names, and shuts the player (and the path system) down when nothing is left
// (PATH_closeVoice in DevvyDont's decomp; name kept func_). Returns the closed voice, 0 when none or the system isn't
// up and idle. Likely a retail bug, kept: when nothing matches, the "player empty" step still runs on the stale
// selection.
struct tUnknownPathVoice* PATH_destroy(unsigned int mask)
{
    struct tUnknownPathVoice* voice = 0;
    int i, j;
    unsigned int id, classBits, groupBits;
    int left;

    if (D_0044F42C == 0) {
        return 0;
    }
    if (pflock != 0) {
        return 0;
    }
    if (PATHI_switchproject(-1) == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Data != 0) {
            id = pfstates[i].Id;
            classBits = id & 0xF0000000;
            if ((classBits & mask) != 0) {
                groupBits = id & 0x0F000000;
                if ((groupBits & mask) != 0 && PATHI_switchproject(i & 0xFF) != 0) {
                    for (j = 0; j < 24; j++) {
                        int sound;
                        voice = pfstate->Voices[j];
                        if (voice == 0 || isOff(mask, j)) {
                            continue;
                        }
                        sound = voice->Sound;
                        pfstate->Voices[j] = 0;
                        pathxSND_close(sound);
                        goto done;
                    }
                }
            }
        }
    }
done:
    if (PATH_numtracks(0x1000000 << i) == 0) {
        pfstate->Data = 0;
        pfstate->UnknownB8 = 0;
        PATHI_sortprojects();
    }
    left = PATH_numtracks(0x0F000000);
    if (D_0044F42C != 0 && left == 0 && voice != 0) {
        pathxSND_destroy();
        D_0044F42C = 0;
    }
    pflock = 0;
    pfstate = 0;
    return voice;
}
#endif
