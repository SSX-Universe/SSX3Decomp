#ifndef MAIN_SSXAPP_H
#define MAIN_SSXAPP_H

#include "common.h"
#include "bx/appman.h"

class cGame;
class cLoadIndicator;
class cGameModeMan;
class cMCOverlayManager;
class cFEAsyncManager;
class cFELocale;
class cAptFE;
class cDebugFE;
class cInputPad;

// The application. The PSP build has Game at 0x88; on PS2 it's at 0x84. Only the members used by
// decompiled code are declared.
class cBE;
class cInput;
class cConsoleConfig;

class cSSXApp : public cAppMan {
public:
    virtual ~cSSXApp();
    virtual void loadexecpurge();
    virtual void init(int argc, char** argv);
    virtual void purge();
    virtual int flush() const;
    virtual bool preUpdate();
    virtual void timerCallback();
    void startGameLoad();
    void initload();
    void startFELoad();
    cBE* getBE() { return BE; }
    cInput* getInput(int index) { return Inputs[index]; }
    int getNumInputs() const { return 2; }
    void endFE()
    {
        m_pAptFE = 0;
        DebugFE = 0;
    }
    cConsoleConfig* getConsoleConfig() { return ConsoleConfig; }
    cGame* getGame() { return Game; }
    bool InGame() { return Game != 0; }
    cLoadIndicator* getLoadIndicator() { return LoadIndicator; }
    cGameModeMan* getGameManager() { return GameModeMan; }
    cMCOverlayManager* getMCManager();
    cFELocale* getFELocale() { return FELocale; }
    cFEAsyncManager* GetFEAsyncManager() { return FEAsyncManager; }

    /* 0x60 */ bool UseRealFE; // PSP 0x62
    /* 0x64 */ char Unknown64[0x14];
    /* 0x78 */ cBE* BE; // PSP 0x70
    /* 0x7C */ cAptFE* m_pAptFE;  // PSP 0x80
    /* 0x80 */ cDebugFE* DebugFE; // PSP 0x84
    /* 0x84 */ cGame* Game;
    /* 0x88 */ char Unknown88[0x4];
    /* 0x8C */ cFELocale* FELocale; // PSP 0x90
    /* 0x90 */ char Unknown90[0xC];
    /* 0x9C */ cConsoleConfig* ConsoleConfig; // PSP name from its accessor
    /* 0xA0 */ char UnknownA0[0x4];
    /* 0xA4 */ cLoadIndicator* LoadIndicator; // PSP name from its accessor
    /* 0xA8 */ cInputPad* InputPads[2]; // PSP 0xAC has one
    /* 0xB0 */ cInput* Inputs[2]; // PSP 0xB0, which has 1
    /* 0xB8 */ char UnknownB8[0x8];
    /* 0xC0 */ cGameModeMan* GameModeMan; // PSP 0xBC
    /* 0xC4 */ char UnknownC4[0x58];
    /* 0x11C */ cFEAsyncManager* FEAsyncManager; // PSP name from its accessor
};

// The running application (small data, PSP name).
extern cSSXApp* SSXApp;

#endif /* MAIN_SSXAPP_H */
