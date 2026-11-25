#ifndef WORLD_WORLDCACHE_H
#define WORLD_WORLDCACHE_H

#include "common.h"

// Streams the world's chunks. Only the members used by decompiled code are declared.
class tStreamDataHeader;
class cChunkResolve;

class cWorldCache {
public:
    void update();
    void purge();
    void reset();

    /* 0x000 */ tStreamDataHeader* mp_DataHeader;
    /* 0x004 */ char Unknown004[0x3E4];
    /* 0x3E8 */ cChunkResolve* mp_ChunkResolve;
    /* 0x3EC */ unsigned int m_uiNumHullPage;
};

#endif /* WORLD_WORLDCACHE_H */
