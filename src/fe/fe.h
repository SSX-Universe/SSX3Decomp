#ifndef FE_FE_H
#define FE_FE_H
#pragma interface

#include "common.h"
#include "vector.h"
#include "ai/rideranim.h"
#include "camera/camera.h"
#include "fe/fadescreen.h"
#include "fe/feboltfilemanager.h"

class cUIEngine;
class cFXLoader;

// The front end's riders, at cFE + 0xB0 (PSP name and member: cFE::mRiderManager; July 17 has cFE::getRiderManager and
// fe/feridermanager.cpp). The PSP's holds four (mHumans[4]); the PS2's two. Its methods are inlined in the PSP build.
class cFERiderManager {
public:
    cFERiderManager();
    ~cFERiderManager();
    // PSP names (DWARF method list, in retail address order).
    const cFERider* getHuman(int index) const;
    cFERider* getHuman(int index);
    bool isHumanVisible(int index);
    void purge();
    void init();
    void update();
    void setHumanCharacter(int index, int charID, bool loadAll);
    void setHumanVisible(int index, bool visible);
    void render();

    /* 0x0000 */ cFERider mRiders[2];
};

// The front end's 3D camera, at cFE + 0x10 (no source name; the PSP has cFECamera there; vtable
// _vt$16tUnknownFECamera). Only what decompiled code uses is declared.
struct tUnknownFECamera : public cSimpleCamera {
    // Unnamed (see docs/unnamed_symbols.md): points the camera from eye to target.
    void func_0015E050(const t4Vector& eye, const t4Vector& target);
};

// The front end base module (PSP name and members; vtable _vt$3cFE). The PS2 adds the bolt files. Size 0xB5AB0.
class cFE : public cFadeScreen {
public:
    cFE();
    virtual ~cFE();
    // PSP names (DWARF method list), except the bolt file accessors, which only the PS2 has.
    const tUnknownFECamera* getCamera() const { return &mCamera; }
    tUnknownFECamera* getCamera() { return &mCamera; }
    const cFERider* getHuman(int index) const { return mRiders.getHuman(index); }
    cFERider* getHuman(int index) { return mRiders.getHuman(index); }
    const cFERiderManager* getRiderManager() const { return &mRiders; }
    cFERiderManager* getRiderManager() { return &mRiders; }
    const tUnknownBoltFileManager* getBoltFiles() const { return &mBoltFiles; } // descriptive name
    tUnknownBoltFileManager* getBoltFiles() { return &mBoltFiles; }             // descriptive name
    cUIEngine* getUI() { return mpUIEngine; }

    /* 0x0000C */ cUIEngine* mpUIEngine; // mpUI in the PSP build
    /* 0x00010 */ tUnknownFECamera mCamera;
    /* 0x000B0 */ cFERiderManager mRiders;
    /* 0x01A70 */ tUnknownBoltFileManager mBoltFiles;
    /* 0xB5AA0 */ cFXLoader* mFXLoader;
};

#endif /* FE_FE_H */
