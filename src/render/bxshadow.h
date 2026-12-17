#ifndef RENDER_BXSHADOW_H
#define RENDER_BXSHADOW_H

#include "common.h"
#include "vector.h"

class cPlayerShadow {
public:
    /* 0x000 */ t3Vector mObjUp;
    /* 0x00c */ t3Vector mProjPos;
    /* 0x018 */ t3Vector mProjNorm;
    /* 0x024 */ float mProjD;
    /* 0x028 */ t3Vector mProjUp;
    /* 0x034 */ t3Vector mProjRight;
    /* 0x040 */ float mDXL;
    /* 0x044 */ float mDXR;
    /* 0x048 */ float mDYU;
    /* 0x04c */ float mDYD;
    /* 0x050 */ t4Matrix mProjMat;
    /* 0x090 */ t4Matrix mCProjMat;
    /* 0x0d0 */ t4Matrix mUVProjMat;
    /* 0x110 */ t4Matrix mTUVProjMat;
    /* 0x150 */ t4Vector mTUVScale;
    /* 0x160 */ t4Vector mTUVTrans;
    /* 0x170 */ int mLockTexture;
    /* 0x174 */ int mShadowTexWidth;
    /* 0x178 */ int mShadowTexHeight;
    /* 0x17c */ int ShadowBone[6];
    
    cPlayerShadow();
    ~cPlayerShadow(); // frees the lock texture (0x375918; the PSP ~cRider calls it here)
    void CalculateShadowProjection(const t3Vector& objPos, const t3Vector& objUp, const t3Vector& lightNorm,
                                   const t4Matrix* pBones, const t4Vector* pHotSpot);
    void InitBones(int Head, int LHand, int RHand, int LFoot, int RFoot, int Hips);
    void AddShadow();
    void LockShadowTexture(); // PSP name
    int GetShadowLockTID() const { return mLockTexture; } // PSP name
    // PSP names. The PSP returns const references; cRider::RenderShadow copies each result, so the PS2 ones
    // return by value.
    t4Matrix GetTUVProjMat() const { return mTUVProjMat; }
    t4Vector GetTUVScale() const { return mTUVScale; }
    t4Vector GetTUVTrans() const { return mTUVTrans; }
};

#endif // RENDER_BXSHADOW_H
