#ifndef MOVIE_PS2_PS2VIDEODRIVER_H
#define MOVIE_PS2_PS2VIDEODRIVER_H
#pragma interface

#include "common.h"
#include "movie/movieplayer.h"

// One texture tile of the movie frame (the constructor allocates the pointer table under the tag
// "VD::VD_TEXTURE_POINTER"; the record itself is unnamed). Size 0xC.
struct tUnknownVDTexture {
    /* 0x0 */ int mTextureId; // from cGraphicsMan::AddTexture; -1 once removed
    /* 0x4 */ int Unknown4;   // 16, the texture's width
    /* 0x8 */ int Unknown8;   // the tile's width (an Unknown24 entry), the texture's height
};

// The PS2 video driver (the July 17 prototype's class name; its operator new and delete are listed there
// too). Only what decompiled code uses is declared.
class SSX_VD_PS2_SINGLE_BUFFERD : public RCMP::VIDEO_DRIVER {
public:
    SSX_VD_PS2_SINGLE_BUFFERD(RCMP::DECODER* decoder, RCMP::FRAME* frame, cGraphicsMan* graphics,
                              eGMDrawLayer layer);

    // Inline (the July 17 prototype has them as .gnu.linkonce copies); ps2videodriver.cpp emits the copies.
    void* operator new(unsigned int size) { return D_00509430.Alloc("", size, 0, 0, D_00509430.Unknown8); }
    void* operator new[](unsigned int size) { return D_00509430.Alloc("", size, 0, 0, D_00509430.Unknown8); }
    void* operator new(unsigned int size, const char* name, int align, int offset, int flags)
    {
        return D_00509430.Alloc(name, size, align, offset, flags);
    }
    void* operator new[](unsigned int size, const char* name, int align, int offset, int flags)
    {
        return D_00509430.Alloc(name, size, align, offset, flags);
    }
    void operator delete(void* ptr) { D_00509430.Free(ptr); }
    void operator delete[](void* ptr) { D_00509430.Free(ptr); }
    void* operator new(unsigned int size, void* ptr) { return ptr; }
    void operator delete(void* ptr, void* place) {}
    void* operator new[](unsigned int size, void* ptr) { return ptr; }
    void operator delete[](void* ptr, void* place) {}

    virtual ~SSX_VD_PS2_SINGLE_BUFFERD();
    virtual void func_002543F0(float x, float y, float z);
    virtual void func_00254400(float x, float y);
    virtual void func_00254C48(RCMP::FRAME* frame); // unnamed; takes the new frame
    virtual void func_00254DA0();
    virtual void CompleteDraw();

    void func_002548D0(); // draws the frame (not decompiled yet)

    /* 0x08 */ cGraphicsMan* mGraphicsMan;
    /* 0x0C */ RCMP::FRAME* mFrame; // released by CompleteDraw
    /* 0x10 */ SHAPE* Unknown10; // the current frame's image
    /* 0x14 */ tUnknownVDTexture** mTextures;
    /* 0x18 */ int mNumTextures;
    /* 0x1C */ int Unknown1C; // rows of tiles
    /* 0x20 */ int Unknown20; // tiles per row
    /* 0x24 */ int Unknown24[6]; // the tile widths, powers of two
    /* 0x3C */ int Unknown3C; // the draw layer
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
};

// The exponent of value as a float: the base-2 log, rounded down.
int func_00254350(int value);

#endif /* MOVIE_PS2_PS2VIDEODRIVER_H */
