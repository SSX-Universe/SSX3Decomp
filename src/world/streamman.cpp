#include "common.h"
#include "refpack.h"
#include "bx/appman.h"
#include "world/streamman.h"
#include "world/worldcache.h"
#include "bx/memman.h"
#include <stdio.h>

INCLUDE_ASM("world/streamman", __10cStreamMan);
#ifdef SKIP_ASM
cStreamMan::cStreamMan()
{
    m_BxChunkResourceID.m_ID = 0xFFFFFFFF;
    int needed = STREAM_overhead(2, 1, 1) + 0x18000;
    needed += 0x50000;
    int size = needed <? 0x80000;
    m_streamBuffer = new ("cStreamMan CDBUFFER", 0, 0) char[size];
    m_streamHandle = STREAM_create(2, 1, 1, m_streamBuffer, size);
    m_streamRequest = 0;
    m_pDecompressBuffer = new ("cStreamMan DECOMPRESS", 0, 0) char[0x14000];
    reset();
}
#endif

INCLUDE_ASM("world/streamman", _$_10cStreamMan);
#ifdef SKIP_ASM
cStreamMan::~cStreamMan()
{
    // A half-read chunk of the shared section (0xFF) is freed here.
    if (m_pBxChunkMemHandle && m_uiBxChunkSizeLeft && m_BxChunkResourceID.m_Section == 0xFF) {
        delete[] m_pBxChunkMemHandle;
    }
    reset();
    purge();
}
#endif

INCLUDE_ASM("world/streamman", init__10cStreamManPCcP11cWorldCache);
#ifdef SKIP_ASM
bool cStreamMan::init(const char* fileName, cWorldCache* worldCache)
{
    mp_WorldCache = worldCache;
    sprintf(m_filename, "|%s%s", fileName, ".ssb");
    return true;
}
#endif

INCLUDE_ASM("world/streamman", reset__10cStreamMan);
#ifdef SKIP_ASM
void cStreamMan::reset()
{
    m_ActiveHull = -1;
    m_uiNumHullChunk = 0;
    m_filename[0] = 0;
    m_bActive = false;
    m_uiBxChunkSizeLeft = 0;
    m_pBxChunkMemHandle = 0;
    m_pBxChunkMemPtr = 0;
    m_bBxChunkWriteEnable = false;
    m_bBxNullChunk = false;
    m_bAllocFailed = false;
    m_iDecompressSizeLeft = 0;
    m_pDecompressDataLeft = 0;
    limitBandWidth(true);
    setBandWidthLimit(0x19000);
}
#endif

INCLUDE_ASM("world/streamman", purge__10cStreamMan);
#ifdef SKIP_ASM
void cStreamMan::purge()
{
    STREAM_destroy(m_streamHandle);
    if (m_streamBuffer)
    {
        delete[] m_streamBuffer;
    }
    if (m_pDecompressBuffer)
    {
        delete[] m_pDecompressBuffer;
    }
}
#endif

INCLUDE_ASM("world/streamman", addStreamRequest__10cStreamManUiUiUi);
#ifdef SKIP_ASM
// Queues a hull's chunks to be streamed in, unless a request is already running.
bool cStreamMan::addStreamRequest(unsigned int hull, unsigned int numHullChunk, unsigned int offset)
{
    if (m_bActive) {
        return false;
    }
    m_streamRequest = STREAM_queuefile(m_streamHandle, m_filename, offset, 'DNEC');
    if (m_streamRequest == 0) {
        return false;
    }
    m_bActive = true;
    m_ActiveHull = hull;
    m_uiNumHullChunk = numHullChunk;
    m_iCarrySize = 0;
    m_bBxNullChunk = false;
    m_iLastTimerTick = 0;
    m_fTicksLeft = 0.0f;
    return true;
}
#endif

INCLUDE_ASM("world/streamman", cancelStreamRequest__10cStreamManUi);
#ifdef SKIP_ASM
void cStreamMan::cancelStreamRequest(unsigned int hull)
{
    if (m_bActive)
    {
        STREAM_cancelrequest(m_streamHandle, m_streamRequest);
        m_bActive = false;
        m_ActiveHull = -1;
    }
}
#endif

INCLUDE_ASM("world/streamman", setBandWidthLimit__10cStreamMani);
#ifdef SKIP_ASM
void cStreamMan::setBandWidthLimit(int bytesPerSecond)
{
    // At least 0x8000 bytes per second.
    int rate = bytesPerSecond < 0x8000 ? 0x8000 : bytesPerSecond;
    m_iDataRatePerSecond = rate;
    // Timer ticks to spend on each 32 KB chunk.
    m_fTicksPerChunk = (float)TheAppMan->TimerHz / ((float)rate * (1.0f / 32768.0f));
}
#endif

INCLUDE_ASM("world/streamman", update__10cStreamMan);
#ifdef SKIP_ASM
// Unpacks and processes the chunks that have arrived: one per time slice while the bandwidth is limited.
void cStreamMan::update()
{
    if (!m_bActive) {
        return;
    }
    if (m_bAllocFailed) {
        if (!processChunk(m_iDecompressSizeLeft, m_pDecompressDataLeft)) {
            return;
        }
    }
    if (m_bLimitBandWidth) {
        int tick = TheAppMan->TimerTick;
        if (m_iLastTimerTick != tick) {
            m_fTicksLeft -= tick - m_iLastTimerTick;
            m_iLastTimerTick = tick;
        }
        if (m_fTicksLeft > 0.0f) {
            return;
        }
    }
    unsigned char* chunk = STREAM_get(m_streamHandle);
    while (chunk) {
        m_fTicksLeft = m_fTicksPerChunk;
        // The little-endian size after the chunk's tag counts the 8-byte header.
        int size = (chunk[7] << 24) | (chunk[6] << 16) | (chunk[5] << 8) | chunk[4];
        m_iDecompressSizeLeft =
            decompressChunk(m_pDecompressBuffer, size - 8, reinterpret_cast<const char*>(chunk + 8));
        STREAM_release(m_streamHandle, chunk);
        m_pDecompressDataLeft = m_pDecompressBuffer;
        if (!processChunk(m_iDecompressSizeLeft, m_pDecompressDataLeft)) {
            m_bAllocFailed = true;
            return;
        }
        if (m_bLimitBandWidth) {
            break;
        }
        chunk = STREAM_get(m_streamHandle);
    }
    if (STREAM_isendofstream(m_streamHandle)) {
        mp_WorldCache->signalPageLoadComplete(m_ActiveHull);
        m_bActive = false;
        m_ActiveHull = -1;
    }
}
#endif

INCLUDE_ASM("world/streamman", decompressChunk__10cStreamManPciPCc);
#ifdef SKIP_ASM
// Unpacks a compressed chunk and returns its unpacked size.
int cStreamMan::decompressChunk(char* dst, int dstSize, const char* src)
{
    return unpack(src, dst);
}
#endif

INCLUDE_ASM("world/streamman", processChunk__10cStreamManRiRPc);

INCLUDE_RODATA("world/streamman", D_00494D90);

INCLUDE_RODATA("world/streamman", D_00494DA8);

