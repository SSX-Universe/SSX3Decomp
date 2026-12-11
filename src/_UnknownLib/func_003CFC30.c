#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CFC30", PATHI_serviceaction);
#ifdef SKIP_ASM
// One item of a path event (16 bytes).
typedef struct {
    unsigned int Unknown00; // the tracks it applies to
    unsigned int Time;
    unsigned int Flags;     // byte 1: what to do; bits 16-19: what to test; 20-21: block; 22: negate;
                            // 23-25: the comparison; 26: done
    unsigned int data;
} tUnknownPathItem;

typedef struct {
    unsigned int Start;
    unsigned int Unknown04;
    unsigned int Stamp;
    unsigned short Unknown0C;
    unsigned short Unknown0E; // the low 6 bits: the item count
    tUnknownPathItem Items[1];
} tUnknownPathEvent;

typedef struct {
    short Unknown0;
    unsigned short Unknown2;
    unsigned int Unknown4;
    unsigned int Unknown8;
} tUnknownPathNode;

typedef struct {
    char Unknown00;
    unsigned char Unknown01;
    char Unknown02;
    char Unknown03;
    signed char Unknown04;
    char Unknown05[0x2A];
    unsigned char Unknown2F;
    tUnknownPathNode* next;  // 0x30
    signed char Unknown34;
    char Unknown35;
    short node;              // 0x36
    char Unknown38[0x14];
    int Unknown4C;
    char Unknown50[4];
    int sound;               // 0x54
    char Unknown58[0xA8];
    int state;               // 0x100
    char Unknown104[0xC];
} tUnknownPathTrack; // 0x110

typedef struct {
    unsigned int Unknown00[4];
    int Unknown10;
    int Unknown14;
    int Unknown18;
    int Unknown1C;
} tUnknownPathTiming;

typedef struct {
    char Unknown00[8];
    int Unknown08;
    char Unknown0C[8];
    int Unknown14;
    int Unknown18;
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    char Unknown2C[4];
    unsigned int Unknown30;  // the player id
    char* data;              // 0x34
    short* offsets;          // 0x38: of the nodes, in words
    char Unknown3C[4];
    short* eventOffsets;     // 0x40
    char Unknown44[0xBC - 0x44];
    short vars[16];          // 0xBC
    char UnknownDC[0x91C - 0xDC];
    int Unknown91C;
} tUnknownPathPlayer;

extern tUnknownPathPlayer* D_0044F420;
extern unsigned int D_0044F438; // the path tick
extern int D_0044F43C;          // the log flags
extern char D_004959D0[];       // the bad node message

tUnknownPathTrack* PATHI_gettrackptr(int id);
int PATHI_beatinfo(tUnknownPathTrack* track, tUnknownPathTiming* timing);
int PATHI_queuenode(tUnknownPathTrack* track);
int PATHI_enternode(int id, int start, int vel);
int PATHI_trackstatus(tUnknownPathTrack* track);
void PATHI_skiptoendwhile(tUnknownPathItem* first, tUnknownPathItem* last);
void PATHI_conditiondone(tUnknownPathItem* first, int count, tUnknownPathItem* last);
void PATHI_printf(const char* format, ...);
void func_002AEC28(int sound);
void func_002AF838(int sound);
void func_002AF7A0(int sound, int pause);
void func_002AF4E0(int sound, int fx, int level);
void func_002AF580(int sound, int value);
int func_002AF480(int sound);
int func_002AF4B0(int sound);
void PATHI_customvolumefade(tUnknownPathTrack* track, int target, int time);
void PATHI_customsfxfade(tUnknownPathTrack* track, int target, int time);
void PATHI_customdrylevelfade(tUnknownPathTrack* track, int target, int time);
void PATHI_volume(tUnknownPathTrack* track, int level);
void* PATHI_copyevent(void* event);
int PATHI_addevent(unsigned int id, void* event);
void PATHI_clearalleventfilters(void);
void PATHI_seteventfilter(void* event, int on);

