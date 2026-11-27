#ifndef FE_DEBUGFE_H
#define FE_DEBUGFE_H

#include "common.h"
#include "fe/fadescreen.h"
#include "be/belibrary.h"

// The debug menu's list of tracks. Only the members used by decompiled code are declared.
class cTrackFileMan {
public:
    // Whether a location can start a world circuit or big mountain run.
    bool testWCBAMStartLocation(eBELocationID location);
};

class cBackgroundMan {
public:
    cBackgroundMan();

    /* 0x00 */ int* mpiImageTID;
    /* 0x04 */ int miNumImage;
    /* 0x08 */ int miActiveImage;
};

// The pulsing heartbeat effect. Size 0x214.
class cHeartBeat {
public:
    void update();

    /* 0x000 */ char Unknown000[0x214];
};

// A page of the debug front end.
class cDebugScreen {
public:
    virtual ~cDebugScreen();
    virtual void update();
    virtual void draw();
};

// The debug menu's main page. Only the members used by decompiled code are declared.
class cDebugMenuScreen : public cDebugScreen {
public:
    int getMaxAIRiders(eBEGamePath path, eBEGameMode mode, eBEGameEvent event);
};

// The debug front end. Only the members used by decompiled code are declared.
class cDebugFE : public cFadeScreen {
public:
    cDebugFE();
    ~cDebugFE();
    bool loseFocus();
    void update();

    // The PSP layout (members at 0xC there), 4 bytes further on.
    /* 0x10 */ cDebugScreen* Screens[1];
    /* 0x14 */ cDebugScreen* ActiveScreen;
    /* 0x18 */ char Unknown18[0xC];
    /* 0x24 */ cHeartBeat HeartBeat;
};

#endif
