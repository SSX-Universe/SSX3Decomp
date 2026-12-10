#ifndef RENDER_PS2DEFERMANAGER_H
#define RENDER_PS2DEFERMANAGER_H

#pragma interface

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
    /* 0x0C */ unsigned int Unknown0C;      // a DMA chain to call after the entry's textures (0: none)
    /* 0x10 */ unsigned long* Unknown10;    // where that chain's return tag goes
    /* 0x14 */ int Unknown14;               // entries with a non-zero value are never found
    /* 0x18 */ tUnknownDeferEntry* SortNext; // the next entry of the same sorted slot (func_00363490)
    /* 0x1C */ tUnknownDeferEntry* Next;

    tUnknownDeferEntry() {}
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

// A draw state kept for the frame (no source name); size 0x18.
struct tUnknownDeferStateSlot {
    /* 0x00 */ sDrawState State;
    /* 0x14 */ int Unknown14;
};

// One draw state of Unknown674A0's chains (no source name; the same entries as StateSlots): the state and the next one
// in its hash chain.
class cDrawStateList {
public:
    /* 0x00 */ sDrawState mDrawState;
    /* 0x14 */ cDrawStateList* mpNext;
};

// One slot of cPS2DeferManager's draw-layer-sorted list (no source name).
struct tUnknownDeferSortSlot {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ tUnknownDeferEntry* Head;
};

// One cached set of view matrices (no source name; DevvyDont uses the PSP tDeferViewState member names). Size 0x180.
// func_003645B8 matches a set by its last four members.
struct tUnknownDeferViewState {
    /* 0x000 */ t4Matrix World;
    /* 0x040 */ t4Matrix View;
    /* 0x080 */ t4Matrix WorldView;
    /* 0x0C0 */ t4Vector GuardScale;
    /* 0x0D0 */ t4Vector GuardOffset;
    /* 0x0E0 */ t4Matrix ViewProj;
    /* 0x120 */ t4Matrix WorldClip;
    /* 0x160 */ t4Vector ScreenScale;
    /* 0x170 */ t4Vector ScreenOffset;
};

// One scissor of cPS2DeferManager's table (no source name).
struct tUnknownPortRect {
    /* 0x0 */ unsigned short X;
    /* 0x2 */ unsigned short Y;
    /* 0x4 */ unsigned short Width;
    /* 0x6 */ unsigned short Height;
};

class cPS2DeferManager {
public:
    /* 0x00000 */ int mNumSubmitDMA; // the queued packets (July 17 asserts: mNumSubmitDMA < kMaxSubmitDMA, mActivePortIndex >= 0)
    /* 0x00004 */ char Unknown00004[0x7C];
    /* 0x00080 */ tUnknownDeferPacket Packets[0xA28];
    /* 0x51480 */ int Unknown51480; // the previous frame's Unknown57484 (func_00362CC8)
    /* 0x51484 */ tUnknownDeferStateSlot StateSlots[0x400]; // the draw states func_003629B8 sets up
    /* 0x57484 */ int Unknown57484;
    /* 0x57488 */ tUnknownDeferStateSlot* Unknown57488; // the first state func_003629B8 saved
    /* 0x5748C */ tUnknownDeferStateSlot* Unknown5748C; // the second
    /* 0x57490 */ tUnknownDeferStateSlot* Unknown57490; // the third
    /* 0x57494 */ int Unknown57494; // used entries of Unknown57498
    /* 0x57498 */ tUnknownDeferEntry Unknown57498[0x800]; // the hash chain entries (DrawPatches adds them)
    char Unknown67498[0x674A0 - 0x67498];
    /* 0x674A0 */ cDrawStateList* Unknown674A0[256]; // func_00394ED0's hash chains of draw state lists
    /* 0x678A0 */ tUnknownDeferEntry* Buckets[256];
    /* 0x67CA0 */ tUnknownDeferEntry* Unknown67CA0; // the last entry func_00362DE8 added
    /* 0x67CA4 */ int NumSortSlots;                     // used slots of SortSlots, in draw layer order
    /* 0x67CA8 */ tUnknownDeferSortSlot SortSlots[0x400];
    /* 0x69CA8 */ sDrawState Unknown69CA8;              // the draw state the chain was last set to
    /* 0x69CBC */ unsigned int Unknown69CBC; // the address the chain was last set to (func_00363C20)
    /* 0x69CC0 */ int Unknown69CC0; // the current entry of ViewStates (func_003645B8)
    /* 0x69CC4 */ int mActivePortIndex; // the current scissor's index in a table; -1 for none (func_00364B88)
    /* 0x69CC8 */ int Unknown69CC8;     // used entries of ViewStates
    char Unknown69CCC[0x4];
    /* 0x69CD0 */ tUnknownDeferViewState ViewStates[12];
    /* 0x6AED0 */ int Unknown6AED0;
    /* 0x6AED4 */ tUnknownPortRect Unknown6AED4[32]; // the scissor table (func_00364B88's)
    /* 0x6AFD4 */ char Unknown6AFD4[0x12C]; // size 0x6B100 (cPS2GraphicsMan::Init's new)

    cPS2DeferManager(); // _Unknown/func_00394D50
    tUnknownDeferEntry* Find(const cDrawStateList* drawStateList, cTexKey texKey, unsigned char hash,
                             int unknown);
    // Unnamed: finds the scissor in its table or adds it, and makes it current (mActivePortIndex).
    void func_00364B88(const tUnknownScissor& scissor);
    void func_00364C90(const sDrawState& state); // unnamed: sets Unknown69CA8
    // Takes the graphics manager's view matrices (from cPS2GraphicsMan::Unknown5780; it compares 0xE0 bytes in).
    void func_003645B8(const t4Matrix* matrices);
    // Unnamed: builds the frame's DMA chain from the sorted entries, layer by layer (cPS2GraphicsMan::DrawFrame).
    void func_00363490(unsigned long** chain, unsigned int* head, char** upload, char** uploadHead);
    // Unnamed: resets the queue (func_00362CC8), then saves three draw states in StateSlots, each built from the
    // default state with the pixel test, alpha sort, blend and clamp settings of a pass.
    void func_003629B8();
    void func_00362CC8(); // unnamed: clears the packet queue and invalidates the hash tables (start of a frame)
    // Unnamed: goes through the queued packets (copied in through the scratchpad ring) and adds each one to
    // the hash tables and the sorted slots.
    void func_00362DE8();
    void func_00363C20(const cDrawStateList* drawStateList, int unknown, unsigned long** chain); // unnamed
    void func_00364050();                                                          // unnamed
    void func_00364360(unsigned long** chain);                                     // unnamed
    // Unnamed: writes the blend mode's part of the packet (a VU program call) at the chain for a context.
    void func_00364CD0(int type, int mode, unsigned int call, unsigned long** chain); // writes the VU1 program set-up of a draw type
    // Unnamed: finds the draw state list for the state in Unknown674A0[hash], or adds it.
    const cDrawStateList* func_00394ED0(const sDrawState* state, unsigned char hash);
};

// Unnamed (render/bxps2ds): the key an entry is sorted by, from its draw state list's layer and settings.
int func_00364240(const cDrawStateList* drawStateList, cTexKey texKey);

// Find's body (walk the bucket, move the match to the front) is out of line in retail: DrawPatches, RenderModel
// and func_00362DE8 all call it. Its copy sits with the header's inline copies (inline/ps2defermanager_395000),
// so EA likely wrote it inline in this header and GCC chose not to inline it; the body is kept in that unit
// until the final inline pass decides how to write it.

#endif
