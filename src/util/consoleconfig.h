#ifndef UTIL_CONSOLECONFIG_H
#define UTIL_CONSOLECONFIG_H

#include "common.h"

// How a time of day is printed (PSP enum name; the value names are descriptive).
enum eConsoleTimeFormat {
    kCTime_24HR = 0,
    kCTime_12HR = 1,
};

// Console settings (language, time format...). Only what decompiled code uses is declared.
class cConsoleConfig {
public:
    cConsoleConfig() : mTVAspect(0) {}
    static cConsoleConfig* construct();
    // Prints a time of day into dest, at most size characters.
    void func_002C6F78(unsigned short* dest, int size, int hour, int minute, int second,
                       eConsoleTimeFormat format);
    void setDateString(unsigned short* dest, int size, int day, int month, int year, int format);
    void getTime(int& hour, int& minute, int& second);
    void getDate(int& day, int& month, int& year);
    bool isLeapYear(int year);
    int numberOfDays(int month, int year);
    void addDaysToDate(int& day, int& month, int& year, int days);
    int addSecondsToTime(int& second, int& minute, int& hour, int seconds);
    void updateDateTime();

    // PSP names; the PS2 bool is 4 bytes.
    /* 0x00 */ int mDateFormat; // eConsoleDateFormat
    /* 0x04 */ int mTimeFormat; // eConsoleTimeFormat
    /* 0x08 */ int m_iHour;
    /* 0x0C */ int m_iMinute;
    /* 0x10 */ int m_iSecond;
    /* 0x14 */ int m_iYear;
    /* 0x18 */ int m_iMonth;
    /* 0x1C */ int m_iDay;
    /* 0x20 */ int m_iStartTick;
    /* 0x24 */ int mTVAspect; // eConsoleTVAspect
    /* 0x28 */ bool m_bDigitalOut;
    /* 0x2C */ int m_SoundMode; // eConsoleSoundMode
    /* 0x30 */ int mLanguage;   // eConsoleLanguage
    /* 0x34 */ // vtable pointer
    virtual ~cConsoleConfig();
};

// The PS2 console settings. Size 0x38.
class cPS2ConsoleConfig : public cConsoleConfig {
public:
    cPS2ConsoleConfig();
};

#endif /* UTIL_CONSOLECONFIG_H */
