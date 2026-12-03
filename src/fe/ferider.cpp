#include "common.h"
#include "be/belibrary.h"
#include "be/bedbbolt.h"
#include <string.h>
#include "animation/animmodel.h"
#include "ai/rideranim.h"
#include "fe/fereal.h"
#include "be/be.h"
#include "be/beintbolt.h"
#include "bx/memman.h"
#include "fe/festatecharequip.h"
#include "main/ssxapp.h"
#include "render/graphicsman.h"
#include "render/irradiance.h"
#include "render/ps2graphicsman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "visualfx/attachedemitterfx.h"
#include "visualfx/boltonfxinterface.h"

INCLUDE_ASM("fe/ferider", __8cFERider);
#ifdef SKIP_ASM
cFERider::cFERider()
{
    mCharID = -1;
    mProfileIndex = -1;
    mpAttachedEmitterFX = 0;
    mpBoltOnFX = 0;
    mpAnimModel = 0;
    mpRiderAnim = 0;
    mLoadAll = false;
    mRiderIsPosed = false;
    mNumTextureRefs = 0;
    tTextureRef* ref = mTextureRefs;
    for (int i = 0; i < 256; i++, ref++) {
        ref->Name[0] = 0;
        ref->TextureID = -1;
    }
    mCustomized = false;
    mDrawLayer = 0xFFFFFFFF;
    mSelected = false;
    mNewCharID = -1;
    mNewLoadAll = false;
    mAnimateBoard = false;
    mPose = tPose::Identity;
    mBoardPose = tPose::Identity;
    mSafeRenderCount = -1;
    mBoltPoints = 0;
    mSetVisible = false;
    mVisible = false;
    mCompiledModel = false;
    mDoneLoadingTextures = false;
    mDoneLoadingModels = false;
    mDoneUpdatingModelParts = false;
}
#endif

INCLUDE_ASM("fe/ferider", _$_8cFERider);
#ifdef SKIP_ASM
cFERider::~cFERider()
{
    purge();
    for (int i = 0; i < 256; i++) {
        if (mTextureRefs[i].TextureID >= 0) {
            cGraphicsMan::TheGraphicsMan->RemoveTexture(mTextureRefs[i].TextureID);
        }
        mTextureRefs[i].TextureID = -1;
        mTextureRefs[i].Name[0] = 0;
    }
}
#endif

INCLUDE_ASM("fe/ferider", setVisible__8cFERiderb);
#ifdef SKIP_ASM
void cFERider::setVisible(bool visible)
{
    if (visible) {
        if (mDoneUpdatingModelParts && mDoneLoadingTextures && mCompiledModel && mSafeRenderCount < 0) {
            mVisible = true;
        } else {
            mSetVisible = true;
        }
    } else {
        mVisible = false;
        mSetVisible = false;
    }
}
#endif

INCLUDE_ASM("fe/ferider", setCharID__8cFERiderib);
#ifdef SKIP_ASM
void cFERider::setCharID(int charID, bool loadAll)
{
    mNewCharID = charID;
    mNewLoadAll = loadAll;
    // The condition is redundant, but retail tests loadAll exactly this way.
    if (mCharID == charID && ((mLoadAll && loadAll) || (!mLoadAll && !loadAll) || (mLoadAll && !loadAll))) {
        if (isLoaded()) {
            mSafeRenderCount = -1;
            mVisible = mVisible || mSetVisible;
            mSetVisible = false;
        }
    } else if (mSafeRenderCount < 0) {
        mSafeRenderCount = cGraphicsMan::TheGraphicsMan->getCurrentFrameCount() + 4;
        mSetVisible = mVisible;
        mVisible = false;
    }
}
#endif

