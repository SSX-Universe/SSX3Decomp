#ifndef RENDER_BXPS2TEX_H
#define RENDER_BXPS2TEX_H

#include "common.h"

#include "render/graphicsman.h"

// No enumerator names are known on the PS2 (the types are in the mangled names).
enum eGMTexelFormat {};
enum eGMClutFormat {};

// The GS TEX1 register (the SDK's sceGsTex1).
struct tUnknownGsTex1 {
    unsigned long LCM : 1;
    unsigned long Pad0 : 1;
    unsigned long MXL : 3;
    unsigned long MMAG : 1;
    unsigned long MMIN : 3;
    unsigned long MTBA : 1;
    unsigned long Pad1 : 9;
    unsigned long L : 2;
    unsigned long Pad2 : 11;
    unsigned long K : 12;
    unsigned long Pad3 : 20;
};

// The GS TEX0 register (the SDK's sceGsTex0).
struct tUnknownGsTex0 {
    unsigned long TBP0 : 14;
    unsigned long TBW : 6;
    unsigned long PSM : 6;
    unsigned long TW : 4;
    unsigned long TH : 4;
    unsigned long TCC : 1;
    unsigned long TFX : 2;
    unsigned long CBP : 14;
    unsigned long CPSM : 4;
    unsigned long CSM : 1;
    unsigned long CSA : 5;
    unsigned long CLD : 3;
};

// One texture slot, allocated as "BTexInfo" or "NBTexInfo". Size 0x58; only what decompiled code uses is
// declared.
struct tPS2TexInfo {
    /* 0x00 */ int Unknown00; // nonzero when the record owns mData and mClut
    /* 0x04 */ char mName[0x8];
    /* 0x0C */ int Unknown0C; // the texel format; 9 keeps the texture in the second memory manager
    /* 0x10 */ int mDataSize;
    /* 0x14 */ int Unknown14; // the bytes of GS memory all levels take
    /* 0x18 */ int mClutBits; // bits per texel (4 and 8 have a clut of 4 << mClutBits bytes)
    /* 0x1C */ void* mData;
    /* 0x20 */ void* mClut;
    /* 0x24 */ int Unknown24; // the last mip level
    /* 0x28 */ int Unknown28[2]; // -1 while the matching block isn't held
    /* 0x30 */ int mBlock[2];
    /* 0x38 */ tUnknownGsTex0 mTex0;
    /* 0x40 */ tUnknownGsTex1 mTex1;
    /* 0x48 */ unsigned long mMipTbp[2]; // MIPTBP1 and MIPTBP2 with only the TBW fields set
};

// One entry of the texture slot table. A free slot holds the link to the next free one.
union tPS2TexSlot {
    tPS2TexInfo* Info;
    tPS2TexSlot* NextFree;
};

// One block of texture memory (no source name). Size 0x1C.
struct tUnknownTexBlock {
    /* 0x00 */ int mFlags; // bit 0: in use
    /* 0x04 */ int mSize;
    /* 0x08 */ int mId;
    /* 0x0C */ int mPrev; // below 0: a list head, see unlinkBlock
    /* 0x10 */ int mNext;
    /* 0x14 */ int mPrevFree;
    /* 0x18 */ int mNextFree;
};

// Per texture ID: when it was last used and how often (no source name). Size 0x8.
struct tUnknownTexUsage {
    /* 0x0 */ int Frame;
    /* 0x4 */ int Count;
};

// Indexed by texture ID (2000 entries, as cPS2TexMan::TexSlots).
void func_003666F8(); // unnamed (bxps2tex)
extern tUnknownTexUsage gTexUsage[2000];

// A texture memory manager (no source name). Size 0x23F0; only what decompiled code uses is declared. The
// block table is used through mBlocks, which can point at its uncached address.
struct tUnknownTexMemMan {
    tUnknownTexMemMan() { mBlocks = mBlockData; } // inlined in cPS2GraphicsMan::Init's new
    tUnknownTexBlock* GetBlock(int block) { return &mBlocks[block]; }
    void init(int base, int size, tPS2TexSlot* slots); // sets the memory range up
    void copyToScratchpad();                                       // switches to the uncached block table
    void copyFromScratchpad();                                       // switches back
    int newBlock();                                        // takes an unused block record
    void unlinkBlock(int block);                              // moves a block to the unused list
    void func_003660A8(int block);                              // puts a block on its free list
    void splitBlock(int block, int size);                    // takes a free block, splitting off the rest
    int findFree(int size);                                // finds a free block of at least size, or -1
    // Frees the cheapest used block of at least size (not locked, not id or id2), weighing the blocks used since
    // frame; false if there is none.
    bool func_003668F8(int size, int id, int id2, int frame);
    void func_003669F0(int size, int id, int id2, int frame); // frees the cheapest run of neighbouring blocks
    void unlinkFree(int block);                              // takes a block off its free list
    void freeUnlocked(); // descriptive name
    void freeAll(); // descriptive name
    int findLargestFree(); // the largest block that isn't in use, or -1
    void freeBlock(int block); // frees a block
    int func_00366CE0(int size, int id, int unknown1, int unknown2, bool align); // allocates a block
    int findBlock(int id);     // the used block holding id, or -1
    void freeTexture(int id);    // frees a texture's blocks

