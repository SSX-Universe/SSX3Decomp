// DirtySock's lobbylib object (Burnout 3 PS2 debug symbols: LobbyTime, LobbyZone).
#include "common.h"
#include "libscf.h"

INCLUDE_ASM("dirtysock/lobbylib", LobbyTime);
#ifdef SKIP_ASM
int LobbyTime(void)
{
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbylib", LobbyZone);
#ifdef SKIP_ASM
extern int _Lobby_iZoneOffset; // descriptive name: the cached offset, -1 until first asked for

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
int LobbyZone(void)
{
    if (_Lobby_iZoneOffset == -1) {
        sceCdCLOCK clock;
        int gmt;

        PresetClock(&clock);
        sceScfGetGMTfromRTC(&clock);
        gmt = ClockSeconds(&clock);
        PresetClock(&clock);
        sceScfGetLocalTimefromRTC(&clock);
        _Lobby_iZoneOffset = ClockSeconds(&clock) - gmt;
    }
    return _Lobby_iZoneOffset;
}
#endif
