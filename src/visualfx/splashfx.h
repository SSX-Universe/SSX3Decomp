#ifndef VISUALFX_SPLASHFX_H
#define VISUALFX_SPLASHFX_H

#include "common.h"
#include "vector.h"
#include "object/objnode.h"

// Snow and water drops and ice crystals splashed onto the screen (camera lens). Size 0x1030.
class cSplashManager : public cObjNode {
public:
    ~cSplashManager();
    virtual void reset();

    /* 0x0010 */ unsigned int mViewIndex;
    /* 0x0014 */ int mNumActiveDrops;
    /* 0x0018 */ int mNumActiveCrystals;
    /* 0x001C */ char mDropList[30 * 0x3C];     // tDrop[30]
    /* 0x0724 */ char mCrystalList[30 * 0x4C];  // tCrystal[30]
    /* 0x100C */ bool mLastCameraPositionValid;
    /* 0x1010 */ t4Vector mLastCameraPosition;
    /* 0x1020 */ float mLastCameraSpeed;
    /* 0x1024 */ float mNumSplashesToAdd;
    /* 0x1028 */ float mLastSnowfallIntensity;
};

#endif /* VISUALFX_SPLASHFX_H */
