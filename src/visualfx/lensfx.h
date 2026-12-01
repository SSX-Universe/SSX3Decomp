#ifndef VISUALFX_LENSFX_H
#define VISUALFX_LENSFX_H

#include "common.h"
#include "vector.h"
#include "util/menu.h"

struct tHaloRecord;

// The clip flags of a primitive; its values are not known yet.
enum GMClipCodes { kGMClipCodes_Unknown = 0 };

// The camera a view's halos are projected with (PSP name and layout). Size 0x60.
struct tViewInfo {
    /* 0x00 */ tRect mViewRect;
    /* 0x10 */ t4Matrix mViewMat;
    /* 0x50 */ float mFOV;
    /* 0x54 */ float mZNear;
    /* 0x58 */ float mZFar;
};

// A view's sun halo (PSP name; visualfx/sunfx). Size 0x210 on the PS2.
class cSunHalo {
public:
    void Render(tViewInfo& viewInfo, int view);
    void Process(tViewInfo& viewInfo, int view);

    /* 0x000 */ char Unknown000[0x210];
};

// One queued halo. Size 0x30 on the PS2 (the PSP cHalo is 0x38, with two more words at the end).
struct cLightHalo {
    void Render(int view);                // PSP name
    void Process(tViewInfo& viewInfo);    // PSP name

    /* 0x00 */ char Unknown00[0x20]; // mZRect, mZSRect
    /* 0x20 */ tHaloRecord* mpHalo;
    /* 0x24 */ float mZDist;
    /* 0x28 */ float mAngle;
    /* 0x2C */ unsigned short mbOnScreen;
    /* 0x2E */ unsigned short mbRequestZSample;
};

// Draws the lens halos. Only the members used by decompiled code are declared.
class cLensFxMan {
public:
    cLensFxMan();
    virtual ~cLensFxMan();
    virtual void beginDrawFrame(); // PSP name, as are the next two (PSP order)
    virtual void endDrawFrame();
    virtual bool sampleZBuffer(cLightHalo* halo, float* depth); // the signature is inferred from the caller
    static void func_002E3110(void* data); // the draw frame callback the constructor registers
    void func_002E3130();                  // reads back the Z samples the halos asked for
    void render(int view);
    void ProcessLens(int view);
    void DrawLens(int view);
    static cLensFxMan* construct(); // the platform's lens effect manager

    void Reset(int view);
    void AddHalo(tHaloRecord* halo, int view);
    void AddLightHalos(const tHaloRecord** halos, int numHalos, GMClipCodes clipCodes, int view);

    /* 0x00 */ tViewInfo mViewInfo;
    /* 0x60 */ int mNumHalo[2];      // halos queued per view; a single int in the PSP build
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

    /* 0x64A0 */ char Unknown64A0[0x380];
};

#endif /* VISUALFX_LENSFX_H */
