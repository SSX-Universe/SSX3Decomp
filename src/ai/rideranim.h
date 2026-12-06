#ifndef AI_RIDERANIM_H
#define AI_RIDERANIM_H

#pragma interface // animation/gameanimmap emits the out-of-line copies of cRiderAnimBase's inlines

#include "common.h"

class cAnimModel;
class cAnimSequence;
class cAnimSequencer;
class cReplayFramePtr;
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

// One texture a front-end rider holds (PSP name and layout). Size 0xC.
struct tTextureRef {
    /* 0x0 */ int TextureID; // below 0: none
    /* 0x4 */ char Name[8];
};

// The bones a front-end rider maps (PSP name and values); the index into cFERider::mBoneMap.
enum tBoneID {
    kBone_Head = 0,
    kBone_Hip = 1,
    kBone_LHand = 2,
    kBone_LForearm = 3,
    kBone_LThigh = 4,
    kBone_LShin = 5,
    kBone_LFoot = 6,
    kBone_RHand = 7,
    kBone_RForearm = 8,
    kBone_RThigh = 9,
    kBone_RShin = 10,
    kBone_RFoot = 11,
    kBone_BoardRoot = 12,
    kBone_BoardChild = 13,
    kBone_Num = 14,
};

class cAttachedEmitterFX;
class cBoltOnFXInterface;
class cBEProfileLib;

// A front-end rider. The member names are the PSP build's; the PS2 has bools of one word and two more
// effect pointers before the bone map. Only what decompiled code uses is declared. Size 0xCE0.
class cFERider {
public:
    cFERider();
    ~cFERider();
    void setProfileIndex(int index) { mProfileIndex = index; } // PSP name
    unsigned int getAnimFilter() const { return mAnimFilter; }
    bool isLoaded() const
    {
        return static_cast<unsigned int>(mCharID) < 10 && mDoneLoadingTextures && mCompiledModel;
    }
    // Looks up the skeleton index of each bone the front end uses (parts 0 the rider, 1 the board).
    void initBoneMap();
    void setVisible(bool visible);
    void setCharID(int charID, bool loadAll);
    bool init(int profileIndex, int charID, bool loadAll);
    void purge();
    void cancelAllFiles();
    void queueLoadExtraTextures();
    // PSP names (all_in_one_fe DWARF; see docs/unnamed_symbols.md); the func_ ones have no PSP method that fits.
    void compileModel();
    void render();
    void update();
    void updateModelPose();
    void translate(const t4Vector& offset);
    void rotate(const t4Vector& axis, float angle);
    void translateBoard(const t4Vector& offset);
    void rotateBoard(const t4Vector& axis, float angle);
    const t4Vector& getBonePosition(tBoneID bone) const;
    void setBonePosition(tBoneID bone, const t4Vector& position);
    const tQuaternion& getBoneQuaternion(tBoneID bone) const;
    void setBoneQuaternion(tBoneID bone, const tQuaternion& rotation);
    int getAnimID(); // a tAIAnimID (declared below this class)
    float getAnimPercent();
    void updateAnimModelParts();
    bool func_0019FD58();  // loads the textures of the equipped items; true once all are in
    bool func_001A0100();  // adds the model parts of the equipped items; true once all are in
    int getTextureID(const char* name);
    void addTextureFile(void* file, bool replace); // adds a shape file's images as textures
    void setPose(const tPose& pose);      // PSP name
    void setBoardPose(const tPose& pose); // PSP name
    void speak(); // clears mCustomized (else mSelected), telling cSSXAudio
    void func_0019FA78(cBEProfileLib* career); // null: the rider's own career
    void loadTextures(cBEProfileLib* profile, int unknown1, int unknown2);
    void loadModels(cBEProfileLib* career, struct tBEProfileSlot* previous, bool loadAll, int unknown);