    /* 0x0000 */ tUnknownTexBlock mBlockData[292];
    /* 0x1FF0 */ tUnknownTexBlock* mBlocks;
    /* 0x1FF4 */ int mSize;
    /* 0x1FF8 */ tUnknownTexBlock mBucketHeads[17];
    /* 0x21D4 */ tUnknownTexBlock mFreeHeads[17];
    /* 0x23B0 */ tUnknownTexBlock mListHead;
    /* 0x23CC */ tUnknownTexBlock mUnusedHead;
    /* 0x23E8 */ tPS2TexSlot* mSlots;
    /* 0x23EC */ char Unknown23EC[0x4];
};

// The uncached address of a range, and its release (defined in their own _Unknown units).
void* loadScratchpad(void* ptr, int size, int mode);
void storeScratchpad(void* ptr, int size, int mode);

// The PS2 texture slot table. The class's real name is unknown (the PSP build keeps the same counts and
// array inside cPSPGraphicsMan). Only the members used by decompiled code are declared.
class cPS2TexMan {
public:
    void func_003673D0(); // unnamed; empty on the PS2 (cPS2GraphicsMan::DrawFrame calls it)
    void NewBindTexID(int id);
    int NewNonBindTexID();
    void DeleteNonBindTexID(int id);
    void DeleteBindTexID(int id);
    void InitTexInfo();
    int AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                   unsigned int lastLevel, eGMTexelFormat texelFormat, eGMClutFormat clutFormat, const char* clut,
                   eGMTexLockType lock, bool copy, int index);
    int AddLockedFrameTexture(int width, int height, eGMTexelFormat texelFormat);
    void SetNewTextureData(int id, const char* data, unsigned int width, unsigned int height, unsigned int depth,
                           eGMTexelFormat texelFormat, eGMClutFormat clutFormat, const char* clut, bool copy);
    void func_00366E90(tPS2TexInfo* info);
    void SetTextureMemType(int value); // descriptive name
    // Texture swizzling for upload, each in its own _Unknown unit (unnamed): whole textures (func_0038FED0 4-bit,
    // func_00390198 8-bit), their tiles (func_0038F9C0, func_0038FC48) and one block (func_0038F820, func_0038F930).
    int func_0038F820(unsigned char* src, unsigned char* dst);
    int func_0038F930(unsigned char* src, unsigned char* dst);
    int func_0038F9C0(int width, int height, unsigned char* src, unsigned char* dst);
    int func_0038FC48(int width, int height, unsigned char* src, unsigned char* dst);
    int func_0038FED0(int width, int height, unsigned char* src, unsigned char* dst);
    int func_00390198(int width, int height, char* buffer, char* data);
    // In its own _Unknown unit: sets two bits (35-36) of a texture's 64-bit register word at Info+0x38.
    void SetTextureFunction(int id, int value); // descriptive name
    // Negative IDs count as valid. The PSP keeps this table in cPSPGraphicsMan, whose IsValidTexture this is;
    // on the PS2 it is inlined into cPS2GraphicsMan::IsValidTexture.
    bool IsValidTexture(int id)
    {
        if (id >= 0) {
            if (id < 2000) {
                return TexSlots[id].Info != 0;
            }
            return false;
        }
        return true;
    }
    void Init(); // descriptive name
    void FlushTextureMemory(); // descriptive name
    void func_00367230();
    void func_00367310();
    void InitTextureMemory(int base, int size); // descriptive name
    void Purge(); // descriptive name
    int AllocFrameBlock(int size); // descriptive name
    void UnlockTexture(int id); // descriptive name
    void RemoveTexture(int id); // frees a texture's slot and memory
    // Adds a DMA packet that makes the texture the render target (FRAME_1, SCISSOR_1, XYOFFSET_1).
    void func_00367DB8(int id, unsigned long*& packet);
    // Adds a DMA packet that fills the texture with colour, leaving a one-pixel border (a sprite, then SCISSOR_1).
    void func_00367F18(int id, const tARGB& colour, unsigned long*& packet);
    void func_00368138(unsigned long*& packet);
    // Adds DMA packets that upload each mip level of the texture, then a call into chain.
    void func_00368170(int id, unsigned long*& chain, unsigned long*& packet);
    // Adds a DMA packet that uploads the texture's clut to its second block, then a call into chain.
    void func_003684F0(int id, unsigned long*& chain, unsigned long*& packet);
    // Adds a DMA packet that binds the texture to context 1 or 2 (TEX0, TEX1 and the MIPTBP registers), unless it
    // is already bound there.
    void func_00368970(int id, int context, unsigned long*& packet);
    // Makes sure the textures of both GS contexts are in GS memory, queueing their uploads in the scratchpad
    // ring, then adds their register settings to the chain (unnamed).
    void func_00368660(int id, int otherId, int level, unsigned long*& chain, char*& upload);
    void ResetActiveTextures(); // unnamed: sets Unknown1F4C and Unknown1F54 to -1
    void EvictTexture(int id); // descriptive name
    void SetTextureFilter(int id, int mmin, int mmag, int l, int k); // sets the texture's TEX1 filtering

    /* 0x0 */ int NumBindTextures;
    /* 0x4 */ int NumNonBindTextures;
    /* 0x0008 */ tPS2TexSlot TexSlots[2000];
    /* 0x1F48 */ tPS2TexSlot* FreeNonBindSlot; // the head of the free list
    /* 0x1F4C */ int Unknown1F4C[2];
    /* 0x1F54 */ int Unknown1F54;
    /* 0x1F58 */ int Unknown1F58;
    /* 0x1F5C */ char Unknown1F5C[0x4];
    /* 0x1F60 */ tUnknownTexMemMan mTexMem;
    /* 0x4350 */ tUnknownTexMemMan mTexMem2; // for textures whose Unknown0C is 9
};

#endif /* RENDER_BXPS2TEX_H */
