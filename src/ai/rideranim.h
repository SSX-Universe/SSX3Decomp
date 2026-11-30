#ifndef AI_RIDERANIM_H
#define AI_RIDERANIM_H

#include "common.h"

class cAnimModel;
class cAnimSequence;
class cAnimSequencer;
class cAnimSequence;

// A rider animation's data slot (names from the PSP build). Only the values used by decompiled code are listed.
enum tGameAnimDataID {
    kGAD_R_BRAKE_FWD_CYC = 33,
    kGAD_R_BRAKE_TS2_CYC = 34,
    kGAD_R_BRAKE_HS2_CYC = 36,
    kGAD_A_CYC_1 = 137,
    kGAD_A_CYC_2 = 138,
    kGAD_Invalid = 519, // 804 in the PSP build
};
#include "animation/animmodel.h"
class cRider;
struct tAnimID;

// A front-end rider. Only what decompiled code uses is declared.
class cFERider {
public:
    unsigned int getAnimFilter() const { return mAnimFilter; }
    // Looks up the skeleton index of each bone the front end uses (parts 0 the rider, 1 the board).
    void initBoneMap();
    // Unnamed (fe/ferider and the _Unknown units).
    void func_0019E538(int visible);
    void func_0019E960(int arg0, int arg1, int arg2);
    void func_0019EBA0();
    void func_0019FA78(int unknown);
    void func_0019FBE0(class cBEProfileLib* profile, int unknown1, int unknown2);

    /* 0x000 */ int mLoadState;
    /* 0x004 */ char Unknown004[0x4];
    /* 0x008 */ cAnimModel* mpAnimModel;
    /* 0x00C */ class cRiderAnim* mpRiderAnim;
    /* 0x010 */ char Unknown010[0xC1C];
    /* 0xC2C */ unsigned int UnknownC2C; // below 0: attached emitters use draw layer 0x16, otherwise this + 1
    /* 0xC30 */ char UnknownC30[0x4C];
    /* 0xC7C */ int mBoneMap[14];
    /* 0xCB4 */ int UnknownCB4;
    /* 0xCB8 */ int UnknownCB8;
    /* 0xCBC */ char UnknownCBC[0xC];
    /* 0xCC8 */ bool UnknownCC8; // nonzero: render the attached emitters
    /* 0xCCC */ int UnknownCCC;
    /* 0xCD0 */ char UnknownCD0[0x8];
    /* 0xCD8 */ unsigned int mAnimFilter;
    /* 0xCDC */ char UnknownCDC[0x4];
};

// From the PSP debug build.
enum tAIAnimSequencerID {
    kSEQR_GraftCycle = 0,
    kSEQR_Graft = 1,
    kSEQR_Body = 2,
    kSEQR_HeadRel2nd = 3,
    kSEQR_TorsoRel2nd = 4,
    kSEQR_LegsRel2nd = 5,
    kSEQR_Num = 6,
};

// A rider animation. Only the values used by decompiled code are listed. The PS2 values differ from the
// PSP ones (kAID_AirCycle is 0xDB there). IDs with no PSP name are written as raw values where used.
enum tAIAnimID {
    kAID_FinishStand = 3, // PSP name and value
    kAID_CruiseFwd = 5, // same value as the PSP build
    kAID_AirCycle = 0x11F,
    kAID_Invalid = 0x1B6, // no animation (0x29E in the PSP build)
};

enum tAIAnimCategoryID {
    kANCAT_None = 0,
    kANCAT_Block = 3,
    kANCAT_Punch = 0xD, // PSP 16: the PS2 has three fewer categories between these
    kANCAT_RailSpin = 0xE,
    // PS2 values: three lower than the PSP ones (cSpinControl::isGrabHeld and the next two)
    kANCAT_Grab = 0x12,
    kANCAT_Tweak = 0x13,
    kANCAT_Uber = 0x14,
    kANCAT_UberGrind = 0x15,
    kANCAT_WHitNoBoard = 0x16,
    kANCAT_WHitLoseBoard = 0x17,
    kANCAT_WTumbleNoBoard = 0x18,
    kANCAT_WSlideNoBoard = 0x19,
    kANCAT_WStuckNoBoard = 0x1A,
    kANCAT_WSlide = 0x1D,
};

