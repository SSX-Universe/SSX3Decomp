#ifndef MOVIE_PS2_PS2VIDEODRIVER_H
#define MOVIE_PS2_PS2VIDEODRIVER_H

#include "common.h"
#include "movie/movieplayer.h"

// The PS2 video driver (the July 17 prototype's class name; its operator new and delete are listed there
// too). Only what decompiled code uses is declared.
class SSX_VD_PS2_SINGLE_BUFFERD : public RCMP::VIDEO_DRIVER {
public:
    void* operator new(unsigned int size);
    void* operator new[](unsigned int size);
    void* operator new(unsigned int size, const char* name, int align, int offset, int flags);
    void* operator new[](unsigned int size, const char* name, int align, int offset, int flags);
    void operator delete(void* ptr);
    void operator delete[](void* ptr);
    void* operator new(unsigned int size, void* ptr);
    void operator delete(void* ptr, void* place);
    void* operator new[](unsigned int size, void* ptr);
    void operator delete[](void* ptr, void* place);

    virtual void func_002543F0(float x, float y, float z);
    virtual void func_00254400(float x, float y);
    virtual void func_00254DA0();
    virtual void CompleteDraw();

    void func_002548D0(); // draws the frame (not decompiled yet)

    /* 0x08 */ cGraphicsMan* mGraphicsMan;
    /* 0x0C */ RCMP::FRAME* mFrame; // released by CompleteDraw
    /* 0x10 */ char Unknown10[0x30];
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
};

// The exponent of value as a float: the base-2 log, rounded down.
int func_00254350(int value);

#endif /* MOVIE_PS2_PS2VIDEODRIVER_H */
