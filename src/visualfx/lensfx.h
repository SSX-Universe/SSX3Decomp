#ifndef VISUALFX_LENSFX_H
#define VISUALFX_LENSFX_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "util/menu.h"
#include "argb.h"

struct tHaloRecord;

// The clip flags of a primitive; its values are not known yet.
// PSP names: the render passes the fog volumes and halos inside the frustum as INSIDE and those crossing it as
// CROSSING.
enum GMClipCodes {
    GM_CLIPCODE_INSIDE = 0,
    GM_CLIPCODE_OUTSIDE = 1,
    GM_CLIPCODE_CROSSING = 2,
};

// The camera a view's halos are projected with (PSP name and layout). Size 0x60.
struct tViewInfo {
    /* 0x00 */ tRect mViewRect;
    /* 0x10 */ t4Matrix mViewMat;
    /* 0x50 */ float mFOV;
    /* 0x54 */ float mZNear;
    /* 0x58 */ float mZFar;
};

// One queued halo. Size 0x30 on the PS2 (the PSP cHalo is 0x38, with two more words at the end).
struct cLightHalo {
    cLightHalo(); // out of line and empty
    void Render(int view);                // PSP name
    void Process(tViewInfo& ViewInfo);    // PSP name

    /* 0x00 */ tRect mZRect;  // PSP names: the 16x16 box around the halo
    /* 0x10 */ tRect mZSRect; // the same box kept inside the viewport, where the Z buffer is sampled
    /* 0x20 */ tHaloRecord* mpHalo;
    /* 0x24 */ float mZDist;
    /* 0x28 */ float mAngle;
    /* 0x2C */ unsigned short mbOnScreen;
    /* 0x2E */ unsigned short mbRequestZSample;
};

// One flare of the sun halo (PSP name and members). Size 0x1C on the PS2: the PSP's is 0x20.
struct tSunLens {
    /* 0x00 */ int mType;      // which flare texture
    /* 0x04 */ float mPosition; // along the line from the sun through the screen centre
    /* 0x08 */ float mScale;
    /* 0x0C */ tARGB mColor;
};

// A view's sun halo (PSP name and members; visualfx/sunfx). Size 0x210 on the PS2.
class cSunHalo : public cLightHalo {
public:
    cSunHalo();
    void InitLens();
    void RenderLens(tViewInfo& ViewInfo);
    void Render(tViewInfo& ViewInfo, int ViewID);
    void Process(tViewInfo& ViewInfo, int ViewID);

    /* 0x030 */ tSunLens mSunLens[16];
    /* 0x1F0 */ t4Vector mScreenPosition;
    /* 0x200 */ int mNumLens;
    /* 0x204 */ float mfOcclude;
};

// Draws the lens halos. Only the members used by decompiled code are declared.
class cLensFxMan {
public:
    static int mbDrawSun;
    cLensFxMan();
    virtual ~cLensFxMan();
    virtual void beginDrawFrame(); // PSP name, as are the next two (PSP order)
    virtual void endDrawFrame();
    virtual bool sampleZBuffer(cLightHalo& halo, float& depth) = 0; // the signature of cPS2LensFxMan's
    static void _drawFrameCallBack(void* data); // the draw frame callback the constructor registers
    void SampleLens();                  // reads back the Z samples the halos asked for
    void render(int ViewID);
    void ProcessLens(int ViewID);
    void DrawLens(int view);
    static cLensFxMan* construct(); // the platform's lens effect manager
    void SetNumViews(int numviews); // inline in the original (July 17 .gnu.linkonce.t copy)
    void Lock(bool lock);           // inline in the original (July 17 .gnu.linkonce.t copy)
    // The inline in lensfx.cpp (100/80/200; its callers pass unsigned flags) is a different radius whose PSP name
    // is not known.
    static float getHaloRadius(unsigned int type);
    // A halo type's radius (PSP name and signature; out of line, just before lensfx).
    static float getHaloRadius(int type);

    void Reset(int ViewID);
    void AddHalo(tHaloRecord* halo, int view);
    void AddLightHalos(const tHaloRecord** halos, int numHalos, GMClipCodes clipCodes, int view);

    /* 0x00 */ tViewInfo mViewInfo;
    /* 0x60 */ int mNumHalo[1][2];   // [0][view]: halos queued; a single int in the PSP build
    /* 0x68 */ cLightHalo mLightHalo[1][2][256]; // [0][view][halo]: the constructor loops over a leading 1
    /* 0x6068 */ char Unknown6068[0x8];
    /* 0x6070 */ cSunHalo mSunHalo[1][2]; // [0][view]
    /* 0x6490 */ int mNumViews;
    /* 0x6494 */ int mbLocked;
    /* 0x6498 */ int mTexID;
    // vtable pointer at 0x649C
};

// The PS2's lens effects (cPSPLensFxMan in the PSP build). Size 0x6820.
class cPS2LensFxMan : public cLensFxMan {
public:
    cPS2LensFxMan();
    virtual ~cPS2LensFxMan();

    virtual bool sampleZBuffer(cLightHalo& halo, float& depth);

    /* 0x64A0 */ unsigned long mFinishPacket[4]; // GIF packet: FINISH; descriptive name
    /* 0x64C0 */ unsigned long mZReadPacket[10]; // GIF packet: the local-to-host transfer of the z rectangle; descriptive name
    /* 0x6510 */ unsigned char mZSamples[0x310]; // the z samples read back (24 bits each); descriptive name
};

// Inline bodies (their out-of-line copies are in inline/lensfx_2F7BD0).
inline void cLensFxMan::SetNumViews(int numviews)
{
    mNumViews = numviews;
}

inline void cLensFxMan::Lock(bool lock)
{
    mbLocked = lock;
}

#endif /* VISUALFX_LENSFX_H */
