#include "common.h"
#include "libscf.h"
#include "main/ssxapp.h"
#include "util/consoleconfig.h"
#include "bx/memman.h"
#include "util/bxustr.h"

INCLUDE_ASM("util/consoleconfig", setTimeString__14cConsoleConfigPUsiiii18eConsoleTimeFormat);
#ifdef SKIP_ASM
void cConsoleConfig::setTimeString(unsigned short* dest, int size, int hour, int minute, int second,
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
    strncpy(dest, buffer, size);
}
#endif

INCLUDE_ASM("util/consoleconfig", setDateString__14cConsoleConfigPUsiiiii);
#ifdef SKIP_ASM
void cConsoleConfig::setDateString(unsigned short* dest, int size, int day, int month, int year,
                                   int format)
{
    unsigned short buffer[32];
    switch (format) {
    case 0:
        sprintf(buffer, "%04d:%02d:%02d", year, month, day);
        break;
    case 1:
        sprintf(buffer, "%02d:%02d:%04d", month, day, year);
        break;
    case 2:
        sprintf(buffer, "%02d:%02d:%04d", day, month, year);
        break;
    }
    strncpy(dest, buffer, size);
}
#endif

INCLUDE_ASM("util/consoleconfig", getTime__14cConsoleConfigRiN21);
#ifdef SKIP_ASM
void cConsoleConfig::getTime(int& hour, int& minute, int& second)
{
    updateDateTime();
    hour = m_iHour;
    minute = m_iMinute;
    second = m_iSecond;
}
#endif

INCLUDE_ASM("util/consoleconfig", getDate__14cConsoleConfigRiN21);
#ifdef SKIP_ASM
void cConsoleConfig::getDate(int& day, int& month, int& year)
{
    updateDateTime();
    day = m_iDay;
    month = m_iMonth;
    year = m_iYear;
}
#endif

INCLUDE_ASM("util/consoleconfig", isLeapYear__14cConsoleConfigi);
#ifdef SKIP_ASM
bool cConsoleConfig::isLeapYear(int year)
{
    bool leap = false;
    if (year % 4 == 0) {
        leap = true;
        if (year % 100 == 0) {
            leap = year % 400 == 0;
        }
    }
    return leap;
}
#endif

INCLUDE_ASM("util/consoleconfig", numberOfDays__14cConsoleConfigii);
#ifdef SKIP_ASM
int cConsoleConfig::numberOfDays(int month, int year)
{
    if (month == 2) {
        if (isLeapYear(year)) {
            return 29;
        }
        return 28;
    }
    if (month >= 8) {
        month++;
    }
    int days = 30;
    if (month & 1) {
        days = 31;
    }
    return days;
}
#endif

INCLUDE_ASM("util/consoleconfig", addDaysToDate__14cConsoleConfigRiN21i);
#ifdef SKIP_ASM
void cConsoleConfig::addDaysToDate(int& day, int& month, int& year, int days)
{
    while (days > 0) {
        int length = numberOfDays(month, year);
        if (length < day + days) {
            days -= length - day + 1;
            day = 1;
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        } else {
            day += days;
            days = 0;
        }
    }
}
#endif

INCLUDE_ASM("util/consoleconfig", addSecondsToTime__14cConsoleConfigRiN21i);
#ifdef SKIP_ASM
int cConsoleConfig::addSecondsToTime(int& second, int& minute, int& hour, int seconds)
{
    int total = hour * 3600 + minute * 60 + second + seconds;
    int days = total / 86400;
    total %= 86400;
    hour = total / 3600 % 24;
    minute = total / 60 % 60;
    second = total % 60;
    return days;
}
#endif

INCLUDE_ASM("util/consoleconfig", updateDateTime__14cConsoleConfig);
#ifdef SKIP_ASM
void cConsoleConfig::updateDateTime()
{
    int elapsed = (SSXApp->TimerTick - m_iStartTick) / SSXApp->TimerHz;
    if (elapsed != 0) {
        m_iStartTick = SSXApp->TimerTick;
        int days = addSecondsToTime(m_iSecond, m_iMinute, m_iHour, elapsed);
        if (days != 0) {
            addDaysToDate(m_iDay, m_iMonth, m_iYear, days);
        }
    }
}
#endif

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
    m_SoundMode = kSndMode_Stereo;
    switch (sceScfGetLanguage()) {
    case 0:
        mLanguage = kCLang_Japanese;
        break;
    case 1:
        mLanguage = kCLang_English;
        break;
    case 2:
        mLanguage = kCLang_French;
        break;
    case 3:
        mLanguage = kCLang_Spanish;
        break;
    case 4:
        mLanguage = kCLang_German;
        break;
    case 5:
        mLanguage = kCLang_Italian;
        break;
    case 6:
        mLanguage = kCLang_Dutch;
        break;
    case 7:
        mLanguage = kCLang_Portuguese;
        break;
    default:
        mLanguage = kCLang_English;
        break;
    }
    int date = sceScfGetDateNotation();
    switch (date) {
    case 0:
        mDateFormat = kCDate_YYYYMMDD;
        break;
    case 1:
        mDateFormat = kCDate_MMDDYYYY;
        break;
    case 2:
        mDateFormat = kCDate_DDMMYYYY;
        break;
    default:
        mDateFormat = kCDate_YYYYMMDD;
        break;
    }
    switch (sceScfGetTimeNotation()) {
    case 0:
        mTimeFormat = kCTime_24HR;
        break;
    case 1:
        mTimeFormat = kCTime_12HR;
        break;
    default:
        mTimeFormat = kCTime_24HR;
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

INCLUDE_RODATA("util/consoleconfig", D_004865A0);

