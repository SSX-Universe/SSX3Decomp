#include "common.h"
#include "libscf.h"
#include "main/ssxapp.h"
#include "util/consoleconfig.h"
#include "bx/memman.h"
#include "util/bxustr.h"

INCLUDE_ASM("util/consoleconfig", func_002C6F78__14cConsoleConfigPUsiiii18eConsoleTimeFormat);
#ifdef SKIP_ASM
void cConsoleConfig::func_002C6F78(unsigned short* dest, int size, int hour, int minute, int second,
                                   eConsoleTimeFormat format)
{
    unsigned short buffer[32];
    switch (format) {
    case kCTime_24HR:
        sprintf(buffer, "%02d:%02d:%02d", hour, minute, second);
        break;
    case kCTime_12HR:
        if (hour < 12) {
            sprintf(buffer, "%02d:%02d:%02d AM", hour, minute, second);
        } else {
            // Retail bug: 12 prints as 0 and later hours print as negative numbers.
            sprintf(buffer, "%02d:%02d:%02d PM", hour % 13 - 12, minute, second);
        }
        break;
    }
    func_002C25B8(dest, buffer, size);
}
#endif

INCLUDE_ASM("util/consoleconfig", func_002C7038);

INCLUDE_ASM("util/consoleconfig", func_002C7100);

INCLUDE_ASM("util/consoleconfig", func_002C7160);

INCLUDE_ASM("util/consoleconfig", func_002C71C0);

INCLUDE_ASM("util/consoleconfig", func_002C7208);

INCLUDE_ASM("util/consoleconfig", func_002C7260);

INCLUDE_ASM("util/consoleconfig", func_002C7328);

INCLUDE_ASM("util/consoleconfig", func_002C73C0);

INCLUDE_ASM("util/consoleconfig", construct__14cConsoleConfig);
#ifdef SKIP_ASM
cConsoleConfig* cConsoleConfig::construct()
{
    return new ("cPS2ConsoleConfig", 0, 0) cPS2ConsoleConfig;
}
#endif

INCLUDE_RODATA("util/consoleconfig", D_00486500);

INCLUDE_RODATA("util/consoleconfig", D_00486510);

INCLUDE_RODATA("util/consoleconfig", D_00486528);

INCLUDE_RODATA("util/consoleconfig", D_00486540);

INCLUDE_RODATA("util/consoleconfig", D_00486550);

INCLUDE_RODATA("util/consoleconfig", D_00486560);

INCLUDE_ASM("util/consoleconfig", __17cPS2ConsoleConfig);
#ifdef SKIP_ASM
// A packed decimal byte as a number.
inline int bcdToInt(unsigned char value) { return (value & 0xF) + (value >> 4) * 10; }

// Reads the console's system settings and the clock; a failed clock read gives 14 October 2003.
cPS2ConsoleConfig::cPS2ConsoleConfig()
{
    switch (sceScfGetSpdif()) {
    case 1:
        m_bDigitalOut = false;
        break;
    case 0:
        m_bDigitalOut = true;
        break;
    default:
        m_bDigitalOut = false;
        break;
    }
    m_SoundMode = 1;
    switch (sceScfGetLanguage()) {
    case 0:
        mLanguage = 0;
        break;
    case 1:
        mLanguage = 1;
        break;
    case 2:
        mLanguage = 2;
        break;
    case 3:
        mLanguage = 3;
        break;
    case 4:
        mLanguage = 4;
        break;
    case 5:
        mLanguage = 5;
        break;
    case 6:
        mLanguage = 6;
        break;
    case 7:
        mLanguage = 7;
        break;
    default:
        mLanguage = 1;
        break;
    }
    int date = sceScfGetDateNotation();
    switch (date) {
    case 0:
        mDateFormat = 0;
        break;
    case 1:
        mDateFormat = 1;
        break;
    case 2:
        mDateFormat = 2;
        break;
    default:
        mDateFormat = 0;
        break;
    }
    switch (sceScfGetTimeNotation()) {
    case 0:
        mTimeFormat = 0;
        break;
    case 1:
        mTimeFormat = 1;
        break;
    default:
        mTimeFormat = 0;
        break;
    }
    sceCdCLOCK clock;
    if (sceCdReadClock(&clock)) {
        sceScfGetLocalTimefromRTC(&clock);
        m_iHour = bcdToInt(clock.hour);
        m_iMinute = bcdToInt(clock.minute);
        m_iSecond = bcdToInt(clock.second);
        m_iYear = bcdToInt(clock.year) + 2000;
        m_iMonth = bcdToInt(clock.month);
        m_iDay = bcdToInt(clock.day);
    } else {
        m_iYear = 2003;
        m_iMonth = 10;
        m_iDay = 14;
        m_iHour = 0;
        m_iMinute = 0;
        m_iSecond = 0;
    }
    m_iStartTick = SSXApp->TimerTick;
}
#endif

