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
tUnknownSubtitle* func_003B0340(tUnknownSubtitle* self);

// An array of subtitles (descriptive name): the pointer and the count.
struct tUnknownSubtitleArray {
    // Unnamed (devvy: RCMP_AV_SUBTITLE_ARRAY::Init): allocates the subtitles with the library's allocator and gives
    // each the position, the size and its index as string id. Nothing calls it.
    void func_003AF0C8(unsigned int count, int posX, int posY, int width, int height);

    // Unnamed: reads the subtitles from a tab-separated text file whose header row names the columns.
    void func_003AF7F0(char* text, unsigned int length);
    /* 0x0 */ tUnknownSubtitle* Subtitles;
    /* 0x4 */ unsigned int Count;
};

#endif /* _UNKNOWNLIB_TUNKNOWNSUBTITLE_H */
