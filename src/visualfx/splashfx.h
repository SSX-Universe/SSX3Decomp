#ifndef VISUALFX_SPLASHFX_H
#define VISUALFX_SPLASHFX_H

#include "common.h"
#include "vector.h"
#include "object/objnode.h"
#include "argb.h"

// Debug-menu settings of the screen splashes. Only the settings used by decompiled code are declared.
class cSplashToggles {
public:
    static int& NumDrops() { return m_NumDrops; }

    static int m_NumDrops;
};

// One drop on the screen. Size 0x3C on the PS2 (0x50 in the PSP build); PSP member names.
struct tDrop {
    tDrop();
    void init(t2Vector position, const t2Vector& velocity);
    void render(t2Vector& offset);

    /* 0x00 */ bool mActive;
    /* 0x04 */ t2Vector mPosition;
    /* 0x0C */ t2Vector mSize;
    /* 0x14 */ t2Vector mVelocity;
    /* 0x1C */ float mAge;
    /* 0x20 */ float mDeath;
    /* 0x24 */ tARGB mColour;
    /* 0x34 */ float mRotation;
    /* 0x38 */ float mRotationChangeOverLifetime;
};

// One ice crystal on the screen. Size 0x4C on the PS2 (0x60 in the PSP build).
struct tCrystal {
    tCrystal();

    /* 0x00 */ int mNumSpawned;
    /* 0x04 */ bool mActive;
    /* 0x08 */ char Unknown08[0x44];
};

// Snow and water drops and ice crystals splashed onto the screen (camera lens). Size 0x1030.
class cCamera;

class cSplashManager : public cObjNode {
public:
    cSplashManager(const int id, int viewIndex);
    virtual ~cSplashManager();
    virtual void update();
    virtual void render();
    virtual void reset();
    void AddDrop(const t2Vector& position, const t2Vector& velocity);
    static void CameraSnapped(cCamera* camera);

    /* 0x0010 */ unsigned int mViewIndex;
    /* 0x0014 */ int mNumActiveDrops;
    /* 0x0018 */ int mNumActiveCrystals;
    /* 0x001C */ tDrop mDropList[30];
    /* 0x0724 */ tCrystal mCrystalList[30];
    /* 0x100C */ bool mLastCameraPositionValid;
    /* 0x1010 */ t4Vector mLastCameraPosition;
    /* 0x1020 */ float mLastCameraSpeed;
    /* 0x1024 */ float mNumSplashesToAdd;
    /* 0x1028 */ float mLastSnowfallIntensity;
};

#endif /* VISUALFX_SPLASHFX_H */
