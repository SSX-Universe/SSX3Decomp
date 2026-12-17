#include "common.h"
#include "render/playerlights.h"
#include "ai/airpredictor.h"
#include "render/graphicsman.h"
#include "render/font.h"
#include "render/irradiance.h"
#include "eamath.h"
#include "be/beintstat.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "be/berules.h"
#include "be/beintnewrace.h"
#include "realmem.h"
#include "animation/animmodel.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"
#include "bx/memman.h"
#include "ai/ridermetrix.h"
#include "visualfx/worldlightman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/occlude.h"
#include "ai/rider.h"
#include "animation/mdfarchive.h"
#include "be/belibrary.h"
#include "be/beintbolt.h"
#include "be/bedbbolt.h"
#include "be/beintcharacter.h"
#include "scripter/ssxscriptengine.h"
#include "path/pathsys.h"
#include "replay/replaycache.h"
#include "replay/replay.h"
#include "replay/playbackman.h"
#include "intersect/bxnash.h"
#include "ai/ai.h"
#include "ai/dangerman.h"
#include "main/gamemodeman.h"
#include "ai/focusbox.h"
#include "ai/riderhandler.h"
#include "sound/audiointerface.h"
#include "refpack.h"
#include "asyncfile.h"
#include "intersect/overlaplist.h"
#include "sound/ssxaudio.h"
#include "thread.h"
#include "render/bxshadow.h"
#include "intersect/riderspheretree.h"
#include "visualfx/boltonfxinterface.h"
#include "visualfx/attachedemitterfx.h"
#include "visualfx/transitionman.h"
#include "visualfx/renderstateman.h"
#include "main/sectionman.h"
#include "visualfx/attachedemitterfx.h"
#include "network/gamecomm.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"
#include "util/surfprop.h"
#include "stdlib.h"
#include "intersect/worldinttypes.h"
#include "sound/bankmanager.h"
#include "world/worldcache.h"
#include "confman/cmai.h"
#include "render/rendertoggles.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1080[] = "hips";
char D_004A1088[] = "head";
char D_004A1090[] = "morph";
char D_004A1098[] = "NULL";
char D_004A10A0[] = "Packed";
char D_004A10A8[] = "Loose";
char D_004A10B0[] = "Powder";
char D_004A10B8[] = "Ice";
char D_004A10C0[] = "Water";
char D_004A10C8[] = "Slush";
char D_004A10D0[] = "Gravel";
char D_004A10D8[] = "Wood";
char D_004A10E0[] = "Metal";
char D_004A10E8[] = "Sand";
char D_004A10F0[] = "Grass";
char D_004A10F8[] = "%d:%d%d";
#endif

INCLUDE_ASM("ai/rider", InitTerminalVelocityTable__Fv);
#ifdef SKIP_ASM
// The terminal velocity table in km/h, indexed [attribute 0 or 1][surface step][boost warp step][crouch]:
// updateTerminalVelocity interpolates it. PSP name (the same 0xC0-byte table there).
extern float kTerminalVelocityTable[2][3][4][2];

