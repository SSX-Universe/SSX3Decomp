#ifndef WORLD_STREAMMAN_H
#define WORLD_STREAMMAN_H

#include "common.h"

class cWorldCache;

extern "C" {
void STREAM_destroy(int handle);
void STREAM_cancelrequest(int handle, int request);
}

// Streams a world's data file in. Same layout as the PSP build so far. Only the members used by decompiled
// code are declared.
class cStreamMan {
public:
    bool init(const char* fileName, cWorldCache* worldCache);
    void purge();
    void cancelStreamRequest(unsigned int hull);

    /* 0x00 */ cWorldCache* mp_WorldCache;
    /* 0x04 */ char m_filename[128];
    /* 0x84 */ char* m_streamBuffer;
    /* 0x88 */ int m_streamHandle;
    /* 0x8C */ char* m_pDecompressBuffer;
    /* 0x90 */ bool m_bActive;
    /* 0x94 */ int m_ActiveHull;
    /* 0x98 */ unsigned int m_uiNumHullChunk;
    /* 0x9C */ int m_streamRequest;
};

#endif /* WORLD_STREAMMAN_H */
