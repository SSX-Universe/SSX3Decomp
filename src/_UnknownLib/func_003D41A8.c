#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D41A8", PATHI_queuenode);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;          // the offset
    unsigned int Unknown4; // the length
} tUnknownPathLength;

typedef struct {
    short Unknown0;        // the length entry, from 1
    unsigned short Unknown2;
    unsigned int Unknown4; // bits 20-23: channels; bits 24-27: a multiplier
    unsigned int Unknown8; // bits 8-9: how to choose; bits 20-31: the next node
    unsigned int UnknownC; // flags
} tUnknownPathNode;

typedef struct {
    int Unknown00;         // the node
    unsigned int Unknown04; // its length
    int Unknown08;         // the part
    int Unknown0C;         // the stream request
} tUnknownPathChunk;

typedef struct {
    char Unknown00[4];
    signed char Unknown04;
    char Unknown05[0x1B];
    unsigned int Unknown20_0 : 4;
    int part : 5;              // 0x20 bit 4
    unsigned int Unknown20_9 : 5;
    unsigned int chunks : 5;   // bit 14
    unsigned int chunk : 5;    // bit 19: the next chunk record
    unsigned int Unknown20_24 : 8;
    char Unknown24[0xB];
    unsigned char Unknown2F;   // set when the track follows another
    tUnknownPathNode* next;    // 0x30
    signed char Unknown34;
    char Unknown35;
    short node;                // 0x36
    char Unknown38[8];
    unsigned int length;       // 0x40
    unsigned int Unknown44;
    int Unknown48;             // when to start
    int Unknown4C;
    char Unknown50[4];
    int sound;                 // 0x54
    int request;               // 0x58
    char path[0x80];           // 0x5C
    char Unknown0DC[0x20];
    tUnknownPathChunk* chunkList; // 0xFC
    char Unknown100[0xC];
    unsigned int Unknown10C;   // when to look again
} tUnknownPathTrack;

typedef struct {
    unsigned int Unknown0_0 : 4;
    unsigned int Unknown0_4 : 28;
    int Unknown04; // the segment length
    int Unknown08;
    int Unknown0C;
    unsigned int Unknown10; // up to the next boundary
    int Unknown14;
    int Unknown18;
} tUnknownPathTiming;

typedef struct {
    int Unknown00;             // the leading track
    char Unknown04[0x30];
    char* data;                // 0x34
    short* offsets;            // 0x38: of the nodes, in words
    char Unknown3C[0x50 - 0x3C];
    tUnknownPathLength* lengths; // 0x50
    char Unknown54[4];
    tUnknownPathTrack* tracks[24]; // 0x58
} tUnknownPathPlayer;

extern tUnknownPathPlayer* D_0044F420;
extern unsigned int D_0044F438; // the time now
extern unsigned int D_0044F79C; // when the last follow-on was queued

int func_002AEAA8(int sound, int index);
int PATHI_getplayervolume__Fi(int sound);
int func_002AE7A8(int sound, int hold, char* path, int offset, int length, int volume, int part, int flags);
int PATHI_calcwaitbeat(tUnknownPathNode* node, tUnknownPathTrack* track, tUnknownPathTiming* timing);
int PATHI_beatinfo(tUnknownPathTrack* track, tUnknownPathTiming* timing);

static inline tUnknownPathNode* PathNode(int index)
{
    return (tUnknownPathNode*)(D_0044F420->data + D_0044F420->offsets[index] * 4);
}

static inline void LeadTiming(tUnknownPathTrack* track, tUnknownPathTiming* timing)
{
    if (PATHI_beatinfo(track, timing) < 0) {
        timing->Unknown04 = 0;
        timing->Unknown10 = 0xFFFFFFFF;
    }
}

static inline int PathOffset(int index)
{
    int offset = 0;
    tUnknownPathNode* node;
    if (index < 0 || index >= *(unsigned short*)(D_0044F420->data + 0x12)) {
        return 0;
    }
    node = PathNode(index);
    if (node->Unknown0 > 0) {
        offset = D_0044F420->lengths[node->Unknown0 - 1].Unknown0;
    }
    return offset;
}