// How one rider animation plays. Size 0x1C.
struct tAIAnimPlayAttr {
    /* 0x00 */ tAIAnimCategoryID AnimCategory;
    /* 0x04 */ char Unknown04[0x8];
    /* 0x0C */ tAIAnimSequencerID SequencerID;
    /* 0x10 */ float BlendInTime;
    /* 0x14 */ char Unknown14[0x8];
};

// The run of probability variants that belongs to one AI animation (PSP names). Size 0x4.
struct tAnimVariantIndex {
    /* 0x0 */ short StartIndex;
    /* 0x2 */ short NumVar;
};

// The AI animation of each probability variant, in order (see docs/unnamed_symbols.md). No source name.
struct tUnknownAnimVariantList {
    int AIDs[472];
};

// One weighted game animation an AI animation can map to (PSP name; the PSP filter is 64 bits). Size 0xC.
struct tAnimProbVariant {
    /* 0x0 */ tGameAnimDataID GameAnim;
    /* 0x4 */ int Prob;
    /* 0x8 */ unsigned int Filter;
};

// The table of every rider animation's play attributes.
class cAIAnimEventMap {
public:
    static tAIAnimPlayAttr* getAnimPlayAttr(tAIAnimID anim);
    static tAIAnimCategoryID getCategory(tAIAnimID anim) { return getAnimPlayAttr(anim)->AnimCategory; }
    static tAIAnimSequencerID getSequencerID(tAIAnimID anim) { return getAnimPlayAttr(anim)->SequencerID; }
    static float getBlendInTime(tAIAnimID anim) { return getAnimPlayAttr(anim)->BlendInTime; }
    void initMaps();
    tGameAnimDataID mapAIDToGAD(tAIAnimID anim, unsigned int filter) const;

    static tAIAnimPlayAttr AnimPlayAttr[];
    static tAnimProbVariant AnimProbVar[];

    /* 0x000 */ tAnimVariantIndex AIDProbVarIndex[437]; // 669 entries and two more arrays in the PSP build
};

// Names from the SSX On Tour (PSP) debug info. The PS2 members sit 0x10 lower than the PSP build's.
// Only the members decompiled so far are declared.
class cRiderAnimBase {
public:
    cRiderAnimBase();
    void reset();
    void clearGraftingMask() { GraftingMask = ~0ul; }
    void setIsFlipped(bool flipped) { IsFlipped = flipped; }
    void setHeadingOffset(float heading)
    {
        OrientationOffset.P = t4Vector::Origin;
        tquat rotation;
        rotation.setAxisAngle(t4Vector::ZAxis, -heading);
        OrientationOffset.Q = rotation;
    }
    float getFrameRateFactor() const;
    unsigned long getGraftingMask() const;
    const tPose& getOrientationOffset() const;
    bool isFlipped() const;
    void setFrameRateFactor(float factor);
    void setGraftingMask(unsigned long mask);
    void updateAnimation(float timeWarp, bool minimalOnly);
    void setupAnimation(bool minimalOnly);
    void expireAnimation();
    void blendOutAll(tAIAnimSequencerID sequencer, float blendTime);
    static void initAIAnimEventMap();
    cAnimSequence* getCurrentAnimSequence(tAIAnimSequencerID sequencer);
    tAIAnimID playInto(cAnimSequencer* sequencer, cAnimSequence* sequence, tAIAnimID anim);
    tAIAnimID play(tAIAnimID anim, bool restart, float blendTime);
    bool isCurrentAnimEndFlag(tAIAnimSequencerID sequencer) const;
    tAIAnimID getCurrentAnimID(tAIAnimSequencerID sequencer) const;
    float getCurrentAnimFramePercent(tAIAnimSequencerID sequencer) const;
    void playFromAnimID(tAIAnimID anim, tAnimID animID, float blendIn);
    // Starts anim on sequencer; returns the AI anim now playing there.
    tAIAnimID onInput(cAnimSequencer* sequencer, tAIAnimID anim, tAnimID animID, bool restart, float blendIn,
                      int priority);
    // The first blend frame of anim at the given time (animID invalid: the game's map picks the animation).
    tAnimBlendFrame getAIAnimFrame(tAIAnimID anim, float time, tAnimID animID);
    tAIAnimID playBlendIn(cAnimSequencer* sequencer, cAnimSequence* sequence, tAIAnimID anim);
    tAIAnimCategoryID getCurrentAnimCategory(tAIAnimSequencerID sequencer) const;

