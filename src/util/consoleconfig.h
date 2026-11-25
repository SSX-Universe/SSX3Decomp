#ifndef UTIL_CONSOLECONFIG_H
#define UTIL_CONSOLECONFIG_H

#include "common.h"

// Console settings (language, time format...). Only what decompiled code uses is declared.
class cConsoleConfig {
public:
    static cConsoleConfig* construct();

    /* 0x00 */ char Unknown00[0x38];
};

// The PS2 console settings. Size 0x38.
class cPS2ConsoleConfig : public cConsoleConfig {
public:
    cPS2ConsoleConfig();
};

#endif /* UTIL_CONSOLECONFIG_H */
