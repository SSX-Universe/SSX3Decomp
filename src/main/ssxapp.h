#ifndef MAIN_SSXAPP_H
#define MAIN_SSXAPP_H
#pragma interface

#include "common.h"
#include "bx/appman.h"
#include "bx/bxstring.h"

class cGame;
class cLoadIndicator;
class cGameModeMan;
class cMCOverlayManager;
class cFEAsyncManager;
class cFELocale;
class cRealFE;
class cDebugFE;
class cInputPad;
class cUIFontInterface;

// The application. The PSP build has Game at 0x88; on PS2 it's at 0x84. Only the members used by
// decompiled code are declared.
class cBE;
class cInput;
class cConsoleConfig;

class cSSXApp : public cAppMan {
public:
    cSSXApp();
    virtual void loadexecpurge();
    virtual void init(int argc, char** argv);
    virtual void purge();
    virtual int flush() const;
    virtual bool preUpdate();
    virtual void timerCallback();
    void parseCommandLine(int argc, char** argv);
    void startGameLoad();
    void initload();
    void initLocale();
    void activateBEOptions();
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
    bool InFE() { return m_pAptFE != 0 || DebugFE != 0; }
    cLoadIndicator* getLoadIndicator() { return LoadIndicator; }
    cGameModeMan* getGameManager() { return GameModeMan; }
    cMCOverlayManager* getMCManager();
    bool hasMCManager();
    cFELocale* getFELocale() { return FELocale; }
    cFEAsyncManager* GetFEAsyncManager() { return FEAsyncManager; }

    /* 0x60 */ bool UseRealFE; // PSP 0x62
    /* 0x64 */ int Unknown64; // cleared by -nohud (ShowHUD in the PSP build)
    /* 0x68 */ int Unknown68;
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ int Unknown74; // set by -autolobby (AutoLobby in the PSP build)
    /* 0x78 */ cBE* BE; // PSP 0x70
    /* 0x7C */ cRealFE* m_pAptFE;  // PSP 0x80
    /* 0x80 */ cDebugFE* DebugFE; // PSP 0x84
    /* 0x84 */ cGame* Game;
    /* 0x88 */ cUIFontInterface* FontInterface; // PSP name from its destructor call
    /* 0x8C */ cFELocale* FELocale; // PSP 0x90
    /* 0x90 */ char Unknown90[0xC];
    /* 0x9C */ cConsoleConfig* ConsoleConfig; // PSP name from its accessor
    /* 0xA0 */ int LoadIconTextureID; // PSP 0xA4
    /* 0xA4 */ cLoadIndicator* LoadIndicator; // PSP name from its accessor
    /* 0xA8 */ cInputPad* InputPads[2]; // PSP 0xAC has one
    /* 0xB0 */ cInput* Inputs[2]; // PSP 0xB0, which has 1
    /* 0xB8 */ void* InputMaps[2]; // cInputMap* in the PSP build
    /* 0xC0 */ cGameModeMan* GameModeMan; // PSP 0xBC
    /* 0xC4 */ cBXString UserName; // these three: PSP names
    /* 0xC8 */ cBXString Password;
    /* 0xCC */ cBXString CommandLineTrack;
    /* 0xD0 */ int UnknownD0;
    /* 0xD4 */ int UnknownD4;
    /* 0xD8 */ int UnknownD8;
    /* 0xDC */ int UnknownDC;
    /* 0xE0 */ int UnknownE0;
    /* 0xE4 */ int UnknownE4;
    /* 0xE8 */ int UnknownE8;
    /* 0xEC */ int UnknownEC[11];
    /* 0x118 */ int Unknown118;
    /* 0x11C */ cFEAsyncManager* FEAsyncManager; // PSP name from its accessor
};

// The running application (small data, PSP name).
extern cSSXApp* SSXApp;
// Nonzero when Unknown64 was zero at startup (name unknown).
extern int D_004A4540;
// Whether the online features are on (PSP name).
extern bool EnableOnline;
// Loads the IOP modules for the network adaptor, modem, USB keyboard and DirtySock, and sets EnableOnline.
void initOnline();

#endif /* MAIN_SSXAPP_H */
