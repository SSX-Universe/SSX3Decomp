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
class cAnimDataBase;
class cGameAnimMap;
class cInputMap;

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
    cInputMap* loadInputMap(const char* name);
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
    cRealFE* getAptFE() { return m_pAptFE; }        // PSP name
    cDebugFE* getDebugFE() { return DebugFE; }      // PSP name
    cUIFontInterface* getFonts() { return FontInterface; } // PSP name
    cInputMap* getInputMap(int index) { return static_cast<cInputMap*>(InputMaps[index]); } // PSP name
    cBXString& getUserName() { return UserName; }  
    cBXString& getPassword() { return Password; }  
    void* getNetMan() { return NetMan; }            // July 17 name
    int getLoadIconTextureID() const { return LoadIconTextureID; } // PSP name
    void setLoadIconTextureID(int id) { LoadIconTextureID = id; } // PSP name
    void endGame() { Game = 0; }                    // PSP name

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
    /* 0x90 */ cAnimDataBase* AnimDataBase; // these two: PSP names
    /* 0x94 */ cGameAnimMap* GameAnimMap;
    /* 0x98 */ char Unknown98[0x4];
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
    /* 0xD0 */ void* NetMan; // July 17 name (from getNetMan; the type is unknown)
    // The loaded big files. PSP names, except that the PS2 keeps one texture file per character set.
    /* 0xD4 */ int mAudioBigFile;
    /* 0xD8 */ int mMusicBigFile;
    /* 0xDC */ int mMusic2BigFile;
    /* 0xE0 */ int mSpeechBigFile;
    /* 0xE4 */ int mScriptDataBigFile;
    /* 0xE8 */ int mModelBigFile;
    /* 0xEC */ int mTextureBigFile[11];
    /* 0x118 */ int mRewardsBigFile;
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
// The model, rewards and character texture big files initload adds (see docs/unnamed_symbols.md).
extern const char* kpCharModelBigFile;
extern const char* kpRewardModelBigFile;
extern const char* kTextureBigFileNames[11];
// Adds one more big file of its own (unnamed).
void loadOverlayBig();
// The loading thread's id (a copy of LoadThreadId that ps2main stores).
extern int gMainThreadId;
// Run by initload between starting the audio and setting its volumes (unnamed): sets the loading thread's priority
// to 0x65.
void raiseMainThreadPriority(); // descriptive name

#endif /* MAIN_SSXAPP_H */