INCLUDE_ASM("fe/ferider", initBoneMap__8cFERider);
#ifdef SKIP_ASM
void cFERider::initBoneMap()
{
    mBoneMap[0] = mpAnimModel->getBoneSkelIndex(0, "head");
    mBoneMap[1] = mpAnimModel->getBoneSkelIndex(0, "hips");
    mBoneMap[2] = mpAnimModel->getBoneSkelIndex(0, "handleft");
    mBoneMap[3] = mpAnimModel->getBoneSkelIndex(0, "forearmleft");
    mBoneMap[4] = mpAnimModel->getBoneSkelIndex(0, "thighleft");
    mBoneMap[5] = mpAnimModel->getBoneSkelIndex(0, "shinleft");
    mBoneMap[6] = mpAnimModel->getBoneSkelIndex(0, "footleft");
    mBoneMap[7] = mpAnimModel->getBoneSkelIndex(0, "handright");
    mBoneMap[8] = mpAnimModel->getBoneSkelIndex(0, "forearmright");
    mBoneMap[9] = mpAnimModel->getBoneSkelIndex(0, "thighright");
    mBoneMap[10] = mpAnimModel->getBoneSkelIndex(0, "shinright");
    mBoneMap[11] = mpAnimModel->getBoneSkelIndex(0, "footright");
    mBoneMap[12] = mpAnimModel->getBoneSkelIndex(1, "board_rootg");
    mBoneMap[13] = mpAnimModel->getBoneSkelIndex(1, "board_childg");
}
#endif

