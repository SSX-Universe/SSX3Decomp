#ifndef _UNKNOWNLIB_TUNKNOWNSUBTITLE_H
#define _UNKNOWNLIB_TUNKNOWNSUBTITLE_H

#include "common.h"

// One movie library subtitle's settings (descriptive name; no source name is known); size 0x34. The setters
// func_003B03A8 to func_003B03D0 store to its first words (position, size, string id, frame number).
struct tUnknownSubtitle {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    unsigned int Unknown10;
    unsigned int Unknown14;
    int Unknown18;
    int Unknown1C;
    int Unknown20;
    unsigned char Unknown24;
    unsigned char Unknown25;
    unsigned char Unknown26;
    unsigned char Unknown27;
    int Unknown28;
    int Unknown2C;
    int Unknown30;
};

// Fills in the default settings (name unknown) and returns the object.
tUnknownSubtitle* InitSubtitle(tUnknownSubtitle* self);

namespace RCMP {
// The movie library's subtitle array (PSP DWARF name and Init signatures): the pointer and the count.
struct AV_SUBTITLE_ARRAY {
    // Allocates the subtitles with the library's allocator and gives each the position, the size and its index as
    // string id. Nothing calls it.
    void Init(unsigned int NumberOfSubtitle, int x, int y, unsigned int w, unsigned int h);

    // Reads the subtitles from a tab-separated text file whose header row names the columns.
    void Init(void* Data, unsigned int DataSize);
    /* 0x0 */ tUnknownSubtitle* Subtitles;
    /* 0x4 */ unsigned int Count;
};
}

#endif /* _UNKNOWNLIB_TUNKNOWNSUBTITLE_H */
