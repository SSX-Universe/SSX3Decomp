#ifndef MAIN_GAME_H
#define MAIN_GAME_H

#pragma interface

#include "common.h"
#include "util/menu.h"
#include "fe/fadescreen.h"
#include "main/gamestate.h"

struct tHaloRecord;
struct tParticleInstanceRecord;
struct tInstanceRecord;
struct tPatchRecord;
namespace nash {
class Cell;
struct CellKey;
class Nash;
}
class cWorld;
class cOcclusionMan;
struct tBoundBox;

// A cell the frustum touches and which of its clip planes it crosses (PSP name and layout). Size 0x8.
struct CellClipT {
    /* 0x0 */ const nash::Cell* pCell;
    /* 0x4 */ unsigned int uVisMask;
};

class FrustumIntersector;

// Walks the cells of a Nash tree for a FrustumIntersector, sorting them into inside and crossing (PSP name and
// members). Size 0x10.
class FrustumCallback {
public:
    FrustumCallback(FrustumIntersector& i, cOcclusionMan& om, unsigned int vm, bool insidefrustum)
        : frustumintersector(i), occlusionman(om), vismask(vm), unknown(insidefrustum)
    {
    }
    void operator()(const nash::Cell& cell, const nash::CellKey& key) const;

    /* 0x0 */ FrustumIntersector& frustumintersector;
    /* 0x4 */ cOcclusionMan& occlusionman;
    /* 0x8 */ unsigned int vismask;
    /* 0xC */ int unknown; // a bool in the PSP build; stored as a word here
};

// What the camera frustum contains (PSP name and members; the PS2 layout is 0x40 shorter before the halo lists).
// Only the fog volume and light halo lists are declared; the cells, instances and patches come before them.
class FrustumIntersector {
public:
    FrustumIntersector(nash::Nash* nash, cOcclusionMan& occlusionMan, const tBoundBox& box,
                       cWorld* world); // PSP name and signature
    // PSP names.
    void crossinginstance(tInstanceRecord* inst, unsigned int vismask);
    inline bool instancetest(tInstanceRecord* inst);                         // defined where used
    inline void insideinstance(tInstanceRecord* inst, unsigned int vismask); // defined where used
    void crossingpatch(tPatchRecord* patch, unsigned int vismask);
    inline void insidepatch(tPatchRecord* patch, unsigned int vismask); // defined where used
    void crossingfogvolume(tParticleInstanceRecord* fogvolume, unsigned int vismask);
    inline void insidefogvolume(tParticleInstanceRecord* fogvolume, unsigned int vismask); // defined where used
    void AddAllInstancesCrossing(CellClipT* pCellClip, int nCellClips);
    void AddAllPatchesCrossing(CellClipT* pCellClip, int nCellClips);
    void AddAllTypedCrossing(CellClipT* pCellClip, int nCellClips);
    void AddAllInstancesInside(CellClipT* pCellClip, int nCellClips);
    void AddAllPatchesInside(CellClipT* pCellClip, int nCellClips);
    void AddAllTypedInside(CellClipT* pCellClip, int nCellClips);

    // PSP names; inline on the PS2.
    // Adds a light halo to the inside list (the PSP asserts there is room for it).
    void crossinglighthalo(tHaloRecord* lighthalo) { lighthalosinside[numlighthalosinside++] = lighthalo; }
    void insidelighthalo(tHaloRecord* lighthalo) { lighthalosinside[numlighthalosinside++] = lighthalo; }
    tInstanceRecord* const* getinstancesinside(int& num) const
    {
        num = numinstancesinside;
        return instancesinside;
    }
    tInstanceRecord* const* getinstancescrossing(int& num) const
    {
        num = numinstancescrossing;
        return instancescrossing;
    }
    tPatchRecord* const* getpatchesinside(int& num) const
    {
        num = numpatchesinside;
        return patchesinside;
    }
    tPatchRecord* const* getpatchescrossing(int& num) const
    {
        num = numpatchescrossing;
        return patchescrossing;
    }
    tParticleInstanceRecord* const* getfogvolumesinside(int& num) const
    {
        num = numfogvolumesinside;
        return fogvolumesinside;
    }
    tParticleInstanceRecord* const* getfogvolumescrossing(int& num) const
    {
        num = numfogvolumescrossing;
        return fogvolumescrossing;
    }
    tHaloRecord* const* gethalorecordsinside(int& num) const
    {
        num = numlighthalosinside;
        return lighthalosinside;
    }
    tHaloRecord* const* gethalorecordscrossing(int& num) const
    {
        num = numlighthaloscrossing;
        return lighthaloscrossing;
    }