// 95.78%: same behaviour, see docs/problematic_functions.md. EA path library (C).
// Runs one item of a path event on each track it names. Returns nonzero once the item is done.
int PATHI_serviceaction(tUnknownPathEvent* event, tUnknownPathItem* item)
{
    unsigned int data = item->data;
    int saved = D_0044F420->Unknown91C;
    int result = 0;
    int i;
    tUnknownPathTrack save;
    tUnknownPathTiming timing;

    for (i = 0; i < 24; i++) {
        tUnknownPathTrack* track;

        if (!(item->Unknown00 & (1 << i))) {
            continue;
        }
        track = PATHI_gettrackptr((item->Unknown00 & 0xFF000000 & D_0044F420->Unknown30) | (1 << i));
        if (!track) {
            continue;
        }
        switch ((unsigned int)((unsigned char*)&item->Flags)[1]) {
        case 2: // wait for a time
            if (D_0044F438 - event->Stamp >= data) {
                item->Flags |= 0x4000000;
            }
            break;
        case 3: { // wait for a point in the track
            unsigned int mode;
            func_002AEC28(track->sound);
            if (PATHI_beatinfo(track, &timing) < 0) {
                break;
            }
            ((unsigned char*)&item->Flags)[1] = 2;
            mode = (item->data >> 4) & 0xF;
            switch (mode) {
            case 0:
                item->data = timing.Unknown10;
                break;
            case 1:
                item->data = timing.Unknown14;
                break;
            case 2:
                item->data = timing.Unknown18;
                break;
            case 3: {
                tUnknownPathNode* node =
                    (tUnknownPathNode*)(D_0044F420->data + D_0044F420->offsets[track->node] * 4);
                if (!(item->data & 0xF)) {
                    item->data = (item->data & 0xFF000FFF) | ((node->Unknown8 >> 20) << 12);
                    item->data = ((int)item->data & ~0xF) | 1;
                }
                if (((item->data >> 12) & 0xFFF) != node->Unknown8 >> 20) {
                    ((unsigned char*)&item->Flags)[1] = 2;
                    item->data = timing.Unknown18;
                    event->Stamp = D_0044F438;
                } else {
                    ((unsigned char*)&item->Flags)[1] = mode;
                }
                break;
            }
            }
            break;
        }
        case 4: { // branch to a node
            int target;
            int part;
            int current;
            save = *track;
            target = (short)data;
            part = (int)(data << 8) >> 24;

            if ((unsigned int)(target + 0x1F) < 0x10) {
                target = D_0044F420->vars[-target & 0xF];
            }
            if (part < -0xF && target >= -0x1F) {
                part = D_0044F420->vars[-part & 0xF];
            }
            if (target < 0 || *(unsigned short*)(D_0044F420->data + 0x12) < target) {
                if (D_0044F43C & 0x20) {
                    PATHI_printf(D_004959D0, target);
                }
                target = -1;
            } else if (target == -0x21) {
                target = track->node;
            } else if (part == -0x20) {
                part = D_0044F420->Unknown08;
            }
            if (part >= 0) {
                unsigned int n;
                for (n = 0; n < *(unsigned short*)(D_0044F420->data + 0x12); n++) {
                    char* node = D_0044F420->data + D_0044F420->offsets[n] * 4;
                    if (((*(unsigned int*)node >> 21) & 0x3F) == part && *(short*)node == 0 && --target == 0) {
                        target = n;
                        break;
                    }
                }
                if (n >= *(unsigned short*)(D_0044F420->data + 0x12)) {
                    target = -1;
                }
            }
            current = track->node;
            if (data & 0x1000000) {
                func_002AF838(track->sound);
            } else if (track->Unknown4C && !track->Unknown2F) {
                PATHI_trackstatus(track);
                if (track->state != 2 && track->state != 5) {
                    result = -9999;
                }
            }
            if (result != -9999) {
                track->node = PATHI_enternode(current, target, track->Unknown01);
                result = PATHI_queuenode(track);
            }
            if (result >= 0) {
                item->Flags |= 0x4000000;
            } else if (result != -9999) {
                D_0044F420->Unknown91C = saved;
                *track = save;
            }
            break;
        }
        case 5:
            func_002AF7A0(track->sound, data & 1);
            track->Unknown03 = data & 1;
            item->Flags |= 0x4000000;
            break;
        case 6:
            D_0044F420->Unknown14 = data >> 16;
            D_0044F420->Unknown18 = (int)(data << 17) >> 25;
            PATHI_customvolumefade(track, (signed char)data, (int)(data << 17) >> 25);
            item->Flags |= 0x4000000;
            break;
        case 11:
            D_0044F420->Unknown1C = data >> 16;
            D_0044F420->Unknown20 = (int)(data << 17) >> 25;
            PATHI_customsfxfade(track, (signed char)data, (int)(data << 17) >> 25);
            item->Flags |= 0x4000000;
            break;
        case 16:
            D_0044F420->Unknown24 = data >> 16;
            D_0044F420->Unknown28 = (int)(data << 17) >> 25;
            PATHI_customdrylevelfade(track, (signed char)data, (int)(data << 17) >> 25);
            item->Flags |= 0x4000000;
            break;
        case 7:
            func_002AF4E0(track->sound, (signed char)data, (signed char)(data >> 8));
            item->Flags |= 0x4000000;
            break;
        case 8:
            func_002AF580(track->sound, (signed char)data);
            item->Flags |= 0x4000000;
            break;
        case 12: {
            void* next = PATHI_copyevent(D_0044F420->data + D_0044F420->eventOffsets[(signed char)data] * 4);
            PATHI_addevent(D_0044F420->Unknown30, next);
            item->Flags |= 0x4000000;
            break;
        }
        case 13:
        case 14:
        case 15:
            if ((signed char)data == -1) {
                PATHI_clearalleventfilters();
            } else {
                PATHI_seteventfilter(D_0044F420->data + D_0044F420->eventOffsets[(signed char)data] * 4,
                              (signed char)(data >> 8));
            }
            item->Flags |= 0x4000000;
            break;
        case 9:
            track->Unknown34 = data;
            PATHI_volume(track, track->Unknown04);
            item->Flags |= 0x4000000;
            break;
        case 10: // set a variable
            if ((data << 8) >> 24 < 0x10) {
                if ((short)data == -0x21) {
                    data &= 0xFFFF0000;
                    data |= (unsigned short)track->node;
                } else if ((short)data == -0x20) {
                    data &= 0xFFFF0000;
                    data |= (unsigned short)D_0044F420->Unknown08;
                }
                D_0044F420->vars[(int)(data << 8) >> 24] = data;
            }
            item->Flags |= 0x4000000;
            break;
        case 1: // test, and skip the block when false
            switch ((item->Flags >> 16) & 0xF) {
            case 0:
                item->Flags |= 0x4000000;
                break;
            case 1: {
                int state = PATHI_trackstatus(track);
                if (data == 5) {
                    if (state == 2) {
                        item->Flags |= 0x4000000;
                    }
                } else if (data == 6) {
                    item->Flags = (item->Flags & 0xFFF0FFFF) | 0x20000 | 0x400000 | 0x4000000;
                    ((unsigned short*)&item->data)[1] = 0;
                    ((unsigned short*)&item->data)[0] = track->node;
                    break;
                }
                if (data == state) {
                    item->Flags |= 0x4000000;
                }
                break;
            }
            case 2: {
                tUnknownPathNode* node =
                    (tUnknownPathNode*)(D_0044F420->data + D_0044F420->offsets[(short)data] * 4);
                switch ((item->Flags >> 23) & 7) {
                case 0:
                    item->Flags |= 0x4000000;
                    break;
                case 1:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->node == (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (node && node->Unknown0 == 0 && track->next &&
                            (node->Unknown8 & 0xFFF00000) == (track->next->Unknown8 & 0xFFF00000)) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->next && ((*(unsigned int*)track->next >> 21) & 0x3F) == (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 2:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->node != (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (track->next && node && node->Unknown0 == 0 &&
                            (node->Unknown8 & 0xFFF00000) != (track->next->Unknown8 & 0xFFF00000)) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->next && ((*(unsigned int*)track->next >> 21) & 0x3F) != (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 3:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->node > (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (track->next && node && node->Unknown0 == 0 &&
                            (node->Unknown8 >> 20) < (track->next->Unknown8 >> 20)) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->next && ((*(unsigned int*)track->next >> 21) & 0x3F) > (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 4:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->node < (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (track->next && node && node->Unknown0 == 0 &&
                            (node->Unknown8 >> 20) > (track->next->Unknown8 >> 20)) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->next && ((*(unsigned int*)track->next >> 21) & 0x3F) < (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 5:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->node >= (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (node && node->Unknown0 == 0 && track->next &&
                            (node->Unknown8 >> 20) <= (track->next->Unknown8 >> 20)) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->next && ((*(unsigned int*)track->next >> 21) & 0x3F) >= (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 6:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->node <= (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (node && node->Unknown0 == 0 && track->next &&
                            (node->Unknown8 >> 20) >= (track->next->Unknown8 >> 20)) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->next && ((*(unsigned int*)track->next >> 21) & 0x3F) <= (short)data) {
                            item->Flags |= 0x4000000;
                        }
                        break;
                    }
                    break;
                }
                break;
            }
            case 3: {
                int x = track->Unknown34;
                switch ((item->Flags >> 23) & 7) {
                case 1:
                    if ((int)data == x) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 2:
                    if ((int)data != x) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 3:
                    if (x > (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 4:
                    if (x < (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 5:
                    if (x >= (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 6:
                    if (x <= (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 0:
                    item->Flags |= 0x4000000;
                    break;
                }
                break;
            }
            case 5: {
                int x = func_002AF480(track->sound);
                switch ((item->Flags >> 23) & 7) {
                case 1:
                    if ((int)data == x) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 2:
                    if ((int)data != x) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 3:
                    if (x > (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 4:
                    if (x < (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 5:
                    if (x >= (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 6:
                    if (x <= (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 0:
                    item->Flags |= 0x4000000;
                    break;
                }
                break;
            }
            case 4: {
                int x = func_002AF4B0(track->sound);
                switch ((item->Flags >> 23) & 7) {
                case 1:
                    if ((int)data == x) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 2:
                    if ((int)data != x) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 3:
                    if (x > (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 4:
                    if (x < (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 5:
                    if (x >= (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 6:
                    if (x <= (int)data) {
                        item->Flags |= 0x4000000;
                    }
                    break;
                case 0:
                    item->Flags |= 0x4000000;
                    break;
                }
                break;
            }
            }
            if (!(item->Flags & 0x4000000)) {
                PATHI_skiptoendwhile(item, (tUnknownPathItem*)((char*)event + (event->Unknown0E & 0x3F) * 0x10));
            }
            if (item->Flags & 0x400000) {
                item->Flags = (item->Flags & ~0x4000000) | (((((int)item->Flags >> 26) ^ 1) & 1) << 26);
            }
            if ((item->Flags & 0x300000) == 0x100000 || (item->Flags & 0x300000) == 0x200000) {
                if (item->Flags & 0x4000000) {
                    PATHI_conditiondone(item, (item->Flags >> 26) & 1,
                                  (tUnknownPathItem*)((char*)event + (event->Unknown0E & 0x3F) * 0x10));
                }
                item->Flags |= 0x4000000;
            }
            break;
        default:
            item->Flags |= 0x4000000;
            break;
        }
    }
    return (item->Flags >> 26) & 1;
}
#endif