INCLUDE_ASM("fe/ferider", loadModels__8cFERider);
#ifdef SKIP_ASM
// Requests the model file of each bolt-on of kind 6 that the character has and hasn't loaded.
void cFERider::loadModels()
{
    tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    cBEBoltInterface* equipment =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    cBEProfileLib* career = equipment->func_0014AD28(mProfileIndex, mCharID);
    tUnknownCharBolt* bolt = db->func_0014D998(mCharID);
    int count = db->func_0014D988(mCharID);
    mDoneLoadingTextures = false;
    for (int i = 0; i < count; i++, bolt++) {
        if (bolt->Unknown02[1] == 6) {
            int index = career->Unknown288[bolt->BoltID];
            tBEProfileSlot* item = index >= 0 ? &career->Unknown290[index] : 0;
            if (D_004A1968->func_0019CCE8(mProfileIndex, item->Unknown0) < 0) {
                char path[256];
                if (equipment->func_0014B988(mProfileIndex, mCharID, bolt, path)) {
                    int file = files->func_0019DA10(mCharID, path, 11, 1, 1);
                    D_004A1968->func_0019CD38(mProfileIndex, item->Unknown0, file);
                }
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/ferider", D_00460A00);

INCLUDE_RODATA("fe/ferider", D_00460A10);

INCLUDE_RODATA("fe/ferider", D_00460A20);

INCLUDE_RODATA("fe/ferider", D_00460A30);

INCLUDE_RODATA("fe/ferider", D_00460A40);

INCLUDE_RODATA("fe/ferider", D_00460A50);

INCLUDE_RODATA("fe/ferider", D_00460A60);

INCLUDE_RODATA("fe/ferider", D_00460A70);

INCLUDE_RODATA("fe/ferider", D_00460A80);

INCLUDE_RODATA("fe/ferider", D_00460A90);

INCLUDE_RODATA("fe/ferider", D_00460AA0);

INCLUDE_RODATA("fe/ferider", D_00460AB0);

INCLUDE_RODATA("fe/ferider", D_00460AC0);

INCLUDE_RODATA("fe/ferider", D_00460AD8);

INCLUDE_RODATA("fe/ferider", D_00460AF0);

INCLUDE_ASM("fe/ferider", init__8cFERideriib);
#ifdef SKIP_ASM
bool cFERider::init(int profileIndex, int charID, bool loadAll)
{
    cBEBoltInterface* equipment =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    if (mCharID == charID && mLoadAll == loadAll) {
        return true;
    }
    if (mCharID >= 0) {
        purge();
    }
    bool visible = (mSetVisible != 0) | (mVisible != 0);
    mLoadAll = loadAll;
    mProfileIndex = profileIndex;
    mCharID = charID;
    mNewLoadAll = false;
    mRiderIsPosed = false;
    mVisible = false;
    mCompiledModel = false;
    mDoneLoadingTextures = false;
    mDoneLoadingModels = false;
    mDoneUpdatingModelParts = false;
    mNewCharID = -1;
    mSetVisible = visible;
    mpAttachedEmitterFX = new ("AttachedEmitterFX", 0, 0) cAttachedEmitterFX(this);
    mpBoltOnFX = new ("cBoltOnFXInterface", 0, 0) cBoltOnFXInterface(this, mpAttachedEmitterFX);
    mpAnimModel = new ("AnimModel", 0, 0) cAnimModel;
    mpAnimModel->init(100, 0xF);
    mpAttachedEmitterFX->func_002F19F0(mpAnimModel);
    cBEProfileLib* career = equipment->func_0014AD28(profileIndex, charID);
    func_0019FF00(career, 0, mLoadAll, 1);
    if (mLoadAll) {
        loadModels();
    }
    func_0019FBE0(career, 0, 1);
    func_0019F138();
    switch (mCharID) {
    case 0:
        mAnimFilter = 0x1;
        break;
    case 1:
        mAnimFilter = 0x4;
        break;
    case 2:
        mAnimFilter = 0x20;
        break;
    case 3:
        mAnimFilter = 0x2;
        break;
    case 4:
        mAnimFilter = 0x8;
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
    }
    return true;
}
#endif

INCLUDE_ASM("fe/ferider", purge__8cFERider);
#ifdef SKIP_ASM
void cFERider::purge()
{
    delete mpAnimModel;
    delete mpRiderAnim;
    delete mpBoltOnFX;
    delete mpAttachedEmitterFX;
    mpAnimModel = 0;
    mpRiderAnim = 0;
    mpAttachedEmitterFX = 0;
    mpBoltOnFX = 0;
    cancelAllFiles();
    mVisible = false;
    mCharID = -1;
    mProfileIndex = -1;
    mBoltPoints = 0;
    mSafeRenderCount = -1;
}
#endif

INCLUDE_ASM("fe/ferider", cancelAllFiles__8cFERider);
#ifdef SKIP_ASM
// Releases the files of every item the character has loaded.
void cFERider::cancelAllFiles()
{
    if (mProfileIndex >= 0 && mCharID >= 0) {
        cBEBoltInterface* equipment =
            static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
        tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
        cBEProfileLib* career = equipment->func_0014AD28(mProfileIndex, mCharID);
        int count = career->Unknown28C;
        tBEProfileSlot* entry = career->Unknown290;
        for (int i = 0; i < count; i++, entry++) {
            short& item = entry->Unknown0;
            int file = D_004A1968->func_0019CCE8(mProfileIndex, item);
            if (file >= 0) {
                files->func_0019DC20(mCharID, file);
                D_004A1968->func_0019CD38(mProfileIndex, item, -1);
            }
            file = D_004A1968->func_0019CBE0(mProfileIndex, item);
            if (file >= 0) {
                files->func_0019DC20(mCharID, file);
                D_004A1968->func_0019CC30(mProfileIndex, item, -1);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ferider", func_0019ED80__8cFERider);
#ifdef SKIP_ASM
// Retail inlines the constructor here; its out-of-line copy is in _Unknown/cRiderAnim_ctor. The inline is
// defined in this file, not in ai/rideranim.h, so that the copy keeps its own definition.
inline cRiderAnim::cRiderAnim()
{
    Rider = 0;
    FERider = 0;
}

// Compiles the loaded model, gives the rider an animation and poses it.
void cFERider::func_0019ED80()
{
    mCompiledModel = true;
    static_cast<cPS2GraphicsMan*>(cGraphicsMan::TheGraphicsMan)->func_00369890(0, 0);
    static_cast<cPS2GraphicsMan*>(cGraphicsMan::TheGraphicsMan)->func_00369690(mNumTextureRefs, mTextureRefs);
    mpAnimModel->compile(true);
    mpRiderAnim = new ("RiderAnim", 0, 0) cRiderAnim;
    mpRiderAnim->linkToFERider(this);
    mpRiderAnim->play(static_cast<tAIAnimID>(0x1B2), false, -1.0f); // no PSP name
    mpRiderAnim->setupAnimation(false);
    tPose poses[2];
    poses[1] = tPose::Identity;
    poses[0] = tPose::Identity;
    mpAnimModel->transform(poses);
    initBoneMap();
}
#endif

INCLUDE_RODATA("fe/ferider", D_00460B28);

INCLUDE_ASM("fe/ferider", render__8cFERider);
#ifdef SKIP_ASM
// Draws the rider under its character's front-end lighting.
void cFERider::render()
{
    if (mSafeRenderCount < 0 && mpAnimModel && mRiderIsPosed) {
        cIrradiance irradiance;
        irradiance.Clear();
        int lighting = mCharID;
        if (mUberIrradiance) {
            switch (lighting) {
            case 0:
            case 7:
            case 8:
                lighting = 6;
                break;
            }
        }
        if (lighting <= 8) {
            if (lighting >= 7) {
                lighting = 6;
            }
        }
        switch (lighting) {
        case 0:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("moby"), cIrradiance::kv4White, 1.0f);
            break;
        case 1:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("kaori"), cIrradiance::kv4White, 1.0f);
            break;
        case 2:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("allegra"), cIrradiance::kv4White, 1.0f);
            break;
        case 3:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("mac"), cIrradiance::kv4White, 1.0f);
            break;
        case 4:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("zoe"), cIrradiance::kv4White, 1.0f);
            break;
        case 5:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("griff"), cIrradiance::kv4White, 1.0f);
            break;
        case 6:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("elise"), cIrradiance::kv4White, 1.0f);
            break;
        case 7:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("nate"), cIrradiance::kv4White, 1.0f);
            break;
        case 8:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("psymon"), cIrradiance::kv4White, 1.0f);
            break;
        case 9:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("viggo"), cIrradiance::kv4White, 1.0f);
            break;
        default:
            irradiance.func_00389590(cIrradianceDataBase::TheDataBase.func_0038AC20("fe_map"), cIrradiance::kv4White,
                                     1.0f);
            break;
        }
        int hips = mpAnimModel->getBoneSkelIndex(0, "hips");
        t4Vector position = mpAnimModel->getSkelPose()[hips].P;
        irradiance.func_00389CB8(&position, 1.0f);
        cGraphicsMan::TheGraphicsMan->SetIrradiance(irradiance, 1);
        int layer = cGraphicsMan::TheGraphicsMan->CurrentDrawState()->getDrawLayer();
        if (static_cast<int>(mDrawLayer) >= 0) {
            cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(mDrawLayer);
        }
        mpAnimModel->render(0, false, false);
        mpAttachedEmitterFX->func_002F2088();
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
    }
}
#endif