// 92.86%: same behaviour, see docs/problematic_functions.md. EA path library (C).
// Queues the next piece of a track's current node on its stream, timed against the leading track when it follows
// one. Returns the stream request, 0 when there is no node, or -9999 when it is too early.
int PATHI_queuenode(tUnknownPathTrack* self)
{
    tUnknownPathTrack* lead = 0;
    int offset;
    int how = 0;
    int hold = 0;
    int picked = 0;
    int queued = 0;
    tUnknownPathTiming timing;
    tUnknownPathTiming other;
    tUnknownPathNode* node;
    unsigned int i;

    int part;
    int total;

    if (D_0044F420->Unknown00 >= 0) {
        lead = D_0044F420->tracks[D_0044F420->Unknown00];
    }

    if (self->node >= 0) {
        total = 0;
        for (i = 0; i < self->chunks; i++) {
            int size = func_002AEAA8(self->sound, i);
            if (size >= 0) {
                total += size;
            }
        }

        node = PathNode(self->node);
        if (!self->Unknown2F) {
            if (total <= 0) {
                hold = -1;
                if (self->Unknown4C == 0) {
                    self->Unknown4C = D_0044F438;
                }
            }
            self->part = -1;
        } else if (self->part <= 0) {
            int value;
            picked = 1;
            value = PATHI_calcwaitbeat(node, lead, &timing);
            self->part = value;
            how = value << 27 >> 27;
            if (self->part <= 0) {
                self->part = 1;
            }
        }
        part = self->part;

        total = (int)(self->Unknown04 * 0.01 * self->Unknown34);
        if (total < 0) {
            total = PATHI_getplayervolume__Fi(self->sound);
        }
        self->next = PathNode(node->Unknown8 >> 20);
        self->length = self->Unknown44 = D_0044F420->lengths[node->Unknown0 - 1].Unknown4;
        offset = PathOffset(self->node);

        if (self->Unknown2F) {
            if (lead != 0 && lead != self &&
                ((self->next->Unknown8 & 0x300) == 0x100 || (self->next->Unknown8 & 0x300) == 0x200 ||
                 (self->next->Unknown8 & 0x300) == 0x300)) {
                int wait;
                if (node->Unknown4 & 0xF00000) {
                    self->Unknown44 /= (node->Unknown4 >> 20) & 0xF;
                }
                if (node->Unknown4 & 0x0F000000) {
                    self->length /= ((node->Unknown4 >> 24) & 0xF) * ((node->Unknown4 >> 20) & 0xF);
                }

                if (!picked) {
                    if (self->Unknown10C != 0) {
                        if (self->Unknown10C >= D_0044F438 + 5) {
                            return -9999;
                        }
                        self->Unknown10C = 0;
                        LeadTiming(lead, &other);
                        wait = other.Unknown10;
                        if (other.Unknown04 / 2 >= wait) {
                            wait += other.Unknown04;
                        }
                    } else {
                        LeadTiming(lead, &other);
                        wait = other.Unknown10;
                        if ((int)self->length / 2 >= (int)wait) {
                            wait += other.Unknown04;
                        }
                    }
                    self->Unknown48 = D_0044F438 + wait;
                } else {
                    unsigned int mode = self->next->Unknown8 & 0x300;
                    if (mode == 0x100 || mode == 0x300) {
                        self->Unknown48 = 0;
                        self->Unknown10C = timing.Unknown10 + D_0044F438;
                        self->Unknown10C -= self->Unknown10C % 10;
                        return -9999;
                    }
                    if (mode == 0x200) {
                        wait = timing.Unknown10;
                        if (how < 0) {
                            how = -how;
                            wait = timing.Unknown10 + timing.Unknown04 * how;
                        }
                        self->Unknown48 = D_0044F438 + wait;
                    }
                }

                if (D_0044F438 - D_0044F79C >= self->length >> 1) {
                    queued = 1;
                    self->request = func_002AE7A8(self->sound, hold, self->path, offset, self->length,
                                                  (signed char)total, self->part, 0);
                    D_0044F79C = D_0044F438;
                }
            } else {
                self->Unknown48 = 0;
                self->request = func_002AE7A8(self->sound, hold, self->path, offset, self->length,
                                              (signed char)total, self->part, 0);
            }
            self->Unknown4C = 0;
            if (queued) {
                int old = self->part;
                self->part = old + 1;
                if (old >= (int)(((node->Unknown4 >> 24) & 0xF) * ((node->Unknown4 >> 20) & 0xF)) ||
                    !(node->UnknownC & 2)) {
                    self->part = 0;
                }
            }
        } else {
            self->request = func_002AE7A8(self->sound, hold, self->path, offset, self->length,
                                          (signed char)total, self->part, 0);
        }

        if (self->request >= 0) {
            tUnknownPathChunk* record = &self->chunkList[self->chunk];
            record->Unknown0C = self->request;
            node = PathNode(self->node);
            record->Unknown00 = self->node;
            record->Unknown04 = D_0044F420->lengths[node->Unknown0 - 1].Unknown4;
            record->Unknown08 = part;
            self->chunk++;
            if (self->chunk >= self->chunks) {
                self->chunk = 0;
            }
        }
    } else {
        self->next = 0;
        self->part = 0;
        self->node = -1;
        self->request = -1;
        return 0;
    }
    return self->request;
}
#endif