// PSP name (ai/topspeed.cpp, called by cTerminalVelocityTableStaticInitializer there too).
void InitTerminalVelocityTable()
{
    for (int attrib = 0; attrib < 2; attrib++) {
        for (int surface = 0; surface < 3; surface++) {
            for (int boost = 0; boost < 4; boost++) {
                for (int crouch = 0; crouch < 2; crouch++) {
                    int attribValue = attrib == 0 ? 5 : 0;
                    int surfaceValue = surface == 0 ? 20 : (surface == 1 ? 11 : 0);
                    int boostValue = boost == 0 ? 20 : (boost == 1 ? 15 : (boost == 2 ? 10 : 0));
                    int crouchValue = crouch == 0 ? 5 : 0;
                    kTerminalVelocityTable[attrib][surface][boost][crouch] =
                        120.0f - (attribValue + surfaceValue + boostValue + crouchValue);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", updateTerminalVelocity__6cRider);
#ifdef SKIP_ASM
// Eases TerminalVelocity toward a value interpolated from the terminal velocity table by the speed attribute,
// the surface, the boost warp and the crouch.
void cRider::updateTerminalVelocity()
{
    float attrib = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
                       ->getSpeedAttrib(AIIndex, mForcedAttribLevel) +
                   1.0f - 1.0f;
    const tSurfData* surfData = SSXApp->getGame()->getSurfPropCache()->getSurfData(SurfaceType);
    eMotionState state = getMotionState();
    float surfaceBlend = state == MS_Ground ? surfData->TerminalVelocity : 1.0f;
    bool positive = 0.0f < surfaceBlend;
    int surfaceStep = positive ? 1 : 0;
    float stepBlend = positive ? surfaceBlend : surfaceBlend + 1.0f;
    int boostStep = 0;
    if (BoostWarp >= 0.1f) {
        boostStep = 1;
        if (BoostWarp >= 0.4f) {
            boostStep = 3;
            if (BoostWarp < 0.8f) {
                boostStep = 2;
            }
        }
    }
    float crouch = 1.0f;
    if (state == MS_Ground) {
        crouch = Crouch.Value;
    }
    float speeds[2];
    float weight00 = (1.0f - stepBlend) * (1.0f - crouch);
    float weight01 = (1.0f - stepBlend) * crouch;
    float weight10 = stepBlend * (1.0f - crouch);
    float weight11 = stepBlend * crouch;
    for (int i = 0; i < 2; i++) {
        speeds[i] = weight00 * kTerminalVelocityTable[i][surfaceStep][boostStep][0] +
                    weight10 * kTerminalVelocityTable[i][surfaceStep + 1][boostStep][0] +
                    weight01 * kTerminalVelocityTable[i][surfaceStep][boostStep][1] +
                    weight11 * kTerminalVelocityTable[i][surfaceStep + 1][boostStep][1];
    }
    float target;
    if (state == MS_Air) {
        target = 3333.3335f;
    } else {
        target = (attrib * speeds[1] + (1.0f - attrib) * speeds[0]) * (100.0f / 3.6f);
        ConsecutiveAirFrames = 0;
        float blend = 0.9f;
        if (IsRidingFakie != IsGoofyStance && BoostWarp <= 0.0f) {
            target *= 0.98f;
        }
        if (target < TerminalVelocity) {
            blend = 0.97f;
        }
        target = (1.0f - blend) * target + blend * TerminalVelocity;
    }
    TerminalVelocity = target;
    if (UberState >= eUS_UltraUber && BoostWarp > 0.0f) {
        TerminalVelocity = mMinUltraBoostVelocity >? TerminalVelocity;
    }
}
#endif

INCLUDE_ASM("ai/rider", riderLoaderCmp__FPCvT0);
#ifdef SKIP_ASM
// qsort comparator for the rider part loaders' tRiderLoader lists (populateMdlLoadList, populateTexLoadList):
// a case-insensitive compare of the file names they start with (PSP name).
int riderLoaderCmp(const void* p0, const void* p1)
{
    return strcasecmp(static_cast<const char*>(p0), static_cast<const char*>(p1));
}
#endif

INCLUDE_ASM("ai/rider", __6cRider);
#ifdef SKIP_ASM
cRider::cRider()
{
    unsigned int none = 0xFFFFFFFF;
    AIIndex = -1;
    ViewIndex = -1;
    SafeRenderTick = -1;
    SectionID = kSECTION_SKY_F;
    LoadingState = RIDER_LOAD_INIT;
    RenderRider = true;
    Human = false;
    Actor = false;
    Local = true;
    RiderAnim = 0;
    AnimModel = 0;
    SphereTree = 0;
    InTunnel = false;
    PatchRID = none;
    PatchUV = t2Vector::Zero;
    TrackPathIntersect = new ("Track path intersect info", 0, 0) tPathIntersectInfo;
    AIPathIntersect = new ("AI path intersect info", 0, 0) tPathIntersectInfo;
    OverlapList = new ("OverlapList", 0, 0) cOverlapList(SSXApp->getGame()->getNash());
    AttachedEmitterFX = new ("AttachedEmitterFX", 0, 0) cAttachedEmitterFX(this);
    BoltOnFX = new ("cBoltOnFXInterface", 0, 0) cBoltOnFXInterface(this, AttachedEmitterFX);
    LineHint = new ("Line Intersect Hint", 0, 0) tIntHint;
    WallHint = new ("Wall Intersect Hint", 0, 0) tIntHint;
    MEM_fill(ActiveLights, 0, sizeof(ActiveLights));
    FocusBox = 0;
    DangerLevel = 0;
    mPlayingNIS = false;
    mHasTriggeredSpeechEvents = false;
    mHiddenNIS = false;
    mScriptCurrPosOffset.clear();
    mScriptCurrRotX = 0.0f;
    mScriptCurrRotY = 0.0f;
    mScriptCurrRotZ = 0.0f;
    mNISShowBoardVisualFX = false;
    mOnGroundNIS = true;
    mLastSpeed = 0.0f;
    for (int i = 3; i >= 0; i--) {
        mSoundHandles[i] = -1;
    }
    mBoarderShadow = new ("BoaderShadow", 0, 0) cPlayerShadow;
    TestSurfaceType = -1;
    ShadowDrawn = 0;
    mIsRiderOnScreen = false;
    mUpdateMinAnimOnly = false;
    InitScriptObject();
    mWipeoutSlideHandle = -1;
    mWipeoutTumbleHandle = -1;
    cAudioInterface::bxAudio()->RiderCreated(this);
    mInitialBoostPower = 0.0f;
    mBoostMode = kBOOST_Normal;
    mWipeoutRecoveryMode = kWRM_Normal;
    mAllowedBoostPowerSources = 0x1F;
    UbersAllowed = 3;
    mAllowNaturalAir = 1;
    mMinUltraBoostVelocity = 4000.0f;
    mUltraTightTurningRate = 0.18f;
    mUltraBoostAccelerationRate = 0.015f;
    mLaunchDelaySecs = 0;
    mForcedAttribLevel = 0;
}
#endif

INCLUDE_ASM("ai/rider", _$_6cRider);
#ifdef SKIP_ASM
cRider::~cRider()
{
    cAudioInterface::bxAudio()->RiderDeleted(this);
    DeInitScriptObject();
    delete RiderAnim;
    delete AnimModel;
    delete SphereTree;
    delete TrackPathIntersect;
    delete AIPathIntersect;
    delete AirPredictor;
    if (FocusBox) {
        SSXApp->getGame()->getAI()->FocusMan->removebox(FocusBox);
    }
    delete FocusBox;
    delete RiderMetrix;
    delete OverlapList;
    delete WallHint;
    delete LineHint;
    delete BoltOnFX;
    delete AttachedEmitterFX;
    delete mBoarderShadow;
}
#endif

INCLUDE_ASM("ai/rider", addFocusBox__6cRider);
#ifdef SKIP_ASM
void cRider::addFocusBox()
{
    FocusBox = new ("FocusBox", 0, 0) cFocusBox;
    SSXApp->getGame()->getAI()->FocusMan->addbox(FocusBox);
}
#endif

INCLUDE_ASM("ai/rider", addRiderMetrix__6cRider);
#ifdef SKIP_ASM
void cRider::addRiderMetrix()
{
    RiderMetrix = new ("RiderMetrix", 0, 0) cRiderMetrix;
    RiderMetrix->linkToRider(this);
}
#endif

INCLUDE_ASM("ai/rider", getEquippedBolts__6cRiderPP9tCharBolt);
#ifdef SKIP_ASM
int cRider::getEquippedBolts(tCharBolt** bolts)
{
    int count = 0;
    cBEBoltInterface* equipment =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    int character = cBELibrary::getCharacterID(AIIndex);
    int cheat = cBELibrary::getCheatCharacterID(AIIndex);
    cBEBoltDB* db = cBEBoltInterface::getBoltDB();

    if (cheat) {
        character = cheat;
        tCharBolt* bolt = db->getCharBolts(character);
        int total = db->getNumCharBolts(character);
        for (int i = 0; i < total; i++, bolt++) {
            bolts[count++] = bolt;
        }
        return count;
    }

    cBEProfileLib* career = equipment->getCareer(AIIndex);
    int total = db->getNumCharBolts(character);
    tCharBolt* bolt = db->getCharBolts(character);
    for (int i = 0; i < total; i++, bolt++) {
        int index = career->mpBoltsMap[bolt->BoltID];
        tBEProfileSlot* item = index >= 0 ? &career->mSlots[index] : 0;
        if (item->isEquipped()) {
            bolts[count++] = bolt;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("ai/rider", populateMdlLoadList__6cRiderPP9tCharBolti);
#ifdef SKIP_ASM
// Adds the model file of each bolt to the load list, then sorts the model files by name.
void cRider::populateMdlLoadList(tCharBolt** bolts, int count)
{
    for (int i = 0; i < count; i++, bolts++) {
        MdlTexLoader->addMdlFile((*bolts)->ModelPath);
    }
    qsort(MdlTexLoader->LoadList, MdlTexLoader->MdlLoadNum, sizeof(tRiderLoader),
          riderLoaderCmp);
}
#endif

INCLUDE_ASM("ai/rider", populateTexLoadList__6cRiderPP9tCharBolti);
#ifdef SKIP_ASM
// Adds the texture file of each bolt to the load list, then sorts the texture files by name. A cheat character
// uses the bolts' own textures; otherwise the bolt interface builds the path for the rider's profile.
void cRider::populateTexLoadList(tCharBolt** bolts, int count)
{
    cBEBoltInterface* equipment =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    int character = cBEBoltInterface::getCharacterID(AIIndex);

    if (cBELibrary::getCheatCharacterID(AIIndex)) {
        for (int i = 0; i < count; i++) {
            MdlTexLoader->addTexFile(bolts[i]->TexturePath);
        }
    } else {
        int profile = cBEBoltInterface::getProfileIndex(AIIndex);
        for (int i = 0; i < count; i++) {
            char path[256];
            if (equipment->getBoltModelName(profile, character, bolts[i], path)) {
                MdlTexLoader->addTexFile(path);
            }
        }
    }
    qsort(&MdlTexLoader->LoadList[MdlTexLoader->MdlLoadNum], MdlTexLoader->TexLoadNum, sizeof(tRiderLoader),
          riderLoaderCmp);
}
#endif

INCLUDE_ASM("ai/rider", isSafeToDelete__6cRider);
#ifdef SKIP_ASM
// True once the frames that may still draw the rider are over.
bool cRider::isSafeToDelete()
{
    if (SafeRenderTick != -1) {
        return SafeRenderTick < cGraphicsMan::TheGraphicsMan->getCurrentFrameCount();
    }
    return false;
}
#endif

INCLUDE_ASM("ai/rider", parsePartsFromBuf__6cRiderPv);
#ifdef SKIP_ASM
// Adds the model parts of the rider's bolt-ons, at each LOD that names one, from the MDF archive in buf.
void cRider::parsePartsFromBuf(void* pData)
{
    cMdfArchive archive;
    archive.attachArchive(pData);

    tCharBolt* bolts[50];
    int count = getEquippedBolts(bolts);
    for (int i = 0; i < count; i++) {
        tCharBolt* bolt = bolts[i];
        for (int lod = 0; lod < 4; lod++) {
            const char* name = bolt->ModelNames[lod];
            if (name) {
                tMdfModelHeader* part = archive.getModelPart(name);
                if (part) {
                    AnimModel->addModelPartLOD(lod, part, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", initOnce__6cRiderb);
#ifdef SKIP_ASM
// Starts loading the rider; unless asynchronous, waits until the load is complete (LoadingState 7).
void cRider::initOnce(bool LoadAsync)
{
    if (LoadAsync) {
        loadRider();
    } else {
        while (LoadingState != RIDER_LOADED) {
            loadRider();
            THREAD_yieldticks(1);
        }
    }
}
#endif

INCLUDE_RODATA("ai/rider", D_004578A8);

INCLUDE_RODATA("ai/rider", D_004578C8);

INCLUDE_RODATA("ai/rider", D_004578E0);

INCLUDE_RODATA("ai/rider", D_004578F0);

INCLUDE_RODATA("ai/rider", D_00457908);

INCLUDE_RODATA("ai/rider", D_00457920);

INCLUDE_RODATA("ai/rider", D_00457938);

INCLUDE_RODATA("ai/rider", D_00457950);

INCLUDE_RODATA("ai/rider", D_00457960);

INCLUDE_RODATA("ai/rider", D_00457970);

INCLUDE_RODATA("ai/rider", D_00457980);

INCLUDE_RODATA("ai/rider", D_00457990);

INCLUDE_RODATA("ai/rider", D_004579A0);

INCLUDE_RODATA("ai/rider", D_004579B0);

INCLUDE_RODATA("ai/rider", D_004579C0);

INCLUDE_RODATA("ai/rider", D_004579D0);

INCLUDE_RODATA("ai/rider", D_004579E0);

INCLUDE_RODATA("ai/rider", D_004579F0);

INCLUDE_RODATA("ai/rider", D_00457A00);

INCLUDE_RODATA("ai/rider", D_00457A10);

INCLUDE_RODATA("ai/rider", D_00457A20);

INCLUDE_RODATA("ai/rider", D_00457A30);

INCLUDE_RODATA("ai/rider", D_00457A40);

INCLUDE_RODATA("ai/rider", D_00457A50);

INCLUDE_RODATA("ai/rider", D_00457A60);

INCLUDE_RODATA("ai/rider", D_00457A70);

INCLUDE_RODATA("ai/rider", D_00457A80);

INCLUDE_RODATA("ai/rider", D_00457A90);

INCLUDE_RODATA("ai/rider", D_00457B38);

INCLUDE_RODATA("ai/rider", D_00457BC8);

INCLUDE_RODATA("ai/rider", D_00457BF0);

INCLUDE_RODATA("ai/rider", D_00457C00);

INCLUDE_RODATA("ai/rider", D_00457C10);

INCLUDE_RODATA("ai/rider", D_00457C20);

INCLUDE_ASM("ai/rider", loadRider__6cRider);
#ifdef SKIP_ASM
extern const char D_00457980[]; // allocation names and bone names (rodata above)
extern const char D_00457990[];
extern const char D_004579A0[];
extern const char D_004579B0[];
extern const char D_004579C0[];
extern const char D_004579D0[];
extern const char D_004579E0[];
extern const char D_004579F0[];
extern const char D_00457A00[];
extern const char D_00457A10[];
extern const char D_00457A20[];
extern const char D_00457A30[];
extern const char D_00457A40[];
extern const char D_00457A50[];
extern const char D_00457A60[];
extern const char D_00457A70[];
extern const char D_00457A80[];
extern const char D_00457A90[];
extern const char D_00457B38[];
extern const char D_00457BC8[];
extern const char D_00457BF0[];
extern const char D_00457C00[];
extern const char D_00457C10[];
extern const char D_00457C20[];
extern char D_004A1080[]; // "hips"
extern char D_004A1088[]; // "head"
extern char D_004A1090[]; // "morph"

// Whether a file's load has finished; takes its data and closes the load if so (PSP tRiderLoadList::updateDone).
static inline bool isLoadDone(tRiderLoader* loader)
{
    if (!ASYNCFILE_getstatus(loader->FileOp)) {
        return false;
    }
    int size;
    ASYNCFILE_release(loader->FileOp, &loader->DataPtr, &size);
    loader->FileOp = -1;
    return true;
}

// The inverse rotation, copied then negated (the PS2 build's form of PSP tquat::invert here).
static inline tquat invertRotation(const tquat& q)
{
    tquat result;
    result.Vector.W = q.Vector.W;
    result.Vector.X = q.Vector.X;
    result.Vector.Y = q.Vector.Y;
    result.Vector.Z = q.Vector.Z;
    result.Vector.X = -result.Vector.X;
    result.Vector.Y = -result.Vector.Y;
    result.Vector.Z = -result.Vector.Z;
    return result;
}

// The inverse pose (PSP tPose::invert) with the rotation from invertRotation.
static inline tPose invertPose(const tPose& pose)
{
    tPose result;
    result.Q = invertRotation(static_cast<const tquat&>(pose.Q));
    result.P = -static_cast<const tquat&>(result.Q).xform(pose.P - t4Vector::Origin) + t4Vector::Origin;
    return result;
}

// Loads the rider a step at a time (PSP name; LoadingState is the PSP eLoadState): creates the air predictor and
// model, queues the model and texture files of the character and its bolt-ons, streams and unpacks them, adds
// the textures and compiles the model, frees the files, then finds the bones, sets the graft masks, scale and
// shadow bones, poses the rider to take the board-relative feet and look references, and builds the sphere tree.
void cRider::loadRider()
{
    switch (LoadingState) {
    case RIDER_LOAD_INIT:
        AirPredictor = new (D_00457980, 0, 0) cAirPredictor;
        AnimModel = new (D_00457990, 0, 0) cAnimModel;
        AttachedEmitterFX->setAnimModel(AnimModel);
        LoadingState = RIDER_PREPARE_FILELIST;
    case RIDER_PREPARE_FILELIST: {
        tCharBolt* bolts[80];
        int count = getEquippedBolts(bolts);
        AnimModel->init(count + 1, 1);
        MdlTexLoader = new (D_004579A0, 0x100, 0) tRiderLoadList;
        populateMdlLoadList(bolts, count);
        populateTexLoadList(bolts, count);
        LoadingState = RIDER_LOAD_FILES;
    }
    case RIDER_LOAD_FILES: {
        tRiderLoadList* list = MdlTexLoader;
        int pending = 0;
        int total = list->MdlLoadNum + list->TexLoadNum;
        // A walked pointer: retail adds 0x104 to it for each ASYNCFILE_release (problematic_functions.md).
        tRiderLoader* loader = list->LoadList;
        for (int i = 0; i < total; i++, loader++) {
            bool loaded = false;
            if (loader->FileOp < 0 && loader->DataPtr) {
                loaded = true;
            }
            if (loaded || loader->FileOp < 0) {
                continue;
            }
            if (!isLoadDone(loader)) {
                pending++;
                continue;
            }
            if (i < list->MdlLoadNum) {
                parsePartsFromBuf(loader->DataPtr);
            } else {
                int size = unpacksizez(loader->DataPtr);
                if (size > 0) {
                    void* buf = MEM_alloc(loader->FileName, size, 0x100);
                    unpack(loader->DataPtr, buf);
                    MEM_free(loader->DataPtr);
                    loader->DataPtr = buf;
                }
            }
        }
        for (int j = 0; j < total && pending < 10; j++) {
            tRiderLoader* loader = &list->LoadList[j];
            bool loaded = false;
            if (loader->FileOp < 0 && loader->DataPtr) {
                loaded = true;
            }
            if (loaded || loader->FileOp >= 0) {
                continue;
            }
            loader->FileOp = ASYNCFILE_load(loader->FileName, 0x100);
            pending++;
        }
        if (!pending) {
            LoadingState = RIDER_ADD_TEXTURES;
        }
        break;
    }
    case RIDER_ADD_TEXTURES: {
        tRiderLoadList* list = MdlTexLoader;
        cAnimModel* model = AnimModel;
        int end = list->TexLoadNum + list->MdlLoadNum;
        for (int i = list->MdlLoadNum; i < end; i++) {
            model->addTextureFile(list->LoadList[i].DataPtr);
        }
        LoadingState = RIDER_COMPILE;
    }
    case RIDER_COMPILE:
        mBoarderShadow->LockShadowTexture();
        AnimModel->compile(false);
        LoadingState = RIDER_CLEANUP;
    case RIDER_CLEANUP: {
        tRiderLoadList* list = MdlTexLoader;
        if (list) {
            int end = list->TexLoadNum + list->MdlLoadNum;
            for (int i = list->MdlLoadNum; i < end; i++) {
                MEM_free(list->LoadList[i].DataPtr);
            }
            delete list;
        }
        MdlTexLoader = 0;
        LoadingState = RIDER_INIT_AFTER_LOAD;
        break;
    }
    case RIDER_INIT_AFTER_LOAD: {
        AnimModel->disablePart(5, -1);
        AnimModel->disablePart(6, -1);
        AnimModel->disablePart(8, -1);
        AnimModel->disablePart(9, -1);
        AnimModel->disablePart(11, -1);
        AnimModel->addAnimMinPart(0);
        AnimModel->addAnimMinPart(1);
        RiderAnim = new (D_004579B0, 0, 0) cRiderAnim;
        RiderAnim->linkToRider(this);
        BoardRootSkelIndex = AnimModel->getBoneSkelIndex(1, D_004579C0);
        BoardChildSkelIndex = AnimModel->getBoneSkelIndex(1, D_004579D0);
        HipSkelIndex = AnimModel->getBoneSkelIndex(0, D_004A1080);
        HeadSkelIndex = AnimModel->getBoneSkelIndex(0, D_004A1088);
        MidSpineSkelIndex = AnimModel->getBoneSkelIndex(0, D_004579E0);
        LHandSkelIndex = AnimModel->getBoneSkelIndex(0, D_004579F0);
        LForearmSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A00);
        RHandSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A10);
        RForearmSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A20);
        RightLeg.ThighSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A30);
        RightLeg.CalfSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A40);
        RightLeg.FootSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A50);
        LeftLeg.ThighSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A60);
        LeftLeg.CalfSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A70);
        LeftLeg.FootSkelIndex = AnimModel->getBoneSkelIndex(0, D_00457A80);
        GraftFromLowerSpine = AnimModel->getGraftMask(0, D_00457A90);
        ReactionGraftingMask = AnimModel->getGraftMask(0, D_00457B38);
        GraftFromClavicles = AnimModel->getGraftMask(0, D_00457BC8);
        unsigned long morph = AnimModel->getGraftMask(7, D_004A1090);
        GraftFromLowerSpine |= morph;
        ReactionGraftingMask |= morph;
        switch (cBELibrary::getCharacterID(AIIndex)) {
        case 0:
            mAnimFilter = 1;
            break;
        case 1:
            mAnimFilter = 4;
            break;
        case 2:
            mAnimFilter = 0x20;
            break;
        case 3:
            mAnimFilter = 2;
            break;
        case 4:
            mAnimFilter = 8;
            break;
        case 5:
            mAnimFilter = 0x100;
            break;
        case 6:
            mAnimFilter = 0x200;
            break;
        case 7:
            mAnimFilter = 0x80;
            break;
        case 8:
            mAnimFilter = 0x10;
            break;
        case 9:
            mAnimFilter = 0x40;
            break;
        default:
            mAnimFilter = 0xFFFFFFFF;
            break;
        }
        float scale =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character))->getScale(AIIndex);
        AnimModel->setScale(scale, scale);
        mBoarderShadow->InitBones(HeadSkelIndex, LHandSkelIndex, RHandSkelIndex, LeftLeg.FootSkelIndex,
                                  RightLeg.FootSkelIndex, HipSkelIndex);
        RiderAnim->play(kAID_CruiseFwd, false, -1.0f);
        RiderAnim->setupAnimation(false);
        // Pose the rider in the identity root pose to take the feet relative to the board and the look
        // references, riding forwards and then (turned round and flipped) fakie.
        tPose poses[2];
        poses[0] = tPose::Identity;
        poses[1] = tPose::Identity;
        bool active = false;
        AnimModel->transform(poses);
        tPose rightFoot = AnimModel->getSkelPose()[RightLeg.FootSkelIndex];
        tPose leftFoot = AnimModel->getSkelPose()[LeftLeg.FootSkelIndex];
        tPose board = invertPose(AnimModel->getSkelPose()[BoardChildSkelIndex]);
        {
            tRelAnimRef& head = HeadRelAnim;
            RightLeg.BoardRelativePose = board * rightFoot;
            LeftLeg.BoardRelativePose = board * leftFoot;
            head.RefQ = invertRotation(static_cast<const tquat&>(AnimModel->getSkelPose()[HeadSkelIndex].Q));
            TorsoRelAnim.RefQ =
                invertRotation(static_cast<const tquat&>(AnimModel->getSkelPose()[MidSpineSkelIndex].Q));
            LegsRelAnim.RefQ = invertRotation(static_cast<const tquat&>(AnimModel->getSkelPose()[HipSkelIndex].Q));
            RiderAnim->reset();
            RiderAnim->setHeadingOffset(3.14159265f);
            RiderAnim->setIsFlipped(true);
            RiderAnim->play(kAID_CruiseFwd, false, -1.0f);
            RiderAnim->setupAnimation(false);
            AnimModel->transform(poses);
            head.FakieRefQ = invertRotation(static_cast<const tquat&>(AnimModel->getSkelPose()[HeadSkelIndex].Q));
            TorsoRelAnim.FakieRefQ =
                invertRotation(static_cast<const tquat&>(AnimModel->getSkelPose()[MidSpineSkelIndex].Q));
            LegsRelAnim.FakieRefQ = invertRotation(static_cast<const tquat&>(AnimModel->getSkelPose()[HipSkelIndex].Q));
            if (AnimModel->isPartEnabled(15, 0) || AnimModel->isPartEnabled(16, 0) ||
                AnimModel->isPartEnabled(17, 0) || AnimModel->isPartEnabled(19, 0) ||
                AnimModel->isPartEnabled(20, 0) || AnimModel->isPartEnabled(21, 0) ||
                AnimModel->isPartEnabled(22, 0) || AnimModel->isPartEnabled(23, 0) ||
                AnimModel->isPartEnabled(24, 0) || AnimModel->isPartEnabled(25, 0) ||
                AnimModel->isPartEnabled(26, 0) || AnimModel->isPartEnabled(27, 0) ||
                AnimModel->isPartEnabled(28, 0) || AnimModel->isPartEnabled(29, 0)) {
                active = true;
            }
            head.IsActive = active;
            TorsoRelAnim.IsActive = AnimModel->isPartEnabled(30, 0) || AnimModel->isPartEnabled(31, 0) ||
                                    AnimModel->isPartEnabled(32, 0) || AnimModel->isPartEnabled(34, 0);
            LegsRelAnim.IsActive = AnimModel->isPartEnabled(36, 0) || AnimModel->isPartEnabled(38, 0) ||
                                   AnimModel->isPartEnabled(39, 0) || AnimModel->isPartEnabled(42, 0);
        }
        updateBoundBox(0);
        OverlapList->geteverything(BoundBox);
        updateActiveLights();
        int bones[10];
        float radii[10];
        bones[0] = AnimModel->getBoneSkelIndex(0, D_00457BF0);
        radii[0] = 25.0f;
        bones[1] = AnimModel->getBoneSkelIndex(0, D_004A1088);
        radii[1] = 20.0f;
        bones[2] = AnimModel->getBoneSkelIndex(0, D_00457C00);
        radii[2] = 15.0f;
        bones[3] = AnimModel->getBoneSkelIndex(0, D_00457A00);
        radii[3] = 15.0f;
        bones[4] = AnimModel->getBoneSkelIndex(0, D_00457C10);
        radii[4] = 15.0f;
        bones[5] = AnimModel->getBoneSkelIndex(0, D_00457A20);
        radii[5] = 15.0f;
        bones[6] = AnimModel->getBoneSkelIndex(0, D_00457A60);
        radii[6] = 25.0f;
        bones[7] = AnimModel->getBoneSkelIndex(0, D_00457A70);
        radii[7] = 20.0f;
        bones[8] = AnimModel->getBoneSkelIndex(0, D_00457A30);
        radii[8] = 25.0f;
        bones[9] = AnimModel->getBoneSkelIndex(0, D_00457A40);
        radii[9] = 20.0f;
        SphereTree = new (D_00457C20, 0, 0) cRiderSphereTree;
        SphereTree->Init(AnimModel->getSkelPose(), 10, bones, radii, bones[0], scale * 92.0f);
        LoadingState = RIDER_LOADED;
        initAlways();
        break;
    }
    case RIDER_LOADED:
        break;
    }
}
#endif

INCLUDE_ASM("ai/rider", initAlways__6cRider);
#ifdef SKIP_ASM
// Resets a loaded rider for a new run and puts it at its start: at the drop-off point and already in the air
// for a first world-circuit run on the backcountry location, on a start point for the free-riding game modes,
// else in the start gate.
void cRider::initAlways()
{
    if (LoadingState != RIDER_LOADED) {
        return;
    }
    RiderHandler->MotionState = MS_Static;
    RiderHandler->ControlState = CS_Void;
    LoCheckOffset = 0.0f;
    HiCheckOffset = 0.0f;
    CheckID = -1;
    RiderMetrix->reset();
    RiderAnim->reset();
    IsGoofyStance =
        static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character))->getIsGoofyFoot(AIIndex);
    initPath(true);
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->isFirstTimeWC(AIIndex) &&
        newRace->getGamePath() == kGAMEPATH_WORLDCIRCUIT && newRace->getLocation()->locationID == kLOCATION_ABC1 && newRace->getGameMode() == kGAMEMODE_FREERIDE) {
        putAtDropOffBC();
        setMotionState(MS_Air);
        setControlState(CS_NaturalAir);
        RiderMetrix->evTakeoff(false, false);
    } else if (newRace->getGameMode() == kGAMEMODE_FREERIDE || newRace->getGameMode() == kGAMEMODE_TIMECHALLENGE || newRace->getGameMode() == kGAMEMODE_PNTSCHALLENGE) {
        switch (newRace->getLocation()->locationID) {
        case kLOCATION_HUB_A:
        case kLOCATION_HUB_B:
        case kLOCATION_HUB_C:
        case kLOCATION_HUB_D:
        case kLOCATION_HUB_E:
            putAtStartpoint(0, kPATH_START_Session);
            cleanupAfterPutAt(false);
            break;
        case kLOCATION_ABC1:
        case kLOCATION_DBC2:
        case kLOCATION_EBC3:
            putAtStartpoint(AIIndex, kPATH_START_Default);
            cleanupAfterPutAt(false);
            break;
        default:
            putAtStartpoint(1, kPATH_START_Session);
            cleanupAfterPutAt(false);
            break;
        }
    } else {
        setMotionState(MS_Static);
        setControlState(CS_Gate);
    }
    if (newRace->getGamePath() != kGAMEPATH_WORLDCIRCUIT) {
        initBoost();
    }
    PostFinishSec = -1.0f;
    InTunnel = false;
    UberStateSec = 0.0f;
    UberState = eUS_None;
    DidNotFinish = false;
    StartTick = SSXApp->getGame()->getAI()->AITick;
    FinishTick = 0;
    PenaltyTick = 0;
    NumPathEventsCur = 0;
    SpeedBoostSec = 0.0f;
    TrickBoostSec = 0.0f;
    ConsecutiveAirFrames = 0;
    vibrationReset();
    RiderHandler->resetRiderFX();
    VerticalJump = 0.0f;
    DidPop = false;
    RidingFlexRail = false;
    PissedOff = false;
    LastPunchTick = 0;
    PissedAIIndex = -1;
    ShouldCelebrateAtFinish = 1;
    cancelRiderTransitions();
    DangerLevel = 0;
}
#endif

INCLUDE_ASM("ai/rider", isLoaded__6cRider);
#ifdef SKIP_ASM
bool cRider::isLoaded()
{
    // The PSP build tests the same state twice, so this is how the source read.
    if (LoadingState == RIDER_LOADED) {
        return true;
    }
    return LoadingState == RIDER_LOADED;
}
#endif

INCLUDE_ASM("ai/rider", putAt__6cRiderRC8t4VectorT1f9tAIAnimID);
#ifdef SKIP_ASM
// Flags rider aiIndex's 0x18-byte record at gRadarRiderInfo. Unnamed; see docs/unnamed_symbols.md.
void resetRadarRider(int aiIndex); // descriptive name

static const float kPutAtLineBot = -7000.0f;
static const float kPutAtLineTop = 200.0f;
static const float kPutAtIdealParam = (7000.0f + 50.0f) / (7000.0f + 200.0f);

// Places the rider at pos (height above the ground under it, or exactly at pos when height is negative) facing
// desFront, and resets its motion values and animation.
void cRider::putAt(const t4Vector& pos, const t4Vector& desFront, float height, tAIAnimID initAnim)
{
    LineHint->Clear();
    WallHint->Clear();

    t4Vector ipos = pos;
    t4Vector inorm = t4Vector::ZAxis;
    float heading = EA::Math::fATan2(desFront.Vector.Y, desFront.Vector.X);
    IntersectRIDList[0] = tResourceID::Invalid();

    if (height >= 0.0f) {
        t4Vector p0 = pos + kPutAtLineBot * t4Vector::ZAxis;
        t4Vector p1 = pos + kPutAtLineTop * t4Vector::ZAxis;
        tIntersectInfo ti;
        cWorldLine w(p0, p1, kPutAtIdealParam, kIntPrecision_High);
        float param = SSXApp->getGame()->getNash()->terrainIntersect(w, ti, 0);
        if (param >= 0.0f) {
            ipos = ti.Ipos;
            inorm = ti.Inorm;
        }
        ipos += height * t4Vector::ZAxis;
    }

    Orientation.P = ipos;
    {
        // The heading rotation about z (the PSP calls tquat::setrotation; this unrolled form, w first, is what
        // gives retail's register and store order).
        float s, c;
        EA::Math::fSinCos((heading - EA::Math::kPi / 2.0f) * 0.5f, s, c);
        const t4Vector& axis = t4Vector::ZAxis;
        tQuaternion q;
        q.Vector.W = c;
        q.Vector.Y = s * axis.Vector.Y;
        q.Vector.X = s * axis.Vector.X;
        q.Vector.Z = s * axis.Vector.Z;
        Orientation.Q = q;
    }
    UseBoardOrientation = false;

    t4Vector axis = t4Vector::ZAxis % inorm;
    float sinangle = ~axis;
    if (sinangle > 0.001f) {
        axis /= sinangle;
        float angle = EA::Math::fASin(sinangle <? 1.0f);
        tquat rot;
        rot.setrotation(axis, angle);
        Orientation.Q = rot * Orientation.Q;
    }
    updateOrientationImplicit();

    GroundNormal = inorm;
    GroundVelocity = t4Vector::Zero;
    SlipDir = !(getFront() - (getFront() * GroundNormal) * GroundNormal);
    DigDir = GroundNormal % SlipDir;
    Velocity = t4Vector::Zero;
    SurfaceType = eST_Default;
    SnowOffset = 0.0f;
    SurfacePos = Orientation.P;
    LastImpactNormal = t4Vector::Zero;
    NormalDivergence = 0.0f;
    AirBounceyFactor = 0.0f;
    Lean.Set(0.0f);
    AnimLean.Set(0.0f);
    TiltBwd.Set(0.0f);
    Brake.Set(0.0f);
    Crouch.Set(0.0f);
    RailBalance.Set(0.0f);
    AnimRailBalance.Set(0.0f);
    HandplantBalance.Set(0.0f);
    HandplantTilt.Set(0.0f);
    RailBoardTolScale.Set(1.0f);
    BoardPressInto.Set(0.0f);
    BoardPressBal.Set(0.0f);
    BoardPressPivot.Set(0.0f);
    AirAdjRotFB.Set(0.0f);
    AirAdjRotLR.Set(0.0f);
    PrewindSpin.Set(0.0f);
    PrewindFlip.Set(0.0f);
    BoardAlign.Set(0.0f);
    KneeOffset.Set(0.0f);
    SpinAngVel = 0.0f;
    FlipAngVel = 0.0f;
    BoostWarp = 0.0f;
    TimeWarp = 1.0f;
    LegIK = 1.0f;
    ChatterMag = 0.0f;
    RailslideMode = kRSM_None;
    HandplantMode = kHM_None;
    PressMode = kPM_None;
    PunchVect = t4Vector::Zero;
    PunchStrength = 0.0f;
    ReactionEventType = kREACT_None;
    ReactionEventTick = -1;
    ProximityActionDelay = 0.0f;
    IsRidingFakie = IsGoofyStance;

    RiderAnim->reset();
    RiderAnim->setIsFlipped(IsRidingFakie);
    RiderAnim->setHeadingOffset(IsRidingFakie ? EA::Math::kPi : 0.0f);
    RiderAnim->play(initAnim, false, -1.0f);
    RiderAnim->setupAnimation(false);
    updateAnimation(1.0f);
    updateSkeleton();
    AnimModel->buildSkelMatrices();
    updateBoundBox(0);
    OverlapList->geteverything(BoundBox);
    updateActiveLights();
    resetRadarRider(AIIndex);
    vibrationReset();

    if (ViewIndex == 0 || ViewIndex == 1) {
        cGameViewMan* viewMan = SSXApp->getGame()->getViewMan();
        if (viewMan != 0) {
            viewMan->getView(ViewIndex)->getChaseController()->snapCurrent();
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", putAtDropOffBC__6cRider);
#ifdef SKIP_ASM
// Puts the rider at its session (drop-off) start point, moved out sideways by the start gate offset, already
// moving. The speed is about 108 km/h in cm/s; no natural expression gives retail's bits.
void cRider::putAtDropOffBC()
{
    tPathStartpoint* start = gPaths.getStartpoint(kPATH_START_Session, AIIndex);
    t4Vector direction;
    direction.Vector.X = start->Dir.Vector.X;
    direction.Vector.Y = start->Dir.Vector.Y;
    direction.Vector.Z = start->Dir.Vector.Z;
    direction.Vector.W = 0.0f;
    t4Vector position;
    position.Vector.X = start->Pos.Vector.X;
    position.Vector.Y = start->Pos.Vector.Y;
    position.Vector.Z = start->Pos.Vector.Z;
    position.Vector.W = 1.0f;
    position += direction * getStartGateHorizOffset();
    putAt(position, direction, cfm_sav::AI_PathFollowing_kFirstTimeWCDropHeight, kAID_AirCycle);
}
#endif

INCLUDE_ASM("ai/rider", putAtStartpoint__6cRideri14tPathStartType);
#ifdef SKIP_ASM
// Puts the rider on a path start point, facing along it, and resets its state.
void cRider::putAtStartpoint(int StartpointID, tPathStartType StartpointType)
{
    tPathStartpoint* start = gPaths.getStartpoint(StartpointType, StartpointID);
    t4Vector position(start->Pos.Vector.X, start->Pos.Vector.Y, start->Pos.Vector.Z, 1.0f);
    t4Vector direction(start->Dir.Vector.X, start->Dir.Vector.Y, start->Dir.Vector.Z, 1.0f);
    RiderMetrix->evReset(true);
    setControlState(CS_Cruise);
    setMotionState(MS_Ground);
    putAt(position, direction, 0.0f, kAID_CruiseFwd);
}
#endif

INCLUDE_ASM("ai/rider", cleanupAfterPutAt__6cRiderb);
#ifdef SKIP_ASM
// Starts the rider moving forward at 30 km/h after a putAt and resets the world scripts; on a reset it also
// snaps the first view's camera.
void cRider::cleanupAfterPutAt(bool resetCamera)
{
    t4Vector front = Transform.getYAxis();
    RiderAnim->getCurrentAnimSequence(kSEQR_Body)->TimeScale = 0.0f;
    Velocity = front * (30.0f * (100.0f / 3.6f));
    Velocity.Vector.Z = 0.0f;
    RiderHandler->resetRiderFX();
    if (resetCamera) {
        SSXApp->Game->ViewMan->getView(0)->Controller->snap(getAIIndex());
    }
    cWScriptMan::TheWScriptMan->eventReset();
}
#endif

INCLUDE_ASM("ai/rider", rotateOrientation__6cRiderRC8t4Vectorf);
#ifdef SKIP_ASM
// Turns the rider angle radians about axis.
void cRider::rotateOrientation(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    EA::Math::fSinCos(angle * 0.5f, sine, cosine);
    Orientation.Q = tQuaternion(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z) * Orientation.Q;
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/rider", updateOrientationImplicit__6cRider);
#ifdef SKIP_ASM
// Renormalises the rotation and rebuilds the transform from the orientation.
void cRider::updateOrientationImplicit()
{
    reinterpret_cast<tquat&>(Orientation.Q).normalize();
    Orientation.matrix(Transform);
}
#endif

INCLUDE_ASM("ai/rider", updateBoundBox__6cRiderP8t4Vector);
#ifdef SKIP_ASM
// Rebuilds BoundBox around the eight corners of a 300 x 200 x 300 box about the position (the rider's own by
// default), aligned to the rider's axes, and centres BoundSphere there.
void cRider::updateBoundBox(t4Vector* pRiderPos)
{
    t4Vector up = getUp();
    t4Vector side = Transform.getXAxis(); // the inline getSide (cRider::getSide has an out-of-line copy)
    t4Vector front = getFront();
    float length = 150.0f;
    float width = 100.0f;
    if (!pRiderPos) {
        pRiderPos = &Orientation.P;
    }

    BoundBox.MinPoint = BoundBox.MaxPoint = *pRiderPos;
    BoundBox.add(*pRiderPos + front * length + side * width + up * 250.0f);
    BoundBox.add(*pRiderPos + front * length + side * width - up * 50.0f);
    BoundBox.add(*pRiderPos + front * length - side * width + up * 250.0f);
    BoundBox.add(*pRiderPos + front * length - side * width - up * 50.0f);
    BoundBox.add(*pRiderPos - front * length + side * width + up * 250.0f);
    BoundBox.add(*pRiderPos - front * length + side * width - up * 50.0f);
    BoundBox.add(*pRiderPos - front * length - side * width + up * 250.0f);
    BoundBox.add(*pRiderPos - front * length - side * width - up * 50.0f);

    BoundSphere = *pRiderPos;
    BoundSphere.Vector.W = 250.0f;
}
#endif

INCLUDE_ASM("ai/rider", updateAnimation__6cRiderf);
#ifdef SKIP_ASM
void cRider::updateAnimation(float timescale)
{
    RiderAnim->updateAnimation(timescale, mUpdateMinAnimOnly);
    RiderAnim->expireAnimation();
}
#endif

INCLUDE_ASM("ai/rider", updateSkeleton__6cRider);
#ifdef SKIP_ASM
// Poses the skeleton: the rider (spun and leaned), the knee offset, the board (its own orientation when set,
// aligned to the ground and shaken by chatter), then leg IK to the board, and the rider root matrix.
void cRider::updateSkeleton()
{
    tPose pose = Orientation;
    if (getControlState() == CS_Spin) {
        RiderHandler->applyFlipSpinAngle(pose);
    }
    doLeanPoseAdjust(pose);
    tPose poses[2];
    poses[1] = pose;
    poses[0] = pose;
    if (getControlState() != CS_Void && KneeOffset.Value != 0.0f) {
        poses[0].translate(t4Vector::ZAxis * KneeOffset.Value);
    }
    if (UseBoardOrientation) {
        AnimModel->BoneOffset[BoardRootSkelIndex] = t4Vector::Origin;
        static_cast<t4Vector*>(AnimModel->BoneQuaternion)[BoardRootSkelIndex] = tquat::Identity;
        AnimModel->BoneOffset[BoardChildSkelIndex] = t4Vector::Origin;
        static_cast<t4Vector*>(AnimModel->BoneQuaternion)[BoardChildSkelIndex] = tquat::Identity;
        poses[1] = BoardOrientation;
    }
    AnimModel->transform(poses);
    if (BoardAlign.Value != 0.0f) {
        tPose* board = &AnimModel->getSkelPose()[BoardRootSkelIndex];
        t4Vector boardSide = static_cast<const tquat&>(board->Q).getXAxis();
        t4Vector axis = DampGroundNormal % boardSide;
        float sine = ~axis;
        if (sine > 1e-8f) {
            axis /= sine;
            sine = sine <? 1.0f; // min.s: EA::Math::fMin schedules differently
            tquat turn;
            if (DampGroundNormal * boardSide < 0.0f) {
                tquat q;
                q.setAxisAngle(axis, (EA::Math::fASin(sine) - EA::Math::kPi / 2.0f) * BoardAlign.Value);
                turn = q;
            } else {
                tquat q;
                q.setAxisAngle(axis, (EA::Math::kPi / 2.0f - EA::Math::fASin(sine)) * BoardAlign.Value);
                turn = q;
            }
            board->Q = turn * board->Q;
        }
        if (ChatterMag > 0.0f) {
            board->P += GroundNormal * ChatterMag * BoardAlign.Value;
        }
        tPose child;
        child.P = AnimModel->getBoneOffset(BoardChildSkelIndex);
        child.Q = AnimModel->getBoneQuaternion(BoardChildSkelIndex);
        tPose* skel = &AnimModel->getSkelPose()[BoardChildSkelIndex];
        *skel = *board * child;
    }
    if (getControlState() != CS_Void && LegIK != 0.0f) {
        tPose* boardChild = &AnimModel->getSkelPose()[BoardChildSkelIndex];
        doLegIK(RightLeg, *boardChild * RightLeg.BoardRelativePose, LegIK);
        doLegIK(LeftLeg, *boardChild * LeftLeg.BoardRelativePose, LegIK);
    }
    pose.matrix(RiderRoot);
    updateCollideInfo();
}
#endif

INCLUDE_ASM("ai/rider", doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef);
#ifdef SKIP_ASM
// Two-bone leg IK: blends the foot toward target, bends the knee so the thigh and calf span the hip to foot
// distance, turns the thigh so the leg reaches the foot, then rebuilds the calf pose. The PSP build's asserts
// on the quaternions' w are compiled out.
void cRider::doLegIK(tLegInfo& leg, const tPose& targetFootPose, float frac)
{
    tPose* foot = &AnimModel->getSkelPose()[leg.FootSkelIndex];
    if (frac == 1.0f) {
        *foot = targetFootPose;
    } else {
        foot->P = foot->P + (targetFootPose.P - foot->P) * frac;
        foot->Q = static_cast<const tquat&>(foot->Q).slerp(frac, static_cast<const tquat&>(targetFootPose.Q));
    }
    tPose* poses = AnimModel->getSkelPose();
    float thighLength = AnimModel->getBoneOffset(leg.CalfSkelIndex).Vector.X;
    tPose* calf = &poses[leg.CalfSkelIndex];
    float calfLength = AnimModel->getBoneOffset(leg.FootSkelIndex).Vector.X;
    tPose* thigh = &poses[leg.ThighSkelIndex];
    t4Vector toFoot = foot->P - thigh->P;
    float cosKnee = ((toFoot * toFoot - thighLength * thighLength - calfLength * calfLength) * 0.5f) /
                    (thighLength * calfLength);
    float kneeAngle = EA::Math::fASin(bracket(-1.0f, cosKnee, 1.0f)) - EA::Math::kPi / 2.0f;
    tPose knee;
    knee.P = t4Vector(thighLength, 0.0f, 0.0f, 1.0f);
    static_cast<tquat&>(knee.Q).setrotation(t4Vector::ZAxis, kneeAngle);
    // The calf's end in the bent knee's frame.
    tPose kneeWorld = *thigh * knee;
    t4Vector toKneeFoot = kneeWorld.xform(t4Vector(calfLength, 0.0f, 0.0f, 1.0f)) - thigh->P;
    t4Vector axis = !toKneeFoot % !toFoot;
    float sine = ~axis;
    if (sine > 0.00001f) {
        axis /= sine;
        tquat turn;
        turn.setrotation(axis, EA::Math::fASin(sine));
        thigh->Q = turn * thigh->Q;
    }
    *calf = *thigh * knee;
}
#endif

INCLUDE_ASM("ai/rider", doLeanPoseAdjust__6cRiderR5tPose);
#ifdef SKIP_ASM
// Tilts and leans the root pose about the board's root bone, tips it for a handplant, and shifts it sideways
// into the lean.
void cRider::doLeanPoseAdjust(tPose& root)
{
    float tiltFactor = EA::Math::fAbs(TiltBwd.Value) - EA::Math::fAbs(Brake.Value) * 2.0f;
    if (tiltFactor < 0.0f) {
        tiltFactor = 0.0f;
    } else if (TiltBwd.Value < 0.0f) {
        tiltFactor = -tiltFactor;
    }
    float leanFactor = EA::Math::fAbs(Lean.Value) - EA::Math::fAbs(Brake.Value) * 2.0f;
    if (leanFactor < 0.0f) {
        leanFactor = 0.0f;
    } else if (Lean.Value < 0.0f) {
        leanFactor = -leanFactor;
    }
    if (leanFactor != 0.0f || tiltFactor != 0.0f) {
        float kMaxLeanAngle = deg2rad(45.0f);
        float kMaxTiltAngle = deg2rad(30.0f);
        t4Vector center = AnimModel->getBoneOffset(BoardRootSkelIndex) - t4Vector::Origin;
        root.translate(center);
        root.rotate(t4Vector::XAxis, kMaxTiltAngle * tiltFactor);
        root.rotate(t4Vector::YAxis, kMaxLeanAngle * leanFactor);
        root.translate(-center);
    }
    if (HandplantTilt.Value != 0.0f) {
        float kMaxTiltAngle = deg2rad(45.0f);
        root.rotate(t4Vector::XAxis, kMaxTiltAngle * HandplantTilt.Value);
    }
    root.P += (AnimModel->getLengthScale() * (45.0f * Lean.Value)) * DigDir;
}
#endif

INCLUDE_ASM("ai/rider", setMotionState__6cRider12eMotionState);
#ifdef SKIP_ASM
void cRider::setMotionState(eMotionState mstate)
{
    RiderHandler->_setMotionState(mstate);
}
#endif

INCLUDE_ASM("ai/rider", getMotionState__C6cRider);
#ifdef SKIP_ASM
eMotionState cRider::getMotionState() const
{
    return RiderHandler->_getMotionState();
}
#endif

INCLUDE_ASM("ai/rider", getMotionStateName__C6cRider);
#ifdef SKIP_ASM
const char* cRider::getMotionStateName() const
{
    return RiderHandler->_getMotionStateName();
}
#endif

INCLUDE_ASM("ai/rider", setControlState__6cRider13eControlState);
#ifdef SKIP_ASM
void cRider::setControlState(eControlState cstate)
{
    RiderHandler->_setControlState(cstate);
}
#endif

INCLUDE_ASM("ai/rider", getControlState__C6cRider);
#ifdef SKIP_ASM
eControlState cRider::getControlState() const
{
    return RiderHandler->_getControlState();
}
#endif

INCLUDE_ASM("ai/rider", getControlStateName__C6cRider);
#ifdef SKIP_ASM
const char* cRider::getControlStateName() const
{
    return RiderHandler->_getControlStateName();
}
#endif

INCLUDE_ASM("ai/rider", getControlCmd__6cRiderR11tControlCmd);
#ifdef SKIP_ASM
void cRider::getControlCmd(tControlCmd& cmd)
{
    RiderHandler->getControlCmd(cmd);
}
#endif

INCLUDE_ASM("ai/rider", getHipPosition__C6cRider);
#ifdef SKIP_ASM
t4Vector cRider::getHipPosition() const
{
    return AnimModel->getSkelPose()[HipSkelIndex].P;
}
#endif

INCLUDE_ASM("ai/rider", getHeadPosition__C6cRider);
#ifdef SKIP_ASM
t4Vector cRider::getHeadPosition() const
{
    return AnimModel->getSkelPose()[HeadSkelIndex].P;
}
#endif

INCLUDE_ASM("ai/rider", getMass__C6cRider);
#ifdef SKIP_ASM
// The rider's weight, scaled up by its collision toughness and by the boost warp.
float cRider::getMass() const
{
    int myMass = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character))->getWeight(AIIndex);
    float af = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
                          ->getCollisionAttrib(AIIndex, mForcedAttribLevel);
    return myMass * (af * 1.5003352f + 1.0f) * (BoostWarp * 10.0f + 1.0f);
}
#endif

INCLUDE_ASM("ai/rider", getGrabAnimSpeedScale__C6cRider);
#ifdef SKIP_ASM
// The PSP build reads the scale from a tweak variable; here it is a constant.
float cRider::getGrabAnimSpeedScale() const
{
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    return stat->getTrickAttrib(AIIndex, mForcedAttribLevel) * 0.29988325f + 1.0f;
}
#endif

INCLUDE_ASM("ai/rider", updateTimeWarp__6cRiderf);
#ifdef SKIP_ASM
// Moves TimeWarp toward the target by at most 1/1200 per call.
void cRider::updateTimeWarp(float DesiredTimeWarp)
{
    const float step = 0.00083333341f;
    if (DesiredTimeWarp + step < TimeWarp) {
        DesiredTimeWarp = TimeWarp - step;
    } else if (TimeWarp < DesiredTimeWarp - step) {
        DesiredTimeWarp = TimeWarp + step;
    }
    TimeWarp = DesiredTimeWarp;
}
#endif

INCLUDE_ASM("ai/rider", updateBoost__6cRider);
#ifdef SKIP_ASM
// Moves cur towards zero by at most rate. The PSP calls rateslide(cur, 0.0f, rate) here, but retail has no
// 0 + rate: it compares rate with cur and negates it, so the PS2 used a form without the target.
inline float rateslide(float cur, float rate)
{
    float result;
    if (rate < cur) {
        result = cur - rate;
    } else if (cur < -rate) {
        result = cur + rate;
    } else {
        result = 0.0f;
    }
    return result;
}

// Runs down the boost and uber timers and drains the boost power bar in the draining boost modes.
void cRider::updateBoost()
{
    float step = TimeWarp * (1.0f / 60.0f);
    SpeedBoostSec = rateslide(SpeedBoostSec, step);
    if (TrickBoostSec > 1.0f / 60.0f || getMotionState() != MS_Air) {
        TrickBoostSec = rateslide(TrickBoostSec, step);
    }
    isComputer(); // the result is unused
    if ((getMotionState() == MS_Air || getControlState() == CS_UberGrind) &&
        UberStateSec > 0.0f && UberStateSec <= 1.0f / 60.0f) {
        UberStateSec = 1.0f / 60.0f;
    } else if (UberStateSec > 0.0f) {
        UberStateSec = rateslide(UberStateSec, step);
        if (UberStateSec == 0.0f) {
            flagEventReaction(kREACT_UberOff, 0.0f);
        }
    }
    if (UberState == eUS_SuperUberMax) {
        BoostPowerBar = 1.0f;
        if (UberStateSec == 0.0f) {
            UberState = eUS_SuperUberCapable;
            UberStateSec = 20.0f;
        }
    } else {
        switch (mBoostMode) {
        case kBOOST_Unlimited: // kBOOST_Unlimited
            BoostPowerBar = 1.0f;
            break;
        case kBOOST_Normal:
            if (getControlState() != CS_Gate) {
                BoostPowerBar = rateslide(BoostPowerBar, step * 0.005f);
            }
            break;
        case kBOOST_ExtraLeaky:
            if (getControlState() != CS_Gate) {
                BoostPowerBar = rateslide(BoostPowerBar, step * cfm_sav::AI_BoostPowerBar_kBoostPowerBarDecayLeaky);
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", updateAnimSpeeds__6cRider);
#ifdef SKIP_ASM
// PS2 only: sets the speed of the head, torso and legs "relative 2nd" animations from the rider's speed over
// the ground, then (every sixth AI tick, staggered by AIIndex) picks each part's look animation from where the
// velocity points in that bone's frame.
void cRider::updateAnimSpeeds()
{
    t4Vector velocity = Velocity - GroundVelocity;
    float speed = ~velocity;
    float sideLimit = kph2cps(15.0f);
    float upLimit = kph2cps(32.0f);
    float timeScale = bracket(0.5f, speed / kph2cps(60.0f), 2.0f);

    if (RiderAnim->getCurrentAnimSequence(kSEQR_HeadRel2nd)) {
        RiderAnim->getCurrentAnimSequence(kSEQR_HeadRel2nd)->TimeScale = timeScale;
    }
    if (RiderAnim->getCurrentAnimSequence(kSEQR_TorsoRel2nd)) {
        RiderAnim->getCurrentAnimSequence(kSEQR_TorsoRel2nd)->TimeScale = timeScale;
    }
    if (RiderAnim->getCurrentAnimSequence(kSEQR_LegsRel2nd)) {
        RiderAnim->getCurrentAnimSequence(kSEQR_LegsRel2nd)->TimeScale = timeScale;
    }

    if (AITick() % 6 != AIIndex) {
        return;
    }

    bool stopped = speed <= kph2cps(5.0f);
    if (getControlState() == CS_Handplant) {
        stopped = false;
        velocity += t4Vector(0.0f, 0.0f, 1000.0f, 0.0f);
    }

    if (HeadRelAnim.IsActive) {
        tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_HeadRel2nd);
        tAIAnimID anim;
        if (stopped) {
            anim = static_cast<tAIAnimID>(0x19B);
        } else {
            tquat frame;
            if (IsRidingFakie) {
                frame = static_cast<const tquat&>(AnimModel->getSkelPose()[HeadSkelIndex].Q) * HeadRelAnim.FakieRefQ;
            } else {
                frame = static_cast<const tquat&>(AnimModel->getSkelPose()[HeadSkelIndex].Q) * HeadRelAnim.RefQ;
            }
            float side = velocity * frame.getXAxis();
            float up = velocity * frame.getZAxis();
            if (EA::Math::fAbs(up) > upLimit && EA::Math::fAbs(up) > EA::Math::fAbs(side)) {
                anim = static_cast<tAIAnimID>(up > 0.0f ? 0x19C : 0x19D);
            } else if (EA::Math::fAbs(side) > sideLimit) {
                anim = static_cast<tAIAnimID>(side < 0.0f ? 0x19F : 0x19E);
            } else {
                anim = static_cast<tAIAnimID>(0x1A0);
                if (velocity * frame.getYAxis() < 0.0f) {
                    anim = static_cast<tAIAnimID>(0x1A1);
                }
            }
        }
        if (anim != current) {
            RiderAnim->play(anim, false, -1.0f);
        }
    }

    if (TorsoRelAnim.IsActive) {
        tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_TorsoRel2nd);
        tAIAnimID anim;
        if (stopped) {
            anim = static_cast<tAIAnimID>(0x1A2);
        } else {
            tquat frame;
            if (IsRidingFakie) {
                frame = static_cast<const tquat&>(AnimModel->getSkelPose()[MidSpineSkelIndex].Q) * TorsoRelAnim.FakieRefQ;
            } else {
                frame = static_cast<const tquat&>(AnimModel->getSkelPose()[MidSpineSkelIndex].Q) * TorsoRelAnim.RefQ;
            }
            float side = velocity * frame.getXAxis();
            float up = velocity * frame.getZAxis();
            if (EA::Math::fAbs(up) > upLimit && EA::Math::fAbs(up) > EA::Math::fAbs(side)) {
                anim = static_cast<tAIAnimID>(up > 0.0f ? 0x1A3 : 0x1A4);
            } else if (EA::Math::fAbs(side) > sideLimit) {
                anim = static_cast<tAIAnimID>(side < 0.0f ? 0x1A6 : 0x1A5);
            } else {
                anim = static_cast<tAIAnimID>(0x1A7);
                if (velocity * frame.getYAxis() < 0.0f) {
                    anim = static_cast<tAIAnimID>(0x1A8);
                }
            }
        }
        if (anim != current) {
            RiderAnim->play(anim, false, -1.0f);
        }
    }

    if (LegsRelAnim.IsActive) {
        tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_LegsRel2nd);
        tAIAnimID anim;
        if (stopped) {
            anim = static_cast<tAIAnimID>(0x1A9);
        } else {
            tquat frame;
            if (IsRidingFakie) {
                frame = static_cast<const tquat&>(AnimModel->getSkelPose()[HipSkelIndex].Q) * LegsRelAnim.FakieRefQ;
            } else {
                frame = static_cast<const tquat&>(AnimModel->getSkelPose()[HipSkelIndex].Q) * LegsRelAnim.RefQ;
            }
            float side = velocity * frame.getXAxis();
            float up = velocity * frame.getZAxis();
            if (EA::Math::fAbs(up) > upLimit && EA::Math::fAbs(up) > EA::Math::fAbs(side)) {
                anim = static_cast<tAIAnimID>(up > 0.0f ? 0x1AA : 0x1AB);
            } else if (EA::Math::fAbs(side) > sideLimit) {
                anim = static_cast<tAIAnimID>(side < 0.0f ? 0x1AD : 0x1AC);
            } else {
                anim = static_cast<tAIAnimID>(0x1AE);
                if (velocity * frame.getYAxis() < 0.0f) {
                    anim = static_cast<tAIAnimID>(0x1AF);
                }
            }
        }
        if (anim != current) {
            RiderAnim->play(anim, false, -1.0f);
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", initBoost__6cRider);
#ifdef SKIP_ASM
void cRider::initBoost()
{
    BoostPowerBar = mInitialBoostPower;
    if (mBoostMode == kBOOST_Off) { // kBOOST_Off
        BoostPowerBar = 0.0f;
    } else if (mBoostMode == kBOOST_Unlimited) { // kBOOST_Unlimited
        BoostPowerBar = 1.0f;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateLegIK__6cRider);
#ifdef SKIP_ASM
// Fades the leg IK out during uber tricks and board-less wipeouts and back in otherwise (3 per second).
void cRider::updateLegIK()
{
    tAIAnimCategoryID ancat = RiderAnim->getCurrentAnimCategory(kSEQR_Body);
    if (ancat == kANCAT_Uber || ancat == kANCAT_UberGrind || ancat == kANCAT_WHitNoBoard ||
        ancat == kANCAT_WHitLoseBoard || ancat == kANCAT_WTumbleNoBoard || ancat == kANCAT_WSlideNoBoard ||
        ancat == kANCAT_WStuckNoBoard) {
        LegIK = rateslide(LegIK, 0.0f, 3.0f * (1.0f / 60.0f));
    } else {
        LegIK = rateslide(LegIK, 1.0f, 3.0f * (1.0f / 60.0f));
    }
}
#endif

INCLUDE_ASM("ai/rider", updateFocus__6cRider);
#ifdef SKIP_ASM
void cRider::updateFocus()
{
    if (FocusBox != 0) {
        FocusBox->setPosition(Orientation.P);
    }
}
#endif

INCLUDE_ASM("ai/rider", updateOverlapList__6cRider);
#ifdef SKIP_ASM
void cRider::updateOverlapList()
{
    OverlapList->geteverything(BoundBox);
    updateActiveLights();
}
#endif

INCLUDE_ASM("ai/rider", updateSplitMiscFX__6cRider);
#ifdef SKIP_ASM
// PS2 only: empty in the PSP build.
void cRider::updateSplitMiscFX()
{
    updateAttachedEmitters(AttachedEmitterFX);
    updateBoltOnFX(BoltOnFX);
}
#endif

INCLUDE_ASM("ai/rider", updateRiderFX__6cRiderb);
#ifdef SKIP_ASM
// PS2 only: forwards to cRiderHandler::updateRiderFX (no PSP counterpart).
void cRider::updateRiderFX(bool unknown)
{
    RiderHandler->updateRiderFX(unknown);
}
#endif

INCLUDE_ASM("ai/rider", updateSplitPaused__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplitPaused()
{
    updateOrientationImplicit();
    if (!mPlayingNIS) {
        updateAnimation(1.0f);
        updateSkeleton();
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit1__6cRider);
#ifdef SKIP_ASM
// The first update step: refreshes the overlap list every third tick (or when the world's nodes changed, or
// while a playback runs), the NIS ground vectors, clears the collision state, then updates the terminal velocity
// and the time since finishing.
void cRider::updateSplit1()
{
    InTunnel = false;
    ShadowDrawn = 0;
    if (AITick() % 3 == AIIndex % 3 ||
        OverlapList->getdeletecount() != SSXApp->getGame()->getNash()->getdeletecount() ||
        SSXApp->getGame()->getPlaybackMan()->isActive()) {
        OverlapList->geteverything(BoundBox);
        updateActiveLights();
    }
    if (mPlayingNIS) {
        t4Vector* ground = &Orientation.P;
        if (mNISShowBoardVisualFX) {
            ground = &AnimModel->getSkelPose()[BoardRootSkelIndex].P;
        }
        SetNISGroundVectors(ground);
    }
    ResolveOffset = t4Vector::Zero;
    CollideIntersectInfo.Inst = 0;
    IntersectRIDList[0].m_uiRID = 0xFFFFFFFF;
    updateTerminalVelocity();
    if (PostFinishSec >= 0.0f) {
        PostFinishSec += 1.0f / 60.0f;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit2__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit2()
{
    tControlCmd cmd;
    RiderHandler->getControlCmd(cmd);
    RiderHandler->updateControl(cmd);
}
#endif

INCLUDE_ASM("ai/rider", updateSplit3__6cRider);
#ifdef SKIP_ASM
// Decays the impact and bounce trackers, resets a rider who is stuck (diverging ground normals, a long airborne
// fall or too much bouncing), then updates the boost and the leg IK. The PSP build scales the decay rates by its
// tick time; the PS2 folds them with a 60 Hz tick.
void cRider::updateSplit3()
{
    const float kDivergenceDecay = 2.64f;
    const float kMaxDivergence = 4.5f;
    const float kMaxBouncey = 5.0f;
    const float kBounceyDecay = 1.3f;
    LastImpactNormal *= 1.0f - (1.0f / 60.0f) * 1.2f;
    NormalDivergence *= 1.0f - kDivergenceDecay * (1.0f / 60.0f);
    AirBounceyFactor *= 1.0f - kBounceyDecay * (1.0f / 60.0f);
    if (NormalDivergence > kMaxDivergence) {
        checkForReset(false, eAR_Stuck);
    } else if (getMotionState() == MS_Air ||
               (getMotionState() == MS_Wipeout && RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Air)) {
        if ((AirPredictor->isSimDone() && AirPredictor->getAirTimeLeft() > 45.0f) || AirBounceyFactor > kMaxBouncey) {
            checkForReset(false, eAR_Stuck);
        }
    }
    updateBoost();
    updateLegIK();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit4__6cRider);
#ifdef SKIP_ASM
// Updates the animation speeds (updateAnimSpeeds), then steps every slider toward its terminus.
void cRider::updateSplit4()
{
    updateAnimSpeeds();
    Lean.Update();
    AnimLean.Update();
    TiltBwd.Update();
    Brake.Update();
    Crouch.Update();
    RailBalance.Update();
    AnimRailBalance.Update();
    HandplantBalance.Update();
    HandplantTilt.Update();
    RailBoardTolScale.Update();
    BoardPressInto.Update();
    BoardPressBal.Update();
    BoardPressPivot.Update();
    AirAdjRotFB.Update();
    AirAdjRotLR.Update();
    PrewindSpin.Update();
    PrewindFlip.Update();
    BoardAlign.Update();
    KneeOffset.Update();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit5__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit5()
{
    RiderHandler->stepMotion();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit6__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit6()
{
    if (!mPlayingNIS) {
        updateAnimation(TimeWarp);
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit7__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit7()
{
    if (!mPlayingNIS) {
        updateSkeleton();
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit8__6cRider);
#ifdef SKIP_ASM
// Resolves the motion, then moves the model by any offset the resolve left.
void cRider::updateSplit8()
{
    RiderHandler->resolveMotion();
    if (ResolveOffset != t4Vector::Zero) {
        AnimModel->applyOffset(ResolveOffset);
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit9__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit9()
{
    AnimModel->buildSkelMatrices();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit10__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit10()
{
    tInstanceRecord* instance = CollideIntersectInfo.Inst;
    if (instance) {
        if (instance->m_pActiveNode) {
            instance->m_pActiveNode->onCollide(&CollideInfo, &CollideIntersectInfo, this);
        } else {
            cWScriptMan::TheWScriptMan->doOnCollideScript(&CollideInfo, &CollideIntersectInfo, this);
        }
    }
    updateTestSurface();
    if (!mPlayingNIS) {
        updateTrackPath();
    }
    updateAIPath();
    updateFinishTest();
    if (!mPlayingNIS) {
        RiderMetrix->update();
    }
    updateFocus();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit11__6cRider);
#ifdef SKIP_ASM
// Looks up the BE section of the ground patch, updates the rider's render state at its surface position and
// clears the handler's player lights.
void cRider::updateSplit11()
{
    if (PatchRID != tResourceID::Invalid()) {
        SectionID =
            SSXApp->getGame()->getSectionMan()->getBESectionIDFromWorldSectionID(PatchRID.m_bfRID.m_uiSectionID);
    }
    cRenderStateMan::update(static_cast<eRenderStateQueryId>(getAIIndex()), SurfacePos.Vector.X, SurfacePos.Vector.Y, -99999.0f);
    static_cast<cPlayerLights*>(RiderHandler)->Clear();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit12__6cRider);
#ifdef SKIP_ASM
// Updates the world painter sounds, eases the vert angle toward the ground normal's angle from vertical (the
// short way round), then updates the danger level.
void cRider::updateSplit12()
{
    cAudioInterface::bxAudio()->UpdateAudioWorldPainter(this);
    if (isGroundNormalValid()) {
        t2Vector horizontal(GroundNormal);
        float angle = EA::Math::fATan2(~horizontal, GroundNormal.Vector.Z);
        float delta = angle - VertAngle;
        if (delta > EA::Math::kPi) {
            delta -= EA::Math::kPi * 2.0f;
        } else if (delta < -EA::Math::kPi) {
            delta += EA::Math::kPi * 2.0f;
        }
        VertAngle += delta * 0.15f;
    }
    updateDangerLevel();
}
#endif

INCLUDE_ASM("ai/rider", alignRiderAxis__6cRiderRC8t4VectorT1ff);
#ifdef SKIP_ASM
// Turns the rider towards the orientation whose up axis is axis (and, given a velocity, whose front follows it),
// by at most maxAngle per second, blend times the remaining angle.
void cRider::alignRiderAxis(const t4Vector& desUp, const t4Vector& desFront, float rateFactor, float maxRate)
{
    tquat target = static_cast<const tquat&>(Orientation.Q);
    target.prerotateto(static_cast<const tquat&>(Orientation.Q).getZAxis(), desUp);
    if (desFront != t4Vector::Zero) {
        t4Vector local = target.invxform(desFront);
        target.prerotate(desUp, -EA::Math::fATan2(local.Vector.X, local.Vector.Y));
    }

    tquat delta = target * static_cast<const tquat&>(Orientation.Q).invert();
    float angle;
    t4Vector turnAxis;
    delta.getAngleAxis(angle, turnAxis);
    angle = (maxRate <? angle * rateFactor) * (1.0f / 60.0f); // g++ min: fMin keeps the operands swapped
    // The turn reuses delta (retail keeps both in one stack slot), built w first as tquat::setrotation does.
    {
        float s, c;
        EA::Math::fSinCos(angle * 0.5f, s, c);
        delta = tQuaternion(c, s * turnAxis.Vector.X, s * turnAxis.Vector.Y, s * turnAxis.Vector.Z);
    }
    static_cast<tquat&>(Orientation.Q) = delta * Orientation.Q;
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/rider", updateLOD__6cRider);
#ifdef SKIP_ASM
// Picks the rider's model LOD from its depth in the view, scaled by the field of view: 0 below 6, 1 below 10,
// else 2.
void cRider::updateLOD()
{
    const t4Matrix& view = cGraphicsMan::TheGraphicsMan->GetView();
    t4Vector viewPos = view * getPosition();
    float depth = viewPos.Vector.Z;
    float sinFov;
    float cosFov;
    EA::Math::fSinCos(cGraphicsMan::TheGraphicsMan->GetViewportFOV(), sinFov, cosFov);
    depth *= sinFov / cosFov;
    depth *= 0.01f;
    if (depth < 6.0f) {
        mRiderLOD = 0;
    } else if (depth < 10.0f) {
        mRiderLOD = 1;
    } else {
        mRiderLOD = 2;
    }
}
#endif

INCLUDE_ASM("ai/rider", setDefaultIrradiance__Fv);
#ifdef SKIP_ASM
// Gives the graphics manager the irradiance of no position. Nothing calls it; the PSP class lists a
// SetRiderFXLights after SetRiderLights, which may be this.
void setDefaultIrradiance()
{
    cIrradiance irradiance;
    irradiance.SetDefaultLights(0);
    cGraphicsMan::TheGraphicsMan->SetIrradiance(irradiance, 0);
}
#endif

INCLUDE_ASM("ai/rider", updateActiveLights__6cRider);
#ifdef SKIP_ASM
// Picks the world lights that light the rider, scored from the hip position.
void cRider::updateActiveLights()
{
    t4Vector HipPos = getHipPosition();
    SSXApp->Game->WorldLightMan->IntersectLights(HipPos, OverlapList, ActiveLights, 8);
}
#endif

INCLUDE_ASM("ai/rider", SetRiderLights__6cRider);
#ifdef SKIP_ASM
// Builds the rider's irradiance: the render state's set, the rim light, the active world lights and the
// lights of the rider's own effects.
void cRider::SetRiderLights()
{
    PlayerIrradiance.Clear();
    PlayerIrradiance = cRenderStateMan::getIrradiance(static_cast<eRenderStateQueryId>(getAIIndex()));

    t4Vector position = getHipPosition();
    PlayerIrradiance.AddSunTerm(
        &position, cRenderStateMan::RimLightIntensityOffset(static_cast<eRenderStateQueryId>(getAIIndex())));

    for (int i = 0; i < 8; i++) {
        if (ActiveLights[i] != 0) {
            PlayerIrradiance.AddLight(position, ActiveLights[i]);
        }
    }

    cPlayerLights* playerLights = RiderHandler;
    if (playerLights != 0) {
        PlayerIrradiance.AddAmbient(t3Vector(playerLights->mExtraAmbientLight.R,
                                                playerLights->mExtraAmbientLight.G,
                                                playerLights->mExtraAmbientLight.B));
        for (int i = 0; i < playerLights->mNumDirectionalLights; i++) {
            PlayerIrradiance.AddDirectional(playerLights->mDirectionalLightDirections[i],
                                           t3Vector(playerLights->mDirectionalLightColours[i].R,
                                                    playerLights->mDirectionalLightColours[i].G,
                                                    playerLights->mDirectionalLightColours[i].B));
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", renderClip__6cRider);
#ifdef SKIP_ASM
// Works out whether the rider is on screen: the bound box (or, while the board is loose, the board's box) against
// the view, then the bound sphere against the vis curtains (PSP name; the PSP also tests the yard sale items).
bool cRider::renderClip()
{
    if (!RenderRider || LoadingState != RIDER_LOADED || mHiddenNIS) {
        mIsRiderOnScreen = false;
        return false;
    }
    cGraphicsMan* graphics = cGraphicsMan::TheGraphicsMan;
    mIsRiderOnScreen = graphics->ClipBoundBox(BoundBox.MinPoint, BoundBox.MaxPoint, graphics->GetNetMatrix()) != 1;
    if (UseBoardOrientation && !mIsRiderOnScreen) {
        cGraphicsMan* graphics = cGraphicsMan::TheGraphicsMan;
        mIsRiderOnScreen = graphics->ClipBoundBox(RiderHandler->BoardIntersectBox.MinPoint,
                                                  RiderHandler->BoardIntersectBox.MaxPoint,
                                                  graphics->GetNetMatrix()) != 1;
    }
    if (!UseBoardOrientation) {
        cOcclusionMan* occlusion = SSXApp->getGame()->getOcclusionMan();
        if (occlusion->isSphereOccluded(BoundSphere, occlusion->getVisMask())) {
            mIsRiderOnScreen = false;
        }
    }
    return mIsRiderOnScreen;
}
#endif

INCLUDE_ASM("ai/rider", renderBody__6cRider);
#ifdef SKIP_ASM
void cRider::renderBody()
{
    if (mIsRiderOnScreen) {
        cPlayerLights* lights = RiderHandler;
        bool playerAdditive = false;
        if (lights->mPlayerIsAdditive || UberState >= eUS_UltraUber) {
            playerAdditive = true;
        }
        bool boardAdditive = false;
        if (lights->mBoardIsAdditive || UberState >= eUS_UltraUber) {
            boardAdditive = true;
        }
        updateLOD();
        cGraphicsMan::TheGraphicsMan->SetIrradiance(PlayerIrradiance, 1);
        cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
        cGraphicsMan::TheGraphicsMan->SetViewportZBias(0.0f, Orientation.P);
        AnimModel->render(mRiderLOD, boardAdditive, playerAdditive);
        cGraphicsMan::TheGraphicsMan->SetViewportZBias(0.0f, t4Vector::Zero);
    }
    if (SSXApp->getGame()->getCurrentRenderViewNum() == 0 || mUpdateMinAnimOnly) {
        mUpdateMinAnimOnly = !mIsRiderOnScreen || mRiderLOD == 2;
    }
}
#endif

INCLUDE_ASM("ai/rider", renderLights__6cRider);
#ifdef SKIP_ASM
bool cRider::renderLights()
{
    if (mIsRiderOnScreen) {
        SetRiderLights();
    }
    return true;
}
#endif

INCLUDE_ASM("ai/rider", renderShadow__6cRider);
#ifdef SKIP_ASM
void cRider::renderShadow()
{
    if (mIsRiderOnScreen) {
        RenderShadow();
    }
}
#endif

INCLUDE_ASM("ai/rider", renderFX__6cRider);
#ifdef SKIP_ASM
void cRider::renderFX()
{
    RiderHandler->renderRiderFX();
}
#endif

INCLUDE_ASM("ai/rider", renderMiscFX__6cRider);
#ifdef SKIP_ASM
// PS2 only: the render step of the effect updateSplitMiscFX updates (called from cAI::render).
void cRider::renderMiscFX()
{
    AttachedEmitterFX->render();
}
#endif

INCLUDE_ASM("ai/rider", flushActiveLights__6cRider);
#ifdef SKIP_ASM
void cRider::flushActiveLights()
{
    MEM_fill(ActiveLights, 0, sizeof(ActiveLights));
}
#endif

INCLUDE_ASM("ai/rider", func_00122680);
#ifdef SKIP_ASM
// Sets up screen space for debug text unless cRenderToggles::m_DisableHUD is set. Nothing is drawn now: only the state changes of
// whatever printed here are left. The do-while gives retail's alignment of the exit label, and the second shadow
// offset stores y first in source to get retail's store order.
extern "C" void func_00122680()
{
    if (cRenderToggles::m_DisableHUD) {
        return;
    }
    do {
        cFont* font = SSXApp->getGame()->getDebugFont();
        font->clearScale();
        cGraphicsMan::TheGraphicsMan->PushViewport();
        cGraphicsMan::TheGraphicsMan->PushView();
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        cGraphicsMan::TheGraphicsMan->SetDrawState(sDrawState::s_defaultDrawState);
        cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
        cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, false, false);
        cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(24);
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
        font->setShadowOffset(t2Vector(2.0f, 2.0f));
        t2Vector none;
        none.Vector.Y = 0.0f;
        none.Vector.X = 0.0f;
        font->setShadowOffset(none);
        tARGB colour; // unused: retail's frame has room for it
        cGraphicsMan::TheGraphicsMan->PopView();
        cGraphicsMan::TheGraphicsMan->PopViewport();
        cGraphicsMan::TheGraphicsMan->PopDrawState();
    } while (0);
}
#endif

INCLUDE_ASM("ai/rider", RenderShadow__6cRider);
#ifdef SKIP_ASM
// One skeleton matrix of a model, by reference. No PSP counterpart (the PSP calls getSkelMatrices() and indexes
// it); a reference-returning inline is needed for the matrix address retail forms (buffer first) in RenderShadow.
static inline const t4Matrix& SkelMatrix(const cAnimModel* model, int index)
{
    return model->SkelMatrices[index];
}

// Once a frame (ShadowDrawn), projects the rider into the shadow's lock texture from between the feet, then adds
// the shadow to the world.
void cRider::RenderShadow()
{
    if (ShadowDrawn == 0) {
        ShadowDrawn = 1;
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        t3Vector pos(
            (SkelMatrix(AnimModel, LeftLeg.FootSkelIndex).getOffset() +
             SkelMatrix(AnimModel, RightLeg.FootSkelIndex).getOffset()) *
            0.5f);
        static t3Vector sLightDir(0.0f, 0.0f, -1.0f);
        t3Vector up(getUp());
        float shade = 0.3f;
        mBoarderShadow->CalculateShadowProjection(pos, up, sLightDir, AnimModel->SkelMatrices, 0);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(1);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0x14);
        cGraphicsMan::TheGraphicsMan->SetDepthMask(GM_ZMASK_ON);
        cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxONE__DSTxZERO);
        cGraphicsMan::TheGraphicsMan->PushView();
        cGraphicsMan::TheGraphicsMan->LockFrameToTexture(mBoarderShadow->GetShadowLockTID(), true);
        cGraphicsMan::TheGraphicsMan->ShadowClearLockTexture(mBoarderShadow->GetShadowLockTID(),
                                                             tARGB(0.0f, 0.0f, 0.0f, 0.0f));
        if (getMotionState() == MS_Ground) {
            shade = 0.0f;
        }
        const t4Matrix& uvProjMat = mBoarderShadow->GetTUVProjMat();
        const t4Vector& uvScale = mBoarderShadow->GetTUVScale();
        const t4Vector& uvTrans = mBoarderShadow->GetTUVTrans();
        cGraphicsMan::TheGraphicsMan->SetShadowCharMatrices(uvProjMat, uvScale, uvTrans);
        AnimModel->rendershadow(3, tARGB(1.0f, shade, shade, shade), tARGB(1.0f, 0.3f, 0.3f, 0.3f));
        cGraphicsMan::TheGraphicsMan->RestoreFrameLock();
        cGraphicsMan::TheGraphicsMan->PopView();
        cGraphicsMan::TheGraphicsMan->PopDrawState();
    }
    mBoarderShadow->AddShadow();
}
#endif

INCLUDE_ASM("ai/rider", getEventStartPos__6cRider);
#ifdef SKIP_ASM
// GCC 2.x named return value ("return pos"): retail builds the vector straight into the caller's result, which
// a local plus "return" doesn't reproduce (it builds on the stack and copies with lq/sq).
t4Vector cRider::getEventStartPos() return pos
{
    tPathStartpoint* start = gPaths.getStartpoint(kPATH_START_Default, AIIndex);
    pos.Vector.X = start->Pos.Vector.X;
    pos.Vector.Y = start->Pos.Vector.Y;
    pos.Vector.Z = start->Pos.Vector.Z;
    pos.Vector.W = 1.0f;
}
#endif

INCLUDE_ASM("ai/rider", getVertDangerAngleMin__6cRider);
#ifdef SKIP_ASM
// The same limit isInVertZone tests (about 53 degrees in radians; no natural expression gives its bits).
float cRider::getVertDangerAngleMin()
{
    return 0.925081968f;
}
#endif

INCLUDE_ASM("ai/rider", isInVertZone__6cRider);
#ifdef SKIP_ASM
// Whether the vert angle is past the vert zone limit on either side.
bool cRider::isInVertZone()
{
    // No natural expression gives retail's bits (about 53 degrees in radians).
    float limit = 0.925081968f;
    return VertAngle >= limit || VertAngle < -limit;
}
#endif

INCLUDE_ASM("ai/rider", isVertZoneApplicable__6cRider);
#ifdef SKIP_ASM
bool cRider::isVertZoneApplicable()
{
    return isGroundNormalValid();
}
#endif

INCLUDE_ASM("ai/rider", updateDangerLevel__6cRider);
#ifdef SKIP_ASM
void cRider::updateDangerLevel()
{
    int oldLevel = DangerLevel;
    DangerLevel = SSXApp->getGame()->getAI()->getDangerMan()->GetRiderDangerLevel(AIIndex);
    if (DangerLevel == 0 && isVertZoneApplicable() && isInVertZone()) {
        DangerLevel = 1;
    }
    if (oldLevel != DangerLevel) {
        RiderMetrix->evDangerLevelChange(DangerLevel);
    }
}
#endif

INCLUDE_ASM("ai/rider", estimateFinishTick__6cRider);
#ifdef SKIP_ASM
// The tick the rider should finish on at its average speed so far (at least 30 less its AI index per tick).
int cRider::estimateFinishTick()
{
    int tick = SSXApp->getGame()->getAI()->getEventTimerTick();
    float rate = (getTotalPathDistance() - DistanceLeft) / tick;
    if (rate < 30.0f - getAIIndex()) {
        rate = 30.0f - getAIIndex();
    }
    return tick + static_cast<int>(DistanceLeft / rate);
}
#endif

INCLUDE_ASM("ai/rider", estimateFinishScore__6cRider);
#ifdef SKIP_ASM
// The points so far plus the same rate over the rest of the path (less its last 1000 units).
int cRider::estimateFinishScore()
{
    int points = getMetrix()->getTotals().TotalPoints + 1;
    float travelled = getTotalPathDistance() - DistanceLeft;
    if (travelled < 1.0f) {
        travelled = 1.0f;
    }
    float rate = points / travelled;
    float remaining = DistanceLeft - 1000.0f;
    if (remaining < 0.0f) {
        remaining = 0.0f;
    }
    return points + static_cast<int>(remaining * rate);
}
#endif

INCLUDE_RODATA("ai/rider", D_00457C78);

INCLUDE_ASM("ai/rider", getMissionInt__C6cRider13eMissionQuery);
#ifdef SKIP_ASM
// Answers a mission script's question about the rider: a state test (0 or 1) or a points total. Stall, off-axis and
// inverted are not answered on the PS2 (0).
int cRider::getMissionInt(eMissionQuery q) const
{
    int result;
    switch (q) {
    case kMQ_Wipeout:
        return getMotionState() == MS_Wipeout;
    case kMQ_Reset:
        return getControlState() == CS_Reset;
    case kMQ_Air: {
        bool air = false;
        if (getMotionState() == MS_Air ||
            (getMotionState() == MS_Wipeout && RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Air)) {
            air = true;
        }
        return air;
    }
    case kMQ_Ground:
        return getMotionState() == MS_Ground;
    case kMQ_Railslide:
        return getMotionState() == MS_Railslide;
    case kMQ_GrabHeld:
        result = 0;
        if (getControlState() == CS_Spin) {
            result = RiderHandler->isGrabHeld() != 0;
        }
        return result;
    case kMQ_TweakHeld:
        result = 0;
        if (getControlState() == CS_Spin) {
            result = RiderHandler->isTweakHeld() != 0;
        }
        return result;
    case kMQ_UberHeld:
        result = 0;
        if (getControlState() == CS_Spin) {
            result = RiderHandler->isUberHeld() != 0;
        }
        return result;
    case kMQ_NosePress:
        return PressMode == kPM_Nose;
    case kMQ_TailPress:
        return PressMode == kPM_Tail;
    case kMQ_Boosting:
        return BoostWarp != 0.0f;
    case kMQ_TotalPoints:
        return RiderMetrix->getTotals().TotalPoints;
    case kMQ_NumPerfectLanding:
        return RiderMetrix->getTotals().NumPerfectLandingBonus;
    case kMQ_NumLastSecondLanding:
        return RiderMetrix->getTotals().NumLastSecondLandingBonus;
    case kMQ_TotalStylePoints:
        return RiderMetrix->getTotals().TotalStylePoints;
    case kMQ_Punching:
        result = 0;
        if (RiderAnim->getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Punch) {
            if (RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->isEventSet(0)) {
                result = RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->isEventSet(1) == 0;
            }
        }
        return result;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/rider", getIdentity__C6cRider);
#ifdef SKIP_ASM
int cRider::getIdentity() const
{
    cBENewPlayerInterface* playerInt = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    return playerInt->getRiderCharID(AIIndex);
}
#endif

INCLUDE_ASM("ai/rider", getCheatIdentity__6cRider);
#ifdef SKIP_ASM
int cRider::getCheatIdentity()
{
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    return player->getRiderCheatCharID(AIIndex);
}
#endif

INCLUDE_ASM("ai/rider", isGroundNormalValid__C6cRider);
#ifdef SKIP_ASM
// True on the ground (motion state 0), or in motion state 2 (wipeout) while the wipeout motion's state is 0.
bool cRider::isGroundNormalValid() const
{
    bool valid = false;
    if (getMotionState() == MS_Ground ||
        (getMotionState() == MS_Wipeout && RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Ground)) {
        valid = true;
    }
    return valid;
}
#endif

INCLUDE_ASM("ai/rider", transport__6cRiderRC8t4Matrix);
#ifdef SKIP_ASM
// Moves the rider to mat: its position, offset sideways by the rider's slot so that riders don't overlap, facing
// along mat's x axis, keeping its speed.
void cRider::transport(const t4Matrix& mat)
{
    SSXApp->Game->Replay->eventReset(AIIndex);
    t4Vector position = mat.getOffset();
    t4Vector offset(0.0f, 0.0f, 0.0f, 0.0f);
    if (AIIndex == 0) {
        offset = t4Vector(2.0f, 0.0f, 0.0f, 0.0f);
    } else if (AIIndex == 1) {
        offset = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
    } else if (AIIndex == 2) {
        offset = t4Vector(2.0f, -2.0f, 0.0f, 0.0f);
    } else if (AIIndex == 3) {
        offset = t4Vector(2.0f, 2.0f, 0.0f, 0.0f);
    } else if (AIIndex == 4) {
        offset = t4Vector(1.0f, -2.0f, 0.0f, 0.0f);
    } else if (AIIndex == 5) {
        offset = t4Vector(2.0f, 1.0f, 0.0f, 0.0f);
    }
    offset = (mat * offset) * 100.0f;
    position += offset;
    t4Vector direction = mat * t4Vector::XAxis;
    RiderMetrix->evReset(true);
    setMotionState(MS_Ground);
    setControlState(CS_Cruise);
    cancelRiderTransitions();
    SSXApp->Game->ViewMan->getView(0)->Controller->snap(getAIIndex());
    float speed = ~Velocity;
    putAt(position, direction, 0.0f, kAID_CruiseFwd);
    Velocity = getFront() * speed;
    RiderHandler->resetRiderFX();
    AttachedEmitterFX->func_002F1A00();
}
#endif

INCLUDE_ASM("ai/rider", initForMission__6cRiderRC8t4Matrix);
#ifdef SKIP_ASM
// 92.86% (same behaviour): see docs/problematic_functions.md.
// Puts the rider in its start gate at a mission's start transform (position from the offset row, heading from
// the X axis).
void cRider::initForMission(const t4Matrix& mat)
{
    SSXApp->Game->Replay->eventReset(AIIndex);
    t4Vector pos = mat.getOffset();
    t4Vector dir = mat * t4Vector::XAxis;
    RiderMetrix->evReset(true);
    setMotionState(MS_Static);
    setControlState(CS_Void);
    putAt(pos, dir, 0.0f, kAID_CruiseFwd);
    RiderHandler->setIsSitting();
    setControlState(CS_Gate);
    cancelRiderTransitions();
    RiderHandler->resetRiderFX();
    AttachedEmitterFX->func_002F1A00();
    if (ViewIndex >= 0 && ViewIndex < 2) {
        SSXApp->Game->ViewMan->getView(ViewIndex)->getChaseController()->snapCurrent();
    }
}
#endif

INCLUDE_ASM("ai/rider", resetForMission__6cRider);
#ifdef SKIP_ASM
// Puts the rider back at the start gate through an automatic reset.
void cRider::resetForMission()
{
    RiderHandler->setIsAutoReset(true);
    setControlState(CS_Reset);
    setMotionState(MS_Static);
    RiderHandler->setGateRock();
}
#endif

INCLUDE_ASM("ai/rider", OnStartObjectUse__6cRideri);
#ifdef SKIP_ASM
// A script takes the rider: stops its control and motion, puts it at the script's start position and rotation,
// clears its sliders, swaps in the script's model parts (hiding the illegal bolts if the script asks) and drops
// any boost warp.
void cRider::OnStartObjectUse(int playerID)
{
    cScriptObjRider::OnStartObjectUse(playerID);
    setControlState(CS_Void);
    setMotionState(MS_Static);
    RiderAnim->reset();
    RiderAnim->play(kAID_CruiseFwd, false, -1.0f);
    mPlayingNIS = true;
    mWasFlipped = IsRidingFakie;
    mHasTriggeredSpeechEvents = false;
    for (int i = 3; i >= 0; i--) {
        mSoundHandles[i] = -1;
    }

    const tSSXHeaderActor* header = GetSSXActorHeader(GetPlayer());
    mNISShowBoardVisualFX = header->isRidingBoard != 0;
    mOnGroundNIS = true;
    mHiddenNIS = header->hidden != 0;
    tSSXFrameActor frame;
    GetSSXActorFrame(GetPlayer(), &frame);
    mScriptCurrPosOffset = t4Vector(frame.posX, frame.posY, frame.posZ, 1.0f);
    mScriptCurrRotX = deg2rad(frame.rotX);
    mScriptCurrRotY = deg2rad(frame.rotY);
    mScriptCurrRotZ = deg2rad(frame.rotZ);
    Orientation.P = mBaseTransform * mScriptCurrPosOffset;
    tQuaternion rotation;
    EulerToQuat(rotation, 0.0f, mScriptCurrRotY + GetBaseRotY(), mScriptCurrRotX + GetBaseRotX());
    {
        tquat spin;
        spin.setAxisAngle(t4Vector::ZAxis, mScriptCurrRotZ + GetBaseRotZ() - EA::Math::kPi / 2.0f);
        Orientation.Q = spin;
    }
    Orientation.Q = rotation * Orientation.Q;
    updateOrientationImplicit();
    Velocity = t4Vector::Zero;
    mLastSpeed = 0.0f;
    RiderHandler->resetRiderFX();

    cRider* rider = this;
    rider->Lean.Terminus = 0.0f;
    rider->Lean.Value = 0.0f;
    rider->Lean.Rate = 0.0f;
    rider->AnimLean.Terminus = 0.0f;
    rider->AnimLean.Value = 0.0f;
    rider->AnimLean.Rate = 0.0f;
    rider->TiltBwd.Terminus = 0.0f;
    rider->TiltBwd.Value = 0.0f;
    rider->TiltBwd.Rate = 0.0f;
    rider->Brake.Terminus = 0.0f;
    rider->Brake.Value = 0.0f;
    rider->Brake.Rate = 0.0f;
    rider->Crouch.Terminus = 0.0f;
    rider->Crouch.Value = 0.0f;
    rider->Crouch.Rate = 0.0f;
    rider->RailBalance.Terminus = 0.0f;
    rider->RailBalance.Value = 0.0f;
    rider->RailBalance.Rate = 0.0f;
    rider->AnimRailBalance.Terminus = 0.0f;
    rider->AnimRailBalance.Value = 0.0f;
    rider->AnimRailBalance.Rate = 0.0f;
    rider->HandplantBalance.Terminus = 0.0f;
    rider->HandplantBalance.Value = 0.0f;
    rider->HandplantBalance.Rate = 0.0f;
    rider->HandplantTilt.Terminus = 0.0f;
    rider->HandplantTilt.Value = 0.0f;
    rider->HandplantTilt.Rate = 0.0f;
    rider->RailBoardTolScale.Terminus = 1.0f;
    rider->RailBoardTolScale.Value = 1.0f;
    rider->RailBoardTolScale.Rate = 0.0f;
    rider->BoardPressInto.Terminus = 0.0f;
    rider->BoardPressInto.Value = 0.0f;
    rider->BoardPressInto.Rate = 0.0f;
    rider->BoardPressBal.Terminus = 0.0f;
    rider->BoardPressBal.Value = 0.0f;
    rider->BoardPressBal.Rate = 0.0f;
    rider->BoardPressPivot.Terminus = 0.0f;
    rider->BoardPressPivot.Value = 0.0f;
    rider->BoardPressPivot.Rate = 0.0f;
    rider->AirAdjRotFB.Terminus = 0.0f;
    rider->AirAdjRotFB.Value = 0.0f;
    rider->AirAdjRotFB.Rate = 0.0f;
    rider->AirAdjRotLR.Terminus = 0.0f;
    rider->AirAdjRotLR.Value = 0.0f;
    rider->AirAdjRotLR.Rate = 0.0f;
    rider->PrewindSpin.Terminus = 0.0f;
    rider->PrewindSpin.Value = 0.0f;
    rider->PrewindSpin.Rate = 0.0f;
    rider->PrewindFlip.Terminus = 0.0f;
    rider->PrewindFlip.Value = 0.0f;
    rider->PrewindFlip.Rate = 0.0f;
    rider->BoardAlign.Terminus = 0.0f;
    rider->BoardAlign.Value = 0.0f;
    rider->BoardAlign.Rate = 0.0f;
    rider->KneeOffset.Terminus = 0.0f;
    rider->KneeOffset.Value = 0.0f;
    rider->KneeOffset.Rate = 0.0f;

    AnimModel->enablePart(5, 0);
    AnimModel->enablePart(6, 0);
    AnimModel->enablePart(8, 0);
    AnimModel->enablePart(9, 0);
    AnimModel->disablePart(4, 0);
    AnimModel->disablePart(7, 0);

    if (header->hideIllegalBoltOn) {
        cBEBoltInterface* equipment =
            static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
        cBEBoltDB* db = cBEBoltInterface::getBoltDB();
        cBEProfileLib* career = equipment->getCareer(AIIndex);
        int character = getIdentity();
        int total = db->getNumCharBolts(character);
        tCharBolt* bolt = db->getCharBolts(character);
        for (int i = 0; i < total; i++, bolt++) {
            int part = bolt->getPart();
            if (part >= 0 && bolt->isIllegal()) {
                int index = career->getSlotIndex(bolt->getBoltID());
                tBEProfileSlot* item = index >= 0 ? career->getSlotAt(index) : 0;
                if (item->isEquipped()) {
                    getAnimModel()->disablePart(part, 0);
                    getAnimModel()->disablePart(part, 1);
                    getAnimModel()->disablePart(part, 2);
                    getAnimModel()->disablePart(part, 3);
                }
            }
        }
    }
    setupBoostWarp(false, false);
}
#endif

INCLUDE_ASM("ai/rider", OnEndObjectUse__6cRideri);
#ifdef SKIP_ASM
// A script lets go of the rider: resets it, puts its model parts back (and the illegal bolts the script hid),
// and stops the script's sounds.
void cRider::OnEndObjectUse(int playerID)
{
    cScriptObjRider::OnEndObjectUse(playerID);
    initAlways();
    if (mHasTriggeredSpeechEvents) {
        cAudioInterface::bxAudio()->OnEndObjectUse();
    }
    mNISShowBoardVisualFX = false;
    mLastSpeed = 0.0f;
    mPlayingNIS = false;
    mHiddenNIS = false;
    mOnGroundNIS = true;
    AnimModel->disablePart(5, 0);
    AnimModel->disablePart(6, 0);
    AnimModel->disablePart(8, 0);
    AnimModel->disablePart(9, 0);
    AnimModel->disablePart(11, 0);
    AnimModel->enablePart(4, 0);
    AnimModel->enablePart(7, 0);

    if (GetSSXActorHeader(GetPlayer())->hideIllegalBoltOn) {
        cBEBoltInterface* equipment =
            static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
        cBEBoltDB* db = cBEBoltInterface::getBoltDB();
        cBEProfileLib* career = equipment->getCareer(AIIndex);
        int character = getIdentity();
        int total = db->getNumCharBolts(character);
        tCharBolt* bolt = db->getCharBolts(character);
        // Written through the inline accessors: their notes push this loop past haifa's 100-luid region
        // limit, so (as in retail) it isn't scheduled across blocks. See docs/problematic_functions.md.
        for (int i = 0; i < total; i++, bolt++) {
            int part = bolt->getPart();
            if (part >= 0 && bolt->isIllegal()) {
                int index = career->getSlotIndex(bolt->getBoltID());
                tBEProfileSlot* item = index >= 0 ? career->getSlotAt(index) : 0;
                if (item->isEquipped()) {
                    getAnimModel()->enablePart(part, 0);
                    getAnimModel()->enablePart(part, 1);
                    getAnimModel()->enablePart(part, 2);
                    getAnimModel()->enablePart(part, 3);
                }
            }
        }
    }

    for (int i = 0; i < 4; i++) {
        if (mSoundHandles[i] >= 0) {
            cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(mSoundHandles[i], 0.0f, MONITOR_BANK);
        }
        mSoundHandles[i] = -1;
    }
}
#endif

INCLUDE_ASM("ai/rider", OnInSeqUpdate__6cRiderP19cScriptPlayerEntityiffi);
#ifdef SKIP_ASM
// While the rider plays in a cutscene, applies its animation and sound keys for the frame.
void cRider::OnInSeqUpdate(cScriptPlayerEntity* pEntity, int type, float currFrame, float frameDelta, int eventBits)
{
    if (mPlayingNIS) {
        tSSXFrameActor frame;
        GetSSXActorFrame(pEntity, &frame);
        DoInSeqAnimUpdate(&frame, currFrame, frameDelta, eventBits);
        DoInSeqSoundUpdate(&frame, currFrame, frameDelta, eventBits);
    }
}
#endif

INCLUDE_ASM("ai/rider", OnInSeqKeyEvent__6cRiderP19cScriptPlayerEntityifi);
#ifdef SKIP_ASM
// Plays the speech events of a key frame: ids below 100 are the rider's own, 100 and up are custom events about
// a subject rider, and 102 is skipped.
void cRider::OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float currFrame, int eventBits)
{
    if (eventBits & 0x10) {
        tSSXFrameActor frame;
        GetSSXActorFrame(pEntity, &frame);
        for (int i = 0; i < frame.numSpeechEvent; i++) {
            tSpeechEvent* event = &frame.pSpeechEventArray[i];
            int id = event->eventID;
            if (id != 0x66) {
                if (id < 0x64) {
                    cAudioInterface::bxAudio()->OnInSeqKeyEvent(id, this);
                } else {
                    // OnInSeqKeyEvent placeholder signature takes the two riders as ints.
                    id -= 0x64;
                    cAudioInterface::bxAudio()->OnInSeqKeyEvent(
                        id, reinterpret_cast<int>(this),
                        reinterpret_cast<int>(ScriptEngine->GetSubjectRider(event->pCustom->subject, pEntity->mpOwner)));
                }
                mHasTriggeredSpeechEvents = true;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", GetNISEndPosition__6cRider);
#ifdef SKIP_ASM
// Where the rider ends up after a script: its own position, or the start point the script's actor header asks
// for, dropped onto the terrain below.
t4Vector cRider::GetNISEndPosition()
{
    if (!IsInUse()) {
        return Orientation.P;
    }
    float lift = 0.0f;
    const tSSXHeaderActor* header = GetSSXActorHeader(GetPlayer());
    t4Vector position = Orientation.P;
    tPathStartpoint* start;
    switch (header->scriptEndLocation) {
    case 0:
        break;
    case 1:
        start = gPaths.getStartpoint(kPATH_START_Default, AIIndex);
        position = t4Vector(start->Pos, 1.0f);
        break;
    case 2:
        start = gPaths.getStartpoint(kPATH_START_Session, 0);
        position = t4Vector(start->Pos, 1.0f);
        break;
    case 3: {
        switch (SSXApp->Game->getSectionMan()->mBELocationID) {
        case kLOCATION_HUB_A ... kLOCATION_HUB_E:
            start = gPaths.getStartpoint(kPATH_START_Session, 0);
            position = t4Vector(start->Pos, 1.0f);
            break;
        case kLOCATION_ABC1 ... kLOCATION_EBC3:
            start = gPaths.getStartpoint(kPATH_START_Session, AIIndex);
            position = t4Vector(start->Pos, 1.0f);
            break;
        default:
            start = gPaths.getStartpoint(kPATH_START_Session, 1);
            position = t4Vector(start->Pos, 1.0f);
            break;
        }
        break;
    }
    case 4:
        start = gPaths.getStartpoint(kPATH_START_Session, AIIndex);
        lift = cfm_sav::AI_PathFollowing_kFirstTimeWCDropHeight;
        position = t4Vector(start->Pos, 1.0f);
        break;
    }
    t4Vector below = position + t4Vector::ZAxis * -7000.0f;
    t4Vector above = position + t4Vector::ZAxis * 200.0f;
    tIntersectInfo info;
    cWorldLine line(below, above, 0.9791667f, kIntPrecision_High);
    if (SSXApp->Game->getNash()->terrainIntersect(line, info, 0) >= 0.0f) {
        position = info.Ipos;
    }
    position += t4Vector::ZAxis * lift;
    return position;
}
#endif

INCLUDE_ASM("ai/rider", EulerToQuat__6cRiderR11tQuaternionfff);
#ifdef SKIP_ASM
// Builds q from Euler angles (radians), z applied first, with the PSP w-first tQuaternion constructor.
void cRider::EulerToQuat(tQuaternion& quat, float heading, float pitch, float roll)
{
    float sz, cz, sy, cy, sx, cx;
    EA::Math::fSinCos(roll * 0.5f, sz, cz);
    EA::Math::fSinCos(pitch * 0.5f, sy, cy);
    EA::Math::fSinCos(heading * 0.5f, sx, cx);
    float cycx = cy * cx;
    float sysx = sy * sx;
    quat = tQuaternion(cz * cycx + sz * sysx, sz * cycx - cz * sysx, cz * sy * cx + sz * cy * sx,
                    cz * cy * sx - sz * sy * cx);
}
#endif

INCLUDE_ASM("ai/rider", SetNISGroundVectors__6cRiderP8t4Vector);
#ifdef SKIP_ASM
// Finds the ground under the rider during a cutscene (NIS) and sets the ground vectors, surface and audio
// levels from it.
void cRider::SetNISGroundVectors(t4Vector* pRiderPos)
{
    const float kIntersectLineTop = 200.0f;
    const float kIntersectLineBot = -100.0f;
    const float kIntersectIdealParam = 0.5f;

    float speed = ~getVelocity();
    t4Vector pos = *pRiderPos + (AnimModel->getLengthScale() * (45.0f * Lean.Value)) * DigDir;
    t4Vector p0 = pos + kIntersectLineBot * GroundNormal;
    t4Vector p1 = pos + kIntersectLineTop * GroundNormal;
    tIntersectInfo ti;
    cWorldLine w(p0, p1, kIntersectIdealParam, kIntPrecision_High);
    float param = OverlapList->terrainIntersect(w, ti, 0);

    LastGroundNormal = GroundNormal;
    if (param > 0.0f && ti.Patch != 0) {
        PatchRID = ti.Patch->m_RID;
        PatchUV.Vector.X = ti.u;
        PatchUV.Vector.Y = ti.v;
        SurfaceFlags = ti.Patch->m_sSurfaceFlags;
    } else {
        PatchRID = tResourceID::Invalid();
    }

    if (param < 0.0f) {
        mOnGroundNIS = false;
        GroundNormal = t4Vector::ZAxis;
        GroundVelocity = t4Vector::Zero;
        SlipDir = !(getFront() - (getFront() * GroundNormal) * GroundNormal);
        DigDir = GroundNormal % SlipDir;
        SurfaceType = eST_Default;
        AudioBraking = 0.0f;
        AudioEdging = 0.0f;
        AudioPressure = 0.0f;
        AudioSpeed = 0.0f;
        mLastSpeed = speed;
    } else {
        if (mNISShowBoardVisualFX && !mOnGroundNIS) {
            RiderHandler->addLandingSpray(ti.Ipos, ti.Inorm, ti.Stype, ~ti.Ivel);
        }
        mOnGroundNIS = true;
        SurfaceType = static_cast<eSurfaceType>(ti.Stype);
        if (ti.Stype == eST_Undefined) {
            SurfaceType = eST_Default;
        }
        GroundNormal = ti.Inorm;
        SurfacePos = ti.Ipos;
        GroundVelocity = ti.Ivel;
        SlipDir = !(getFront() - (getFront() * GroundNormal) * GroundNormal);
        DigDir = GroundNormal % SlipDir;
        SnowOffset = (pos - ti.Ipos) * GroundNormal;

        float speedDiff = mLastSpeed - speed;
        AudioBraking = 0.0f;
        if (speedDiff < AudioBraking) {
            const float kNISAudioBrakeRangeInv = 1.0f / kph2cps(10.0f);
            AudioBraking = -speedDiff * kNISAudioBrakeRangeInv;
            if (AudioBraking > 1.0f) {
                AudioBraking = 1.0f;
            }
        }
        const float kNISAudioSpeedRangeInv = 1.0f / kph2cps(50.0f);
        AudioSpeed = speed * kNISAudioSpeedRangeInv;
        if (AudioSpeed > 1.0f) {
            AudioSpeed = 1.0f;
        }
        AudioPressure = 0.3f;
        AudioEdging = 0.0f;
        mLastSpeed = speed;
    }
}
#endif

INCLUDE_ASM("ai/rider", DoInSeqAnimUpdate__6cRiderP14tSSXFrameActorffi);
#ifdef SKIP_ASM
// Starts the script's body animation on its first frame (lining the hips up and applying the start gate offsets
// when asked), then moves the rider by the script's position and rotation keys and updates the skeleton.
void cRider::DoInSeqAnimUpdate(tSSXFrameActor* pFrameInfo, float currFrame, float frameDelta, int eventBits)
{
    if (eventBits & 1) {
        if (pFrameInfo->numMainAnim == 0) {
            return;
        }
        tMainAnim* pMainAnim = pFrameInfo->pMainAnimList;
        tTagCustomMainAnim* pCustom = pMainAnim->pCustom;
        if (pMainAnim->data.scriptStartFrame != currFrame) {
            return;
        }
        float animTime = pMainAnim->data.currObjectFrame * (1.0f / 60.0f);
        int gameAnimIndex;
        int gameAnimBankID;
        ScriptAnimIDToGameAnimInfo(pMainAnim->data.objectID, gameAnimIndex, gameAnimBankID);
        tAnimID animID;
        animID.AnimID = gameAnimIndex;
        animID.SourceID = gameAnimBankID;
        if (pCustom->alignBody) {
            tAnimBlendFrame frame = RiderAnim->getAIAnimFrame(kAID_ScripterBody, animTime, animID);
            tPose root = AnimModel->getFrameRoot(frame, 0);
            tPose hip;
            hip.P = AnimModel->getBoneOffset(HipSkelIndex);
            hip.Q = AnimModel->getBoneQuaternion(HipSkelIndex);
            tPose offset = hip * root.invert();
            Orientation = Orientation * offset;
            updateOrientationImplicit();
            RiderAnim->changeOrientationOffset(offset.invert());
        }
        if (pCustom->applySGOffsets) {
            KneeOffset.Set(getStartGateKneeOffset());
            Orientation.P += getFront() * getStartGateHorizOffset();
            updateOrientationImplicit();
        }
        bool isFlipped = pCustom->isFlipped != 0;
        if (isFlipped != mWasFlipped) {
            RiderAnim->changeHeadingOffset(isFlipped ? EA::Math::kPi : 0.0f);
            mWasFlipped = isFlipped;
        }
        float blendIn = pMainAnim->data.blendInFrames * (1.0f / 60.0f);
        RiderAnim->setFrameRateFactor(pMainAnim->data.playRate);
        RiderAnim->playFromAnimID(kAID_ScripterBody, animID, blendIn);
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setSubAnimTime(0, animTime);
        RiderAnim->setupAnimation(false);
        RiderAnim->setFrameRateFactor(1.0f);
    } else if ((eventBits & 2) && pFrameInfo->numMainAnim == 0) {
        RiderAnim->play(kAID_CruiseFwd, false, -1.0f);
    }

    t4Vector prevPosOffset = mScriptCurrPosOffset;
    float prevRotX = mScriptCurrRotX;
    float prevRotY = mScriptCurrRotY;
    float prevRotZ = mScriptCurrRotZ;
    mScriptCurrPosOffset = t4Vector(pFrameInfo->posX, pFrameInfo->posY, pFrameInfo->posZ, 1.0f);
    mScriptCurrRotX = deg2rad(pFrameInfo->rotX);
    mScriptCurrRotY = deg2rad(pFrameInfo->rotY);
    mScriptCurrRotZ = deg2rad(pFrameInfo->rotZ);
    t4Vector prevPos = Orientation.P;
    Orientation.P += *GetBaseTransform() * (mScriptCurrPosOffset - prevPosOffset);
    Velocity = Orientation.P - prevPos;
    tQuaternion rotation;
    EulerToQuat(rotation, mScriptCurrRotZ - prevRotZ, mScriptCurrRotY - prevRotY, mScriptCurrRotX - prevRotX);
    Orientation.Q = rotation * Orientation.Q;
    updateOrientationImplicit();

    tPose* boardPose = &AnimModel->getSkelPose()[BoardRootSkelIndex];
    t4Vector prevBoardPos = boardPose->P;
    updateAnimation(frameDelta);
    updateSkeleton();
    if (mNISShowBoardVisualFX) {
        Velocity = boardPose->P - prevBoardPos;
    }
    if (frameDelta > 0.0f) {
        Velocity.Vector.X /= frameDelta;
        Velocity.Vector.Y /= frameDelta;
        Velocity.Vector.Z /= frameDelta;
    }

    cAnimSequence* sequence = RiderAnim->getCurrentAnimSequence(kSEQR_Body);
    if (sequence->isEventJustSet(0)) {
        AnimModel->enablePart(11, 0);
        sequence->clearEvent(0);
    } else if (sequence->isEventJustSet(1)) {
        AnimModel->disablePart(11, 0);
        sequence->clearEvent(1);
    }

    tPose* hipPose = &AnimModel->getSkelPose()[HipSkelIndex];
    t4Vector center = hipPose->P;
    center.Vector.Z = Orientation.P.Vector.Z;
    updateBoundBox(&center);
    updateCollideInfo();
}
#endif

INCLUDE_ASM("ai/rider", cancelRiderTransitions__6cRider);
#ifdef SKIP_ASM
// Ends a screen transition that a rider started on this rider's view.
void cRider::cancelRiderTransitions()
{
    if (SSXApp->getGame()->getViewMan() != 0 && getViewIndex() >= 0 &&
        SSXApp->getGame()->getTransitionMan(getViewIndex())->GetTransitionInitiator() == eTransitionInitiator_Rider) {
        SSXApp->getGame()->getTransitionMan(getViewIndex())->EndTransition();
    }
}
#endif

INCLUDE_ASM("ai/rider", applyBoost__6cRiderRC8t4Vector);
#ifdef SKIP_ASM
// Adds a boost to the velocity. A rider launching into the air has the flight predicted again, with a
// terminal velocity of 120 km/h (kph2cps in the PSP build).
void cRider::applyBoost(const t4Vector& f)
{
    Velocity += f;
    if (getMotionState() == MS_Air) {
        AirPredictor->startLaunchIntoAir(Orientation.P, Velocity, 120.0f * (100000.0f / 3600.0f));
    }
}
#endif

INCLUDE_ASM("ai/rider", doFinishEvent__6cRider);
#ifdef SKIP_ASM
// Records the finish: the online finished flags, the metrix, the finish tick, the game mode, the end-race camera
// and the finish sound.
void cRider::doFinishEvent()
{
    cGameComm* gameComm = cGameComm::mGameComm;
    if (gameComm != 0 && !DidNotFinish && Human) {
        if (Local) {
            gameComm->mLocalFinishedRace = true;
        } else {
            gameComm->mRemoteFinishedRace = true;
        }
    }
    RiderMetrix->evFinishRace();
    FinishTick = SSXApp->Game->AI->EventTimerTick + PenaltyTick;
    if (PostFinishSec < 0.0f) {
        PostFinishSec = 0.0f;
    }
    cGameModeMan* gameModeMan = SSXApp->GameModeMan;
    gameModeMan->raceFinish(getAIIndex(), &RiderMetrix->Totals);
    if (ViewIndex >= 0 && ViewIndex < 2) {
        SSXApp->Game->ViewMan->getView(ViewIndex)->getChaseController()->switchCamera_EndRace();
    }
    cAudioInterface::bxAudio()->OnFinishEvent(this);
    if (DidNotFinish == true) {
        ShouldCelebrateAtFinish = 0;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateFinishTest__6cRider);
#ifdef SKIP_ASM
// For a human rider still racing (not in half pipe): in a timed event with checkpoints, running out of time means
// did not finish. A rider marked as not finished gets the finish event in game state 4. Returns whether the rider
// is past the finish line.
bool cRider::updateFinishTest()
{
    if (isHuman() && !isPastFinishLine()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGameMode() == kGAMEMODE_FREERIDE) {
            return isPastFinishLine();
        }
        if (SSXApp->getGameManager()->isTimed() && !cBERules::getNoCheckPoints()) {
            int tick = SSXApp->getGame()->getAI()->getEventTimerTick();
            if (SSXApp->getGameManager()->getTimeLimitSec() * 60 < tick) {
                setDidNotFinish(true);
                doFinishEvent();
                cAudioInterface::bxAudio()->PlayFinishSpeech(this, 2);
                return isPastFinishLine();
            }
        }
        if (getDidNotFinish() == true && SSXApp->getGame()->getCurrentState() == kGFSM_Riding) {
            doFinishEvent();
        }
    }
    return isPastFinishLine();
}
#endif

INCLUDE_ASM("ai/rider", quitEvent__6cRider);
#ifdef SKIP_ASM
// Gives up the event, unless the rider has already crossed the finish line.
void cRider::quitEvent()
{
    if (!isPastFinishLine()) {
        setDidNotFinish(true);
        cGameModeMan::bGiveUp[getAIIndex()] = true;
    }
}
#endif

INCLUDE_ASM("ai/rider", DoInSeqSoundUpdate__6cRiderP14tSSXFrameActorffi);
#ifdef SKIP_ASM
// Starts the script sounds that begin on this frame and stops the ones whose tracks have ended.
void cRider::DoInSeqSoundUpdate(tSSXFrameActor* pFrameInfo, float currFrame, float frameDelta, int eventBits)
{
    cSSXAudio* pAudio = cAudioInterface::bxAudio();

    for (int currSound = 0; currSound < 4; currSound++) {
        if (mSoundHandles[currSound] >= 0 &&
            !pAudio->GetStreamSys()->BANKMONITOR_GetHandle(mSoundHandles[currSound], MONITOR_BANK)) {
            mSoundHandles[currSound] = -1;
        }
    }

    if (eventBits & 1) {
        for (tSound* pCurrSound = pFrameInfo->pSoundList; pCurrSound != 0; pCurrSound = pCurrSound->pNext) {
            if (pCurrSound->data.scriptStartFrame != currFrame) {
                return;
            }
            int gameSoundIndex;
            int gameSoundBankID;
            ScriptSoundIDToGameSoundInfo(pCurrSound->data.objectID, gameSoundIndex, gameSoundBankID);
            static_cast<cBankSys*>(pAudio)->SFX_Begin(gameSoundBankID, gameSoundIndex);
            pAudio->GetStreamSys()->OPTS_Vol(pCurrSound->pCustom->volume);
            pAudio->GetStreamSys()->OPTS_VolControl(pAudio->GetCurrAppliedVolumePtr(keVolumeControl_Character, 0));
            pAudio->GetStreamSys()->OPTS_Position(&Orientation.P);
            pAudio->GetStreamSys()->OPTS_Viewport(pAudio->GetClosestCamera(this));
            mSoundHandles[pCurrSound->data.trackIndex] = pAudio->SFX_End();
        }
    } else if (eventBits & 2) {
        bool soundStopped[4];
        int currSound;
        for (currSound = 0; currSound < 4; currSound++) {
            soundStopped[currSound] = true;
        }
        for (tSound* pCurrSound = pFrameInfo->pSoundList; pCurrSound != 0; pCurrSound = pCurrSound->pNext) {
            soundStopped[pCurrSound->data.trackIndex] = false;
        }
        for (currSound = 0; currSound < 4; currSound++) {
            if (soundStopped[currSound] && mSoundHandles[currSound] >= 0) {
                pAudio->GetStreamSys()->BANKMONITOR_StopHandle(mSoundHandles[currSound], 0.0f, MONITOR_BANK);
                mSoundHandles[currSound] = -1;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", setUbersAllowed__6cRideri);
#ifdef SKIP_ASM
void cRider::setUbersAllowed(int uberAllowedFlags)
{
    UbersAllowed = uberAllowedFlags;
    if (!uberAllowedFlags) {
        UberState = eUS_None;
        UberStateSec = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateWind__6cRider);
#ifdef SKIP_ASM
// Pushes a human rider along the environment's wind (10 to 50 km/h) while it moves slower than the wind along
// the wind's direction.
void cRider::updateWind()
{
    if (Human) {
        float maxSpeed = 50.0f * (100.0f / 3.6f);
        float speed = cRenderStateMan::PlayerWindIntensity(static_cast<eRenderStateQueryId>(AIIndex)) * (100.0f / 3.6f);
        if (speed > maxSpeed) {
            speed = maxSpeed;
        }
        if (speed >= 10.0f * (100.0f / 3.6f)) {
            float angle = deg2rad(cRenderStateMan::WindRotation(static_cast<eRenderStateQueryId>(AIIndex)));
            t4Vector direction;
            direction.Vector.Z = 0.0f;
            direction.Vector.W = 0.0f;
            cSinCosTable::sincos(angle, direction.Vector.Y, direction.Vector.X);
            float deficit = speed - Velocity * direction;
            if (deficit > direction.Vector.Z) { // retail compares with the stored zero z, not a constant
                t4Vector boost = direction * deficit * (0.9f * (1.0f / 60.0f));
                applyBoost(boost);
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/rider", updateTestSurface__6cRider);
#ifdef SKIP_ASM
void cRider::updateTestSurface()
{
}
#endif

INCLUDE_ASM("ai/rider", syncCheckSum__6cRider);
#ifdef SKIP_ASM
unsigned int cRider::syncCheckSum()
{
    // The bits of the sum of the rider position and orientation components.
    union {
        float Value;
        unsigned int Bits;
    } checkSum;
    float position = Orientation.P.Vector.X + Orientation.P.Vector.Y + Orientation.P.Vector.Z;
    checkSum.Value = position + (Orientation.Q.Vector.X + Orientation.Q.Vector.Y + Orientation.Q.Vector.Z + Orientation.Q.Vector.W);
    return checkSum.Bits;
}
#endif