INCLUDE_ASM("fe/ferider", func_0019F138__8cFERider);

// Unnamed (no PSP counterpart: the PSP inlines it): poses the model and sets mRiderIsPosed. With mAnimateBoard both
// pose slots take mPose; otherwise the second takes mBoardPose and the board bones (mBoneMap[12], [13]) are reset.
// setPose and setBoardPose call it. 96.93%: only the result register differs (see docs/problematic_functions.md).
INCLUDE_ASM("fe/ferider", func_0019F2D0__8cFERider);
#ifdef SKIP_ASM
bool cFERider::func_0019F2D0()
{
    if (mAnimateBoard) {
        tPose poses[2] = {mPose, mPose};
        mpAnimModel->transform(poses);
        mpAnimModel->buildSkelMatrices();
    } else {
        tPose poses[2] = {mPose, mBoardPose};
        mpAnimModel->BoneOffset[mBoneMap[12]] = t4Vector::Origin;
        static_cast<tquat*>(mpAnimModel->BoneQuaternion)[mBoneMap[12]] = tquat::Identity;
        mpAnimModel->BoneOffset[mBoneMap[13]] = t4Vector::Origin;
        static_cast<tquat*>(mpAnimModel->BoneQuaternion)[mBoneMap[13]] = tquat::Identity;
        mpAnimModel->transform(poses);
        mpAnimModel->buildSkelMatrices();
    }
    return mRiderIsPosed = true;
}
#endif

INCLUDE_ASM("fe/ferider", setPose__8cFERiderRC5tPose);
#ifdef SKIP_ASM
void cFERider::setPose(const tPose& pose)
{
    mPose = pose;
    func_0019F2D0();
}
#endif

// Moves the rider pose by offset, turned by its rotation (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F418__8cFERiderRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::func_0019F418(const t4Vector& offset)
{
    mPose.translate(offset);
    func_0019F2D0();
}
#endif

// Turns the rider pose about axis by angle (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F488__8cFERiderRC8t4Vectorf);
#ifdef SKIP_ASM
void cFERider::func_0019F488(const t4Vector& axis, float angle)
{
    mPose.rotate(axis, angle);
    func_0019F2D0();
}
#endif

INCLUDE_ASM("fe/ferider", setBoardPose__8cFERiderRC5tPose);
#ifdef SKIP_ASM
void cFERider::setBoardPose(const tPose& pose)
{
    mBoardPose = pose;
    func_0019F2D0();
}
#endif