    /* 0x0000 */ cOcclusionMan& occlusionman; // PSP name
    /* 0x0004 */ const tBoundBox& camerabox;  // PSP name
    /* 0x0008 */ char Unknown0008[0x8];
    // The PS2 keeps two matrices where the PSP has its two PSPFrustumAABBIntersectors (VFIntersect, GFIntersect).
    /* 0x0010 */ t4Matrix clipmatrix;   // the graphics manager's net matrix (PSP local name)
    /* 0x0050 */ t4Matrix guardbandmat; // cPS2GraphicsMan::GuardBandMatrix (PSP local name)
    /* 0x0090 */ cWorld* world;           // PSP 0xD0
    /* 0x0094 */ int numcellsinside;
    /* 0x0098 */ CellClipT cellsinside[512];
    /* 0x1098 */ int numcellscrossing;
    /* 0x109C */ CellClipT cellscrossing[512];
    /* 0x209C */ int numinstancesinside;
    /* 0x20A0 */ tInstanceRecord* instancesinside[2048];
    /* 0x40A0 */ int numinstancescrossing;
    /* 0x40A4 */ tInstanceRecord* instancescrossing[1024];
    /* 0x50A4 */ tInstanceRecord* lastinstance;
    /* 0x50A8 */ int numpatchesinside;
    /* 0x50AC */ tPatchRecord* patchesinside[2048];
    /* 0x70AC */ int numpatchescrossing;
    /* 0x70B0 */ tPatchRecord* patchescrossing[512];
    /* 0x78B0 */ tPatchRecord* lastpatch;
    /* 0x78B4 */ int numfogvolumesinside;
    /* 0x78B8 */ tParticleInstanceRecord* fogvolumesinside[128];
    /* 0x7AB8 */ tParticleInstanceRecord* lastfogvolume;
    /* 0x7ABC */ int numfogvolumescrossing;
    /* 0x7AC0 */ tParticleInstanceRecord* fogvolumescrossing[64];
    /* 0x7BC0 */ int numlighthalosinside;
    /* 0x7BC4 */ tHaloRecord* lighthalosinside[256];
    /* 0x7FC4 */ int numlighthaloscrossing;
    /* 0x7FC8 */ tHaloRecord* lighthaloscrossing[128];
};

class cFlagManager;
class cFont;
class cAI;
class cBXNash;
class cCutSceneTransitionMan;
class cWorld;
class cCamera;
class cInstanceMan;
class cSurfPropCache;
class cWorldSound;
class cCrowdMan2d;
class cCrowdMan3d;

// Owns the cameras of the player views. Layout from the PSP debug info, checked against PS2 code (the PS2
// build has two player cameras, the PSP one four). Only the members used by decompiled code are declared.
class cGameViewMan {
public:
    cGameViewMan(unsigned int uiNumPlayers);
    ~cGameViewMan();
    bool isStreamReady();
    unsigned int getNumView() const { return m_uiNumView; }
    void snapAll();
    void updateStreamFocus();
    void updateAll();
    // Splits or joins the views when the game state changes.
    void updateViewState();
    cCamera* getCurrentView() const { return PlayerCamera[m_uiCurrentView]; }
    int getNumPlayers() const { return m_uiNumPlayers; }
    cCamera* getView(unsigned int id) const { return PlayerCamera[id]; }
    unsigned int getCurrentViewNum() const { return m_uiCurrentView; }

    /* 0x00 */ unsigned int m_uiNumPlayers;
    /* 0x04 */ cCamera* PlayerCamera[2];
    /* 0x0C */ int m_GFState; // eGFState
    /* 0x10 */ unsigned int m_uiNumView;
    /* 0x14 */ unsigned int m_uiCurrentView;
    /* 0x18 */ tRect m_ViewRect[2]; // four in the PSP build
};

// The running game. Only the members used by decompiled code are declared.
class cTransitionMan;
class cReplay;
class cReplayFramePtr;
class cFXLoader;
class cSplashManager;
class cSkyBox;
class cFogParticleMan;
class cLensFxMan;
class cBigFile;
class cInputSync;
class cOcclusionMan;
class cBXLoadIndicator;
class cWScriptMan;
class cPlaybackMan;
class cUIEngine;
class cSectionMan;
class cStreamPause;
class cWorldLightMan;
class cSnowFall;
class cAIVisualEffectsObjNode;
class cVisualEffectsObjNode;
class cSSXStatsObjNode;

