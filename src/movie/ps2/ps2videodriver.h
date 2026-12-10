#ifndef MOVIE_PS2_PS2VIDEODRIVER_H
#define MOVIE_PS2_PS2VIDEODRIVER_H
#pragma interface

#include "common.h"
#include "movie/movieplayer.h"

// One texture tile of the movie frame (the constructor allocates the pointer table under the tag
// "VD::VD_TEXTURE_POINTER"; the record itself is unnamed). Size 0xC.
struct tUnknownVDTexture {
    /* 0x0 */ int m_iTexID; // from cGraphicsMan::AddTexture; -1 once removed
    /* 0x4 */ int Unknown4;   // 16, the texture's width
    /* 0x8 */ int Unknown8;   // the tile's width (an Unknown24 entry), the texture's height

    static void* operator new(unsigned int size); // from the video heap (inline in ps2videodriver.cpp)
    tUnknownVDTexture(const char* pixels, int height);
};

// The PS2 video driver (the July 17 prototype's class name; its operator new and delete are listed there
// too). Only what decompiled code uses is declared.
class SSX_VD_PS2_SINGLE_BUFFERD : public RCMP::VIDEO_DRIVER {
public:
    SSX_VD_PS2_SINGLE_BUFFERD(RCMP::DECODER* decoder, RCMP::FRAME* frame, cGraphicsMan* graphics,
                              eGMDrawLayer layer);

    // Inline (the July 17 prototype has them as .gnu.linkonce copies); ps2videodriver.cpp emits the copies.
    void* operator new(unsigned int size) { return RCMP::rcmp_sys.Alloc("", size, 0, 0, RCMP::rcmp_sys.Unknown8); }
    void* operator new[](unsigned int size) { return RCMP::rcmp_sys.Alloc("", size, 0, 0, RCMP::rcmp_sys.Unknown8); }
    void* operator new(unsigned int size, const char* name, int align, int offset, int flags)
    {
        return RCMP::rcmp_sys.Alloc(name, size, align, offset, flags);
    }
    void* operator new[](unsigned int size, const char* name, int align, int offset, int flags)
    {
        return RCMP::rcmp_sys.Alloc(name, size, align, offset, flags);
    }
    void operator delete(void* ptr) { RCMP::rcmp_sys.Free(ptr); }
    void operator delete[](void* ptr) { RCMP::rcmp_sys.Free(ptr); }
    void* operator new(unsigned int size, void* ptr) { return ptr; }
    void operator delete(void* ptr, void* place) {}
    void* operator new[](unsigned int size, void* ptr) { return ptr; }
    void operator delete[](void* ptr, void* place) {}

    virtual ~SSX_VD_PS2_SINGLE_BUFFERD();
    virtual void SetPosition(float x, float y, float z);
    virtual void SetScale(float x, float y);
    virtual void Draw(RCMP::FRAME* frame); // PSP names for these four (SSX_VD_PSP_ONE_TEXTURE)
    virtual void ReDraw();
    virtual void CompleteDraw();

    void func_002548D0(); // draws the frame

    /* 0x08 */ cGraphicsMan* m_pGrMan;
    /* 0x0C */ RCMP::FRAME* mFrame; // released by CompleteDraw
    /* 0x10 */ SHAPE* Unknown10; // the current frame's image
    /* 0x14 */ tUnknownVDTexture** m_ppTex;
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