// Moves the board pose by offset, turned by its rotation (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F578__8cFERiderRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::func_0019F578(const t4Vector& offset)
{
    mBoardPose.translate(offset);
    func_0019F2D0();
}
#endif

// Turns the board pose about axis by angle (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F5E8__8cFERiderRC8t4Vectorf);
#ifdef SKIP_ASM
void cFERider::func_0019F5E8(const t4Vector& axis, float angle)
{
    mBoardPose.rotate(axis, angle);
    func_0019F2D0();
}
#endif

// The skeleton pose position of a mapped bone (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F6A8__8cFERideri);
#ifdef SKIP_ASM
t4Vector* cFERider::func_0019F6A8(int bone)
{
    return &mpAnimModel->SkelPoses[mBoneMap[bone]].P;
}
#endif

// Sets the skeleton pose position of a mapped bone (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F6C8__8cFERideriRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::func_0019F6C8(int bone, const t4Vector& position)
{
    mpAnimModel->SkelPoses[mBoneMap[bone]].P = position;
}
#endif

// The skeleton pose rotation of a mapped bone (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F6F0__8cFERideri);
#ifdef SKIP_ASM
t4Vector* cFERider::func_0019F6F0(int bone)
{
    return &mpAnimModel->SkelPoses[mBoneMap[bone]].Q;
}
#endif

// Sets the skeleton pose rotation of a mapped bone (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F718__8cFERideriRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::func_0019F718(int bone, const t4Vector& rotation)
{
    mpAnimModel->SkelPoses[mBoneMap[bone]].Q = rotation;
}
#endif

// The body sequencer's current animation (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F740__8cFERider);
#ifdef SKIP_ASM
int cFERider::func_0019F740()
{
    return mpRiderAnim->getCurrentAnimID(kSEQR_Body);
}
#endif

// How far through its animation the body sequencer is (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F760__8cFERider);
#ifdef SKIP_ASM
float cFERider::func_0019F760()
{
    return mpRiderAnim->getCurrentAnimFramePercent(kSEQR_Body);
}
#endif

// Shows the equipped bolt-on parts of the rider's career record on the model (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F780__8cFERider);
#ifdef SKIP_ASM
void cFERider::func_0019F780()
{
    cBEBoltInterface* equipment = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    cBEProfileLib* career = equipment->func_0014AD28(mProfileIndex, mCharID);
    tBEProfileSlot* item = career->Unknown290;
    int count = career->Unknown28C;
    mpAnimModel->func_0030EB60();
    for (int i = 0; i < count; i++, item++) {
        if (item->isEquipped()) {
            tUnknownCharBolt* bolt = db->getBolt(mCharID, item->Unknown0);
            if (bolt->Unknown10 >= 0) {
                mpAnimModel->setModelPartVariant(bolt->Unknown10, bolt->Unknown01);
            }
        }
    }
    mpBoltOnFX->Unknown00 = 1; // cBoltOnFXInterface::BoltOnsHaveBeenUpdated, inlined
}
#endif

// The texture ID of the texture ref with this name, or -1 (unnamed; no PSP counterpart).
INCLUDE_ASM("fe/ferider", func_0019F878__8cFERiderPCc);
#ifdef SKIP_ASM
int cFERider::func_0019F878(const char* name)
{
    for (int i = 0; i < mNumTextureRefs; i++) {
        if (strcmp(name, mTextureRefs[i].Name) == 0) {
            return mTextureRefs[i].TextureID;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/ferider", func_0019F908);

INCLUDE_ASM("fe/ferider", func_0019FA78__8cFERideri);

INCLUDE_ASM("fe/ferider", func_0019FBE0__8cFERiderP13cBEProfileLibii);

INCLUDE_ASM("fe/ferider", func_0019FD58);

INCLUDE_ASM("fe/ferider", func_0019FF00__8cFERiderP13cBEProfileLibibi);

INCLUDE_ASM("fe/ferider", func_001A0100);

INCLUDE_ASM("fe/ferider", func_001A0358__8cFERider);
#ifdef SKIP_ASM
void cFERider::func_001A0358() {
    if (mCustomized) {
        cAudioInterface::bxAudio()->func_002A1778(mCharID);
        mCustomized = false;
    } else if (mSelected) {
        cAudioInterface::bxAudio()->func_002A16B0(mCharID);
        mSelected = false;
    }
}
#endif