enum tPauseState {
    kPauseState_Init = 0,
    kPauseState_EventOverlay = 1,
    kPauseState_Menu = 2,
    kPauseState_Mission = 3,
    kPauseState_Viewer = 4,
    kPauseState_PathEditor = 5,
    kPauseState_PathEditorRecord = 6,
    kPauseState_ManualCam = 7,
    kPauseState_Replay = 8,
    kPauseState_AudioComm = 9,
    kPauseState_NIS = 10,
    kPauseState_Preview = 11,
    kPauseState_NetworkError = 12,
    kPauseState_Num = 13,
};

// What the game is paused for: a stack of states and the flags of the current one (all static, as in the PSP
// build).
class cPauseState {
public:
    cPauseState()
    {
        StackIdx = 0;
        set(kPauseState_Init);
    }
    static void set(tPauseState state);
    static bool isPaused(unsigned int mask) { return (Flags & mask) != 0; }
    static bool isActive(unsigned int mask) { return (Flags & mask) == 0; } // PSP name
    static void push(tPauseState state)
    {
        StackIdx++;
        Stack[StackIdx] = state;
        Flags = FlagsTable[state];
    }
    static void clear() { StackIdx = 0; } // PSP name
    static void pop()
    {
        StackIdx--;
        Flags = FlagsTable[Stack[StackIdx]];
    }

    // One more entry than the PSP: state 13 is the PS2 network error state (see cGameComm::updateDisplayError).
    static unsigned int FlagsTable[kPauseState_Num + 1];
    static unsigned int Flags;
    static int StackIdx;
    static tPauseState Stack[8];
};

class cMultiParticleMan;
class cMenuSys;

class cGame : public cFadeScreen {
public:
    void renderVideo(); // PSP name
    void updateAI(); // PSP name
    void renderFogVolumes(const FrustumIntersector& fi); // PSP name
    void renderLightHalos(const FrustumIntersector& fi, int ViewID); // PSP name
    void renderModels(const FrustumIntersector& frustum); // PSP name
    void renderPatches(const FrustumIntersector& fi); // PSP name
    void updateDebug(); // PSP name; empty in retail
    bool updateStreamLoading(); // PSP name
    bool updateUI(); // PSP name
    void preUpdateOnline(); // PSP name
    void updateVibration(); // PSP name
    bool updateScreenFade(); // PSP name
    void loadTrack(); // PSP name
    cGame();
    virtual ~cGame() {}
    // cAppModule's slots, in the retail vtable's order (0x0047D110).
    virtual void load();
    virtual void purge();
    virtual bool loseFocus();
    virtual void gainFocus();
    virtual void update();
    virtual bool render();
    virtual void writeToReplayFrame(cReplayFramePtr* data);
    virtual void readFromReplayFrame(cReplayFramePtr* data);
    cCamera* getCurrentRenderView();
    void sectionLoaded(unsigned int sectionId);
    void sectionUnloading(unsigned int sectionId);
    void renderBuckets();
    unsigned int getCurrentRenderViewNum() { return ViewMan->getCurrentViewNum(); }
    cCamera* getGameView(unsigned int view) { return ViewMan->PlayerCamera[view]; }
    unsigned int getNumGameView() { return ViewMan->getNumView(); }
    bool isPreloadedStateReady();
    void setState(int iNextState, int startupFlag, bool bForce);
    void updateState();
    void doNextState();
    void resetWorld();
    void stopReplay();
    void partialRestart();
    void restart();
    void exit(bool reEntry);
    cAI* getAI() { return AI; }
    cSectionMan* getSectionMan() { return SectionMan; }
    cUIEngine* getUI() { return UI; }
    void loadWScriptManSection(unsigned int sectionId);
    cReplay* getReplay() { return Replay; }
    cSplashManager* getSplashManager(int viewIndex);
    cPlaybackMan* getPlaybackMan() { return PlaybackMan; }
    cSurfPropCache* getSurfPropCache() { return SurfPropCache; }
    cFont* getDebugFont() { return DebugFont; }
    cMenuSys* getMenuSys() { return MenuSys; }
    int getCurrentState() { return mCurrentStateID; }
    int getPreviousState() { return mPrevStateID; }
    cFXLoader* getFXLoader() { return FXLoader; }
    cAIVisualEffectsObjNode* getAIVisualEffectsObjNode() { return aivisualEffectsMan; }
    cVisualEffectsObjNode* getVisualEffectsObjNode() { return VisualEffectsMan; }
    cSnowFall* getSnowFall() { return SnowFall; }
    // Unnamed (see docs/unnamed_symbols.md).
    cCrowdMan2d* getCrowdMan2d() const { return CrowdMan2d; } // July 17 names
    cCrowdMan3d* getCrowdMan3d() const { return CrowdMan3d; }
    // Unnamed: updates the stream focus, and flags the stream as paused when it isn't ready.
    bool updateStreamFocus()
    {
        ViewMan->updateStreamFocus();
        if (IsStreamPaused) {
            return false;
        }
        if (!ViewMan->isStreamReady()) {
            IsStreamPaused = 1;
            m_bFlushStreamer = 1;
            return false;
        }
        return true;
    }
    // Unnamed (not in the PSP build): pauses for a replay and starts it.
    void startReplay();
    // Unnamed (not in the PSP build): drops a pending preload and cancels the one in progress.
    void cancelPreloadingState();
    cGameState* getCurrentStateInstance() { return mCurrentState; }
    cBXNash* getNash() { return BXNash; }
    cWorld* getWorld() { return World; }
    cMultiParticleMan* getMultiParticleMan() const;
    cInstanceMan* getInstanceMan() const { return InstanceMan; }
    cOcclusionMan* getOcclusionMan() const { return OcclusionMan; }
    cWorldLightMan* getWorldLightMan() const { return WorldLightMan; }
    cBXLoadIndicator* getLoadIndicator() const { return LoadIndicator; }
    cSkyBox* getSkyBox() { return SkyBox; }
    cInputSync* getInputSync() { return InputSync; }
    cGameViewMan* getViewMan() { return ViewMan; }
    cCutSceneTransitionMan* getCutSceneTransitionman() { return CutSceneTransitionMan; }
    int getControllerUnplugged() { return ControllerUnplugged; }
    cWorldSound* getWorldSound() { return WorldSound; }
    cFlagManager* getFlagManager() { return FlagManager; }
    void setPreloadState(int iNextState);
    bool canUserActivatePauseMenu();
    bool activatePauseMenu(bool inOverlay);
    cTransitionMan* getTransitionMan(int viewIndex);

