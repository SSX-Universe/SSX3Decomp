#ifndef RENDER_PS2DEFERMANAGER_H
#define RENDER_PS2DEFERMANAGER_H

#include "render/graphicsman.h"

class cDrawStateList;
struct tUnknownScissor;

class cTexKey {
public:
    /* 0x0 */ unsigned int Value;

    bool operator==(cTexKey other) const { return Value == other.Value; }
};

// No source name; one entry of cPS2DeferManager's hash chains.
struct tUnknownDeferEntry {
    /* 0x00 */ const cDrawStateList* DrawStateList;
    /* 0x04 */ cTexKey TexKey;
    /* 0x08 */ int Unknown08;               // compared with Find's int argument
    char Unknown0C[0x14 - 0x0C];
    /* 0x14 */ int Unknown14;               // entries with a non-zero value are never found
    char Unknown18[0x1C - 0x18];
    /* 0x1C */ tUnknownDeferEntry* Next;

    bool hasKey(const cDrawStateList* drawStateList, cTexKey texKey, int unknown) const
    {
        return TexKey == texKey && Unknown08 == unknown && DrawStateList == drawStateList;
    }
    bool isMatch(const cDrawStateList* drawStateList, cTexKey texKey, int unknown) const
    {
        return Unknown14 == 0 && hasKey(drawStateList, texKey, unknown);
    }
};

// One packet queued for drawing (no source name). Size 0x80; cPS2GraphicsMan::AddDMAToWorld fills it.
struct tUnknownDeferPacket {
    /* 0x00 */ sDrawState DrawState;
    /* 0x14 */ unsigned long* Start;
    /* 0x18 */ unsigned long* End;
    /* 0x1C */ short Unknown1C; // cPS2DeferManager::Unknown69CC0
    /* 0x1E */ short Flag;
    /* 0x20 */ char Unknown20[0x60];
};

class cPS2DeferManager {
public:
    /* 0x00000 */ int NumPackets;
    /* 0x00004 */ char Unknown00004[0x7C];
    /* 0x00080 */ tUnknownDeferPacket Packets[0xA28];
    /* 0x51480 */ char Unknown51480[0x678A0 - 0x51480];
    /* 0x678A0 */ tUnknownDeferEntry* Buckets[256];
    char Unknown67CA0[0x69CC0 - 0x67CA0];
    /* 0x69CC0 */ int Unknown69CC0;
    /* 0x69CC4 */ int Unknown69CC4; // the current scissor's index in a table; -1 for none (func_00364B88)

    tUnknownDeferEntry* Find(const cDrawStateList* drawStateList, cTexKey texKey, unsigned char hash,
                             int unknown);
    // Unnamed: finds the scissor in its table or adds it, and makes it current (Unknown69CC4).
    void func_00364B88(const tUnknownScissor& scissor);
    // Takes the graphics manager's view matrices (from cPS2GraphicsMan::Unknown5780; it compares 0xE0 bytes in).
    void func_003645B8(const t4Matrix* matrices);
};

#endif
