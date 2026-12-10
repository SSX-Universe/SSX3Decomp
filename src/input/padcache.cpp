#include "common.h"
#include "input/padcache.h"
#include "input/ps2pad.h"
#include "bx/memman.h"
#include "libpad.h"
#include "string.h"

INCLUDE_ASM("input/padcache", init__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::init()
{
    NumPadDevices = cPadDevice::construct(PadDevices, 4);
    CacheReadPos = 29;
    CacheWritePos = 0;
}
#endif

INCLUDE_ASM("input/padcache", purge__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::purge()
{
    for (int i = 0; i < NumPadDevices; i++) {
        delete PadDevices[i];
    }
}
#endif

INCLUDE_ASM("input/padcache", clearAllVibrations__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::clearAllVibrations()
{
    for (int i = 0; i < numPads(); i++) {
        PadDevices[i]->clearAllVibrations();
    }
}
#endif

INCLUDE_ASM("input/padcache", nextInput__9cPadCache);
#ifdef SKIP_ASM
// Moves on to the next cached input, if there is one.
bool cPadCache::nextInput()
{
    unsigned int next = (CacheReadPos + 1) % 30u;
    if (next == CacheWritePos) {
        return false;
    }
    CacheReadPos = next;
    return true;
}
#endif

INCLUDE_ASM("input/padcache", cacheInput__9cPadCache);
#ifdef SKIP_ASM
// Samples every pad into the next frame of the ring.
void cPadCache::cacheInput()
{
    for (int i = 0; i < numPads(); i++) {
        InputCache[CacheWritePos][i].NumButtons =
            PadDevices[i]->sampleButtons(InputCache[CacheWritePos][i].Buttons, 24);
    }
    CacheWritePos = (CacheWritePos + 1) % 30u;
}
#endif

INCLUDE_ASM("input/padcache", flush__C9cPadCache);
#ifdef SKIP_ASM
// Drops everything cached but the newest input; returns how many entries were dropped.
int cPadCache::flush() const
{
    int writePos = CacheWritePos;
    int readPos = CacheReadPos;
    CacheReadPos = (writePos + 29) % 30;
    return (writePos - readPos + 30) % 30;
}
#endif

INCLUDE_ASM("input/padcache", numButtons__C9cPadCachei);
#ifdef SKIP_ASM
int cPadCache::numButtons(int pad) const
{
    return InputCache[CacheReadPos][pad].NumButtons;
}
#endif

INCLUDE_ASM("input/padcache", buttonValues__C9cPadCachei);
#ifdef SKIP_ASM
const float* cPadCache::buttonValues(int pad) const
{
    return InputCache[CacheReadPos][pad].Buttons;
}
#endif

INCLUDE_ASM("input/padcache", clearAllVibrations__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::clearAllVibrations()
{
    for (int i = 0; i < numActuators(); i++) {
        setActuator(i, 0.0f);
    }
}
#endif

INCLUDE_ASM("input/padcache", construct__10cPadDevicePP10cPadDevicei);
#ifdef SKIP_ASM
int cPadDevice::construct(cPadDevice** devices, int maxDevices)
{
    const int numDevices = maxDevices < 3 ? maxDevices : 2;

    for (int i = 0; i < numDevices; i++) {
        devices[i] = new ("PS2Pad", 0x4000000, 0) cPS2PadDevice(i, 0);
    }
    return numDevices;
}
#endif