    /* 0x000 */ int mCharID; // below 0: nothing loaded
    /* 0x004 */ int mProfileIndex;
    /* 0x008 */ cAnimModel* mpAnimModel;
    /* 0x00C */ class cRiderAnim* mpRiderAnim;
    /* 0x010 */ bool mLoadAll;
    /* 0x014 */ bool mRiderIsPosed;
    /* 0x018 */ int mNumTextureRefs;
    /* 0x01C */ tTextureRef mTextureRefs[256];
    /* 0xC1C */ bool mCustomized;
    /* 0xC20 */ bool mSelected;
    /* 0xC24 */ int mNewCharID;
    /* 0xC28 */ bool mNewLoadAll;
    /* 0xC2C */ unsigned int mDrawLayer; // eGMDrawLayer; below 0: attached emitters use layer 0x16, otherwise this + 1
    /* 0xC30 */ tPose mPose;
    /* 0xC50 */ tPose mBoardPose;
    /* 0xC70 */ cAttachedEmitterFX* mpAttachedEmitterFX; // no PSP member
    /* 0xC74 */ cBoltOnFXInterface* mpBoltOnFX;          // no PSP member
    /* 0xC78 */ int mBoltPoints;
    /* 0xC7C */ int mBoneMap[kBone_Num];
    /* 0xCB4 */ bool mCompiledModel;
    /* 0xCB8 */ bool mDoneLoadingTextures;
    /* 0xCBC */ bool mDoneLoadingModels;
    /* 0xCC0 */ bool mDoneUpdatingModelParts;
    /* 0xCC4 */ bool mSetVisible;
    /* 0xCC8 */ bool mVisible; // nonzero: render the attached emitters
    /* 0xCCC */ bool mAnimateBoard;
    /* 0xCD0 */ bool mUberIrradiance;
    /* 0xCD4 */ int mSafeRenderCount; // below 0: not waiting for the frames in flight
    /* 0xCD8 */ unsigned int mAnimFilter;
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

// PSP names. The PS2 has no ChangeFakie, GetGoing or Idle category: the runs of cAIAnimEventMap::AnimPlayAttr
// line up with the PSP table once those three are taken out (docs/data_sections.md).
enum tAIAnimCategoryID {
    kANCAT_None = 0,
    kANCAT_AirAdj = 1,
    kANCAT_AirCycle = 2,
    kANCAT_Block = 3,
    kANCAT_BoardPress = 4,
    kANCAT_Bobble = 5,
    kANCAT_Bump = 6,
    kANCAT_Cruise = 7,
    kANCAT_Handplant = 8,
    kANCAT_IntoAir = 9,
    kANCAT_Land = 0xA,
    kANCAT_OutOfAir = 0xB,
    kANCAT_Prewind = 0xC,
    kANCAT_Punch = 0xD,
    kANCAT_RailSpin = 0xE,
    kANCAT_Railslide = 0xF,
    kANCAT_Reaction = 0x10,
    kANCAT_Taunt = 0x11,
    kANCAT_Grab = 0x12,
    kANCAT_Tweak = 0x13,
    kANCAT_Uber = 0x14,
    kANCAT_UberGrind = 0x15,
    kANCAT_WHitNoBoard = 0x16,
    kANCAT_WHitLoseBoard = 0x17,
    kANCAT_WTumbleNoBoard = 0x18,
    kANCAT_WSlideNoBoard = 0x19,
    kANCAT_WStuckNoBoard = 0x1A,
    kANCAT_WHit = 0x1B,
    kANCAT_WTumble = 0x1C,
    kANCAT_WSlide = 0x1D,
    kANCAT_WRecover = 0x1E,
    kANCAT_WStuck = 0x1F,
    kANCAT_Num = 0x20,
    kANCAT_All = 0x21,
};

// How one rider animation plays. Size 0x1C.
struct tAIAnimPlayAttr {
    /* 0x00 */ tAIAnimCategoryID AnimCategory;
    /* 0x04 */ int UpdateRule; // PSP names; the PS2 values are unnamed (2 loops)
    /* 0x08 */ int ExpireRule;
    /* 0x0C */ tAIAnimSequencerID SequencerID;
    /* 0x10 */ float BlendInTime;
    /* 0x14 */ float EmptySeqrBlendInTime;
    /* 0x18 */ float BlendOutTime;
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
    static const char* func_00311860(tAIAnimID anim); // the animation's name; "--error--" in retail
    static tAIAnimCategoryID getCategory(tAIAnimID anim) { return getAnimPlayAttr(anim)->AnimCategory; }
    static tAIAnimSequencerID getSequencerID(tAIAnimID anim) { return getAnimPlayAttr(anim)->SequencerID; }
    static float getBlendInTime(tAIAnimID anim) { return getAnimPlayAttr(anim)->BlendInTime; }
    static int getUpdateRule(tAIAnimID anim) { return getAnimPlayAttr(anim)->UpdateRule; }
    static int getExpireRule(tAIAnimID anim) { return getAnimPlayAttr(anim)->ExpireRule; }
    static float getEmptySeqrBlendInTime(tAIAnimID anim) { return getAnimPlayAttr(anim)->EmptySeqrBlendInTime; }
    static float getBlendOutTime(tAIAnimID anim) { return getAnimPlayAttr(anim)->BlendOutTime; }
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
    static void purgeAIAnimEventMap();
    cAnimSequencer* getSequencer(tAIAnimSequencerID sequencer);
    const char* getAIAnimSequencerName(tAIAnimID anim) const;
    const char* getAIAnimName(tAIAnimID anim) const;
    void changeIsFlipped(bool flipped);
    void removeAll(tAIAnimSequencerID sequencer);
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
    void linkToFERider(cFERider* rider);
    virtual void updateRule(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    virtual void expireRule(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
    tGameAnimDataID mapAIDToGAD(tAIAnimID anim) const;
    void triggerAnimSound(unsigned short tag);
    tAIAnimID onExpireINTO_SPIN_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_FL_STAND(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_AIR(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_CRUISE(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_AIR(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_CRUISE(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_GEAR_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_RAIL(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_RSFS(cAnimSequencer* sequencer, cAnimSequence* sequence);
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
    int onUpdateASYNC_CRUISE3(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_CRUISE5(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int update5Cycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                      tGameAnimDataID second, tGameAnimDataID third, tGameAnimDataID fourth, tGameAnimDataID fifth,
                      float value);
    int onUpdateASYNC_BRAKE(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_RAIL(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_AIR_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_BP_BAL(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_BP_INTO(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_BP_PIVOT(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);

    /* 0x60 */ cRider* Rider;
    /* 0x64 */ cFERider* FERider;
};

#endif /* AI_RIDERANIM_H */
