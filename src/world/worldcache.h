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

class cWorldCache {
public:
    void update();
    void updatePages();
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
