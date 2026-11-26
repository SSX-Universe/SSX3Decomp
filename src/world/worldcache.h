#ifndef WORLD_WORLDCACHE_H
#define WORLD_WORLDCACHE_H

#include "common.h"
#include "world/worldview.h"
#include "world/streamman.h"

// Streams the world's chunks. Only the members used by decompiled code are declared.
class tStreamDataHeader;
class cChunkResolve;

// A block of world memory (PSP layout, bool is 4 bytes on the PS2).
struct tWorldMemBlock {
    /* 0x00 */ char* pBaseMem;
    /* 0x04 */ int iBaseSize;
    /* 0x08 */ int iOffset;
    /* 0x0C */ int iPad;
    /* 0x10 */ bool bActive;
    /* 0x14 */ tWorldMemBlock* pNext;
};

// Owns a pool of world memory blocks. Only what decompiled code uses is declared.
class cWorldBlockAllocator {
public:
    ~cWorldBlockAllocator();
    void releaseBlock(tWorldMemBlock* block);

    /* 0x00 */ unsigned int m_uiBlockSize;
    /* 0x04 */ unsigned int m_uiTotalBlocks;
    /* 0x08 */ unsigned int m_uiNumFreeBlocks;
    /* 0x0C */ tWorldMemBlock* m_pBlockArray;
    /* 0x10 */ tWorldMemBlock* m_pFreeBlocks;
};

// The allocator for one loaded section's memory. Only the members used by decompiled code are declared.
class cSectionBlockAllocator {
public:
    ~cSectionBlockAllocator();
    void releaseBlocks();

    /* 0x00 */ cWorldBlockAllocator* m_pBlockAllocator;
    /* 0x04 */ unsigned int m_uiSectionID;
    /* 0x08 */ unsigned int m_uiNumBlocks;
    /* 0x0C */ tWorldMemBlock* m_pAllocBlocks;
    /* 0x10 */ tWorldMemBlock* m_pMRUBlock;
};

// The world's memory blocks. Only the destructor is needed so far.
class cWorldMemoryMan {
public:
    ~cWorldMemoryMan();
    void deactivateSectionMem(unsigned int section);

    /* 0x00 */ cWorldBlockAllocator m_BlockAllocator[3];
    /* 0x3C */ cSectionBlockAllocator* m_pSectionAllocator[64];
};

// The table of cached world data. Only the members used by decompiled code are declared.
class cWorldCacheTable {
public:
    ~cWorldCacheTable();

    /* 0x00 */ char* m_pCacheTableMem;
    /* 0x04 */ char Unknown04[0xE4];
};

// One page entry: a stream data type and the resource that follows it. Size 4.
struct tPageEntry {
    /* 0x0 */ unsigned char m_uiType;
    /* 0x1 */ unsigned char m_uiSectionID;
    /* 0x2 */ unsigned short m_uiGUID;
};

// A BSP hull of the world data. Size 0x44.
struct tBxBSPHull {
    /* 0x00 */ unsigned short m_uiNumChunk;
    /* 0x02 */ unsigned short m_uiHullIndex;
    /* 0x04 */ char Unknown04[0x40];
};

// The pages of streamed data that one hull needs. Size 0x14 in the PSP build.
class cHullPage {
public:
    cHullPage(const tBxBSPHull* bspHull);

    /* 0x00 */ const tBxBSPHull* m_pBSPHull;
    /* 0x04 */ unsigned int m_uiNumPageEntry;
    /* 0x08 */ unsigned int m_uiCurrentPageEntry;
    /* 0x0C */ tPageEntry* m_pPageEntries;
};

class cWorldCache {
public:
    void activateSectionPatches(unsigned int section);
    void touchPage(unsigned int page, float priority);

    enum eHullPageState {
        kHullPage_Empty = 0,
        kHullPage_Queued = 1,
        kHullPage_Loading = 2,
        kHullPage_Active = 3,
        kHullPage_InActive = 4,
    };

    // A loaded hull page. Size 0x18, same as the PSP build.
    struct tWorldCacheHullPage {
        /* 0x00 */ eHullPageState m_State;
        /* 0x04 */ bool m_bLock;
        /* 0x08 */ cHullPage* mp_Page;
        /* 0x0C */ float m_fPriority;
        /* 0x10 */ int m_iTouchTick;
        /* 0x14 */ int m_iRenderTick;
    };

    void initPageMap();
    bool isPageEmpty(unsigned int page);
    bool isPageLoaded(unsigned int page);
    void resetPageMap();
    void deactivateSectionMem(unsigned int section);
    void purgePage(unsigned int page);
    void flushPage(unsigned int page);
    void signalPageLoadComplete(unsigned int uiPage);
    void setPageLock(unsigned int page, bool lock);
    void update();
    void updatePages();
    cWorldCache();
    ~cWorldCache();
    void purge();
    void reset();

    /* 0x000 */ tStreamDataHeader* mp_DataHeader;
    /* 0x004 */ cWorldCacheTable* m_pSharedCacheTable;
    /* 0x008 */ cWorldCacheTable** m_pSectionCacheTable;
    /* 0x00C */ cWorldMemoryMan* m_pWorldMemMan;
    /* 0x010 */ cWorldView m_WorldView;
    /* 0x300 */ cStreamMan m_StreamMan;
    /* 0x3E0 */ char Unknown3E0[0x8]; // cStreamMan is 0xE0 (16-byte aligned)
    /* 0x3E8 */ cChunkResolve* mp_ChunkResolve;
    /* 0x3EC */ unsigned int m_uiNumHullPage;
    /* 0x3F0 */ tWorldCacheHullPage m_HullPages[256];
    /* 0x1BF0 */ int m_iTouchStaleAge; // in ticks
};

#endif /* WORLD_WORLDCACHE_H */
