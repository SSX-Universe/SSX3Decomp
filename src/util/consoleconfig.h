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
    static cConsoleConfig* construct();
    // Prints a time of day into dest, at most size characters.
    void func_002C6F78(unsigned short* dest, int size, int hour, int minute, int second,
                       eConsoleTimeFormat format);

    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ int mTVAspect; // eConsoleTVAspect
    /* 0x28 */ char Unknown28[0xC];
    /* 0x34 */ // vtable pointer
    virtual ~cConsoleConfig();
};

// The PS2 console settings. Size 0x38.
class cPS2ConsoleConfig : public cConsoleConfig {
public:
    cPS2ConsoleConfig();
};

#endif /* UTIL_CONSOLECONFIG_H */
