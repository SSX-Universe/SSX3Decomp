#include "common.h"
#include "libscf.h"

INCLUDE_ASM("_UnknownLib/func_003EF090", func_003EF090);
#ifdef SKIP_ASM
extern int D_004A4A94; // the cached offset, -1 until first asked for

// A BCD byte as a number.
static inline int FromBcd(unsigned char value)
{
    return (value >> 4) * 10 + (value & 0xF);
}

// A date is put in first, so a failed read still has a valid one.
static inline void PresetClock(sceCdCLOCK* clock)
{
    *(long*)clock = 0;
    clock->day = 2;
    clock->month = 1;
    clock->year = 1;
}

// Seconds from the start of the month.
static inline int ClockSeconds(const sceCdCLOCK* clock)
{
    int seconds = FromBcd(clock->day) * 86400;
    seconds += FromBcd(clock->hour) * 3600;
    seconds += FromBcd(clock->minute) * 60;
    seconds += FromBcd(clock->second);
    return seconds;
}

// The console time zone: local time minus GMT in seconds, worked out once (EA DirtySock lobby utilities).
int func_003EF090(void)
{
    if (D_004A4A94 == -1) {
        sceCdCLOCK clock;
        int gmt;

        PresetClock(&clock);
        sceScfGetGMTfromRTC(&clock);
        gmt = ClockSeconds(&clock);
        PresetClock(&clock);
        sceScfGetLocalTimefromRTC(&clock);
        D_004A4A94 = ClockSeconds(&clock) - gmt;
    }
    return D_004A4A94;
}
#endif
