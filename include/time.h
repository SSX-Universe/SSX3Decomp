#ifndef TIME_H
#define TIME_H

// Minimal stand-in for the EE C library's <time.h> (newlib), until the SDK headers are added.

struct tm {
    /* 0x00 */ int tm_sec;
    /* 0x04 */ int tm_min;
    /* 0x08 */ int tm_hour;
    /* 0x0C */ int tm_mday;
    /* 0x10 */ int tm_mon;
    /* 0x14 */ int tm_year;
    /* 0x18 */ int tm_wday;
    /* 0x1C */ int tm_yday;
    /* 0x20 */ int tm_isdst;
};

#endif /* TIME_H */
