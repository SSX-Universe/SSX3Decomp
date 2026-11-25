#ifndef WORLD_WORLDCACHE_H
#define WORLD_WORLDCACHE_H

#include "common.h"
#include "world/worldview.h"
#include "world/streamman.h"

// Streams the world's chunks. Only the members used by decompiled code are declared.
class tStreamDataHeader;
class cChunkResolve;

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

// A BSP hull of the world data. Size 0x44; only the chunk count is used so far.
struct tBxBSPHull {
    /* 0x00 */ unsigned short m_uiNumChunk;
    /* 0x02 */ char Unknown02[0x42];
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
    void update();
    void updatePages();
    ~cWorldCache();
    void purge();
    void reset();

    /* 0x000 */ tStreamDataHeader* mp_DataHeader;
    /* 0x004 */ char Unknown004[0xC];
    /* 0x010 */ cWorldView m_WorldView;
    /* 0x300 */ cStreamMan m_StreamMan;
    /* 0x3E0 */ char Unknown3E0[0x8]; // cStreamMan is 0xE0 (16-byte aligned)
    /* 0x3E8 */ cChunkResolve* mp_ChunkResolve;
    /* 0x3EC */ unsigned int m_uiNumHullPage;
};

#endif /* WORLD_WORLDCACHE_H */