    /* 0x00 */ tAIAnimID CurrentAnimID[kSEQR_Num];
    /* 0x18 */ bool IsFlipped;
    /* 0x1C */ float FrameRateFactor;
    /* 0x20 */ unsigned long GraftingMask; // 64 bits, all set when nothing is grafted
    /* 0x28 */ char Unknown28[0x8];
    /* 0x30 */ tPose OrientationOffset;
    /* 0x50 */ cAnimSequencer* Sequencer;
    /* 0x54 */ cAnimModel* AnimModel;
    /* 0x58 */ // vtable pointer (0x0048D7D8)
    virtual ~cRiderAnimBase();
    // Advances one playing sequence by time (the PSP name and signature; cRiderAnim overrides it).
    virtual void updateRule(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    // Reacts to a sequence that has reached its end (the PSP name; cRiderAnim overrides it).
    virtual void expireRule(cAnimSequencer* sequencer, cAnimSequence* sequence);
    virtual tGameAnimDataID mapAIDToGAD(tAIAnimID anim) const;
    float getAIAnimDuration(tAIAnimID anim) const;
    float getAIAnimEventTime(tAIAnimID anim, int tag) const;
    void changeHeadingOffset(float heading);
    void changeOrientationOffset(const tPose& offset);
    void setOrientationOffset(const tPose& offset);

    // The one map from AI animations to events (small data).
    static cAIAnimEventMap* AIAnimEventMap;
};

// Drives a rider's animations, linked either to an in-game cRider or to a front-end cFERider.
class cRiderAnim : public cRiderAnimBase {
public:
    void checkForSoundEvents(cAnimSequence* sequence); // PSP name
    cRiderAnim();
    void linkToRider(cRider* rider);
    tGameAnimDataID mapAIDToGAD(tAIAnimID anim) const;
    void triggerAnimSound(unsigned short tag);
    tAIAnimID onExpireINTO_SPIN_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void onExpireINTO_FL_STAND(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void onExpireINTO_AIR(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void onExpireINTO_CRUISE(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_AIR(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void onExpireBLENDTO_CRUISE(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void onExpireBLENDTO_GEAR_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void onExpireBLENDTO_RAIL(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void onExpireINTO_RSFS(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_PRESS(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireNOP(cAnimSequencer* sequencer, cAnimSequence* sequence);
    int updateIntoCycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                         tGameAnimDataID second);
    int updatePosNegSlider(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                            tGameAnimDataID second, float slider);
    int onUpdateCYCLE(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_GATEROCK(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_PREWIND(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateFWD(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateHOLD_LAST(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_HANDPLANT(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int update3Cycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                      tGameAnimDataID second, tGameAnimDataID third, float value);
    int onUpdateASYNC_UBERGRIND(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_AIR_ADJ(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    void onUpdateASYNC_CRUISE3(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    void onUpdateASYNC_CRUISE5(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int update5Cycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                      tGameAnimDataID second, tGameAnimDataID third, tGameAnimDataID fourth, tGameAnimDataID fifth,
                      float value);
    void onUpdateASYNC_BRAKE(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    void onUpdateASYNC_RAIL(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    void onUpdateASYNC_AIR_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    void onUpdateASYNC_BP_BAL(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_BP_INTO(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_BP_PIVOT(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);

    /* 0x60 */ cRider* Rider;
    /* 0x64 */ cFERider* FERider;
};

#endif /* AI_RIDERANIM_H */