    // The PSP build has AI at 0x14 and BXNash at 0x28 (8 bytes further on), the same managers up to
    // SectionMan (0x7C) and InputSync (0x80), then a cPauseState at 0x84 and ViewMan at 0x88; on PS2 ViewMan
    // is at 0x84.
    // The cFadeScreen base ends at 0xC; the vtable pointer is at 0x0.
    /* 0x0C */ cAI* AI;
    /* 0x10 */ cWorld* World; // PSP 0x18
    /* 0x14 */ cSkyBox* SkyBox; // PSP 0x1C
    /* 0x18 */ cFogParticleMan* FogMan; // PSP 0x20
    /* 0x1C */ cLensFxMan* LensFxMan; // PSP 0x24
    /* 0x20 */ cBXNash* BXNash;
    /* 0x24 */ cFont* DebugFont; // PSP 0x2C
    /* 0x28 */ cReplay* Replay; // PSP 0x30
    /* 0x2C */ cFXLoader* FXLoader; // PSP 0x34
    /* 0x30 */ cWScriptMan* WScriptMan;
    /* 0x34 */ cPlaybackMan* PlaybackMan;
    /* 0x38 */ cCrowdMan2d* CrowdMan2d; // descriptive name (its allocation tag, like the members around it); restarted by clear
    /* 0x3C */ cCrowdMan3d* CrowdMan3d; // descriptive name (its allocation tag); restarted by reset
    /* 0x40 */ cMultiParticleMan* MultiParticleMan;
    /* 0x44 */ cSurfPropCache* SurfPropCache;
    /* 0x48 */ cUIEngine* UI; // the PSP build has its Apt in-game UI after it
    /* 0x4C */ cWorldSound* WorldSound; // PSP 0x50
    /* 0x50 */ cAIVisualEffectsObjNode* aivisualEffectsMan; // PSP 0x54
    /* 0x54 */ cVisualEffectsObjNode* VisualEffectsMan; // PSP 0x58
    /* 0x58 */ cSSXStatsObjNode* SSXStatsMan; // PSP 0x5C
    /* 0x5C */ cTransitionMan* TransitionMan[2]; // one per player
    /* 0x64 */ cCutSceneTransitionMan* CutSceneTransitionMan;
    /* 0x68 */ cSplashManager* SplashManager[2]; // PSP 0x6C
    /* 0x70 */ cFlagManager* FlagManager;
    /* 0x74 */ cSnowFall* SnowFall; // PSP 0x78
    /* 0x78 */ cSectionMan* SectionMan; // PSP 0x7C
    /* 0x7C */ cInputSync* InputSync; // PSP 0x80
    /* 0x80 */ cPauseState PauseState; // no data: its constructor resets the static stack
    /* 0x84 */ cGameViewMan* ViewMan;
    /* 0x88 */ cInstanceMan* InstanceMan; // PSP 0x8C
    /* 0x8C */ cOcclusionMan* OcclusionMan;
    /* 0x90 */ cWorldLightMan* WorldLightMan; // PSP 0x94
    /* 0x94 */ cBXLoadIndicator* LoadIndicator; // PSP 0x98
    /* 0x98 */ cStreamPause* StreamPause; // PSP 0x9C
    /* 0x9C */ bool IsStreamPaused;  // PSP name (0xA8 there)
    /* 0xA0 */ bool m_bFlushStreamer; // PSP name (0xA9 there)
    /* 0xA4 */ cMenuSys* MenuSys; // PSP 0xAC
    /* 0xA8 */ cBigFile* mpTrackBigFile; // PSP 0xB0
    /* 0xAC */ int mUpdateTick; // PSP 0xB4
    /* 0xB0 */ cGFEventStartState mEventStartState;
    /* 0xD0 */ cGFPreEventState mPreEventState;
    /* 0xE0 */ cGFGateState mGateState;
    /* 0xF0 */ cGFRidingState mRidingState;
    /* 0x100 */ cGFFinishlineState mFinishlineState;
    /* 0x118 */ cGFEndState mEndState;
    /* 0x128 */ cGFPostEventState mPostEventState;
    /* 0x138 */ cGFEndWaitState mEndWaitState;
    /* 0x148 */ cGFTransportWaitState mTransportWaitState;
    /* 0x158 */ cGFTrackStartState mTrackStartState;
    /* 0x178 */ cGFSectionLoadState mSectionLoadState;
    /* 0x18C */ cGFPodiumState mPodiumState;
    /* 0x19C */ cGFNextHeatState mNextHeatState;
    /* 0x1B8 */ cGFUserSelectState mUserSelectState;
    /* 0x1DC */ cGFSessionTeleportState mSessionTeleportState;
    /* 0x1EC */ cGFReplayStartState mReplayStartState;
    /* 0x1FC */ cGameState* mPrevState; // the PSP build has the bool m_bNeedModelCaching before it
    /* 0x200 */ cGameState* mCurrentState;
    /* 0x204 */ cGameState* mPreloadingState;
    /* 0x208 */ int mPendingPreloadStateID;
    /* 0x20C */ int mPreloadStateID;
    /* 0x210 */ int mPendingStateID;
    /* 0x214 */ int mCurrentStateID;
    /* 0x218 */ int mPrevStateID;
    /* 0x21C */ int mPendingStateStartupFlag;
    /* 0x220 */ int mBoxTextureID; // PSP name and place: the menu box texture (also cMenuSys::BoxTexture); purge removes it
    /* 0x224 */ int ControllerUnplugged;
    /* 0x228 */ int PauseOwner; // the controller that opened the pause menu (PSP name)
};

// Unnamed (see docs/unnamed_symbols.md): called at the end of every cGame::update; its file's globals include
// gNetworkErrorMessage.
void updateMessages();
// The pad of the last front-end input (PSP name; also declared in fe/festateoptions.h).
extern int gReplayPadNum;
// Unnamed: set (not -1) when cGame::update must open the network error overlay.
extern unsigned int gNetworkErrorMessage;


// Out-of-line copies in inline/game_244240 (#pragma implementation).

// Replaces the state on top of the stack.
inline void cPauseState::set(tPauseState state)
{
    Flags = FlagsTable[state];
    Stack[StackIdx] = state;
}


inline cMultiParticleMan* cGame::getMultiParticleMan() const
{
    return MultiParticleMan;
}

inline cCamera* cGame::getCurrentRenderView()
{
    return ViewMan->getCurrentView();
}

#endif /* MAIN_GAME_H */
