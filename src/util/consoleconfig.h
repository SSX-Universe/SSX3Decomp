#ifndef UTIL_CONSOLECONFIG_H
#define UTIL_CONSOLECONFIG_H

#pragma interface

#include "common.h"

// How a time of day is printed (PSP enum name; the value names are descriptive).
enum eConsoleTimeFormat {
    kCTime_24HR = 0,
    kCTime_12HR = 1,
};

// How a date is printed (PSP names; the PS2 takes the order of sceScfGetDateNotation).
enum eConsoleDateFormat {
    kCDate_YYYYMMDD = 0,
    kCDate_MMDDYYYY = 1,
    kCDate_DDMMYYYY = 2,
};

// The TV shape (PSP names).
enum eConsoleTVAspect {
    kCTV_Aspect43 = 0,
    kCTV_AspectAnimorphic = 1,
    kCTV_Aspect169 = 2,
};

// The sound output (PSP names).
enum eConsoleSoundMode {
    kSndMode_Mono = 0,
    kSndMode_Stereo = 1,
    kSndMode_Surround = 2,
};

// The console language (PSP names; the PS2 takes the order of sceScfGetLanguage, which stops at Portuguese.
// The PSP adds kCLang_Chinese and kCLang_Korean).
enum eConsoleLanguage {
    kCLang_Japanese = 0,
    kCLang_English = 1,
    kCLang_French = 2,
    kCLang_Spanish = 3,
    kCLang_German = 4,
    kCLang_Italian = 5,
    kCLang_Dutch = 6,
    kCLang_Portuguese = 7,
};

// Console settings (language, time format...). Only what decompiled code uses is declared.
class cConsoleConfig {
public:
    cConsoleConfig() : mTVAspect(0) {}
    static cConsoleConfig* construct();
    // Prints a time of day into dest, at most size characters.
    void setTimeString(unsigned short* dest, int size, int hour, int minute, int second,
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
    // Inline (the PSP map has ~cConsoleConfig and ~cPSPConsoleConfig among all_in_one_util.obj's inline copies):
    // out-of-line copies in inline/consoleconfig_2D4030 and, for cPS2ConsoleConfig, inline/menu_2D39F8.
    virtual ~cConsoleConfig() {}
};

// The PS2 console settings. Size 0x38.
class cPS2ConsoleConfig : public cConsoleConfig {
public:
    cPS2ConsoleConfig();
};

#endif /* UTIL_CONSOLECONFIG_H */
