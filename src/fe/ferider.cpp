#include "common.h"
#include "be/belibrary.h"
#include "be/bedbbolt.h"
#include <string.h>
#include "animation/animmodel.h"
#include "ai/rideranim.h"
#include "ai/rider.h"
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
#include "animation/mdfarchive.h"
#include "realmem.h"
#include "shape.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A19A8[] = "";
char D_004A19B0[] = "charshp";
#endif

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
    mBoneMap[kBone_BoardRoot] = mpAnimModel->getBoneSkelIndex(1, "board_rootg");
    mBoneMap[kBone_BoardChild] = mpAnimModel->getBoneSkelIndex(1, "board_childg");
}
#endif

INCLUDE_ASM("fe/ferider", queueLoadExtraTextures__8cFERider);
#ifdef SKIP_ASM
// Requests the model file of each bolt-on of kind 6 that the character has and hasn't loaded. PSP name: the PSP
// all_in_one_fe defines queueLoadExtraTextures between initBoneMap and cancelAllFiles, where this sits.
void cFERider::queueLoadExtraTextures()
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
    loadModels(career, 0, mLoadAll, 1);
    if (mLoadAll) {
        queueLoadExtraTextures();
    }
    loadTextures(career, 0, 1);
    update();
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

INCLUDE_ASM("fe/ferider", compileModel__8cFERider);
#ifdef SKIP_ASM
// Retail inlines the constructor here; its out-of-line copy is in _Unknown/cRiderAnim_ctor. The inline is
// defined in this file, not in ai/rideranim.h, so that the copy keeps its own definition.
inline cRiderAnim::cRiderAnim()
{
    Rider = 0;
    FERider = 0;
}

// Compiles the loaded model, gives the rider an animation and poses it (PSP name, by its place between purge and
// render).
void cFERider::compileModel()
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

INCLUDE_ASM("fe/ferider", update__8cFERider);
#ifdef SKIP_ASM
// Per-frame step (PSP name, by its place after render). After setCharID, waits for the frames in flight and re-inits;
// otherwise finishes loading one stage a frame (models, then textures and the compile, then the bolt-on parts)
// and, while visible, animates and poses the rider and updates its effects.
void cFERider::update()
{
    if (mSafeRenderCount >= 0) {
        if (mSafeRenderCount < cGraphicsMan::TheGraphicsMan->getCurrentFrameCount()) {
            mSafeRenderCount = -1;
            init(mProfileIndex, mNewCharID, mNewLoadAll);
        }
    } else {
        if (static_cast<unsigned int>(mCharID) >= 10) {
            return;
        }
        if (!mDoneLoadingModels && func_001A0100()) {
            mDoneLoadingModels = true;
        } else if (mDoneLoadingModels && !mDoneLoadingTextures && func_0019FD58()) {
            mDoneLoadingTextures = true;
            if (!mCompiledModel) {
                compileModel();
            }
        } else if (mDoneLoadingModels && mDoneLoadingTextures && mCompiledModel && !mDoneUpdatingModelParts) {
            updateAnimModelParts();
            mDoneUpdatingModelParts = true;
            mVisible = mSetVisible || mVisible;
            mSetVisible = false;
        }
    }
    if (mVisible) {
        if (mpRiderAnim) {
            mpRiderAnim->updateAnimation(1.0f, false);
            mpRiderAnim->expireAnimation();
        }
        updateModelPose();
        func_002F1A08(mpAttachedEmitterFX);
        func_002ECF78(mpBoltOnFX);
    }
}
#endif

// Poses the model and sets mRiderIsPosed (PSP name; the PSP defines it just before setPose). With mAnimateBoard both
// pose slots take mPose; otherwise the second takes mBoardPose and the two board bones are reset.
INCLUDE_ASM("fe/ferider", updateModelPose__8cFERider);
#ifdef SKIP_ASM
void cFERider::updateModelPose()
{
    if (mAnimateBoard) {
        tPose poses[2] = {mPose, mPose};
        mpAnimModel->transform(poses);
        mpAnimModel->buildSkelMatrices();
    } else {
        tPose poses[2] = {mPose, mBoardPose};
        mpAnimModel->BoneOffset[mBoneMap[kBone_BoardRoot]] = t4Vector::Origin;
        static_cast<tquat*>(mpAnimModel->BoneQuaternion)[mBoneMap[kBone_BoardRoot]] = tquat::Identity;
        mpAnimModel->BoneOffset[mBoneMap[kBone_BoardChild]] = t4Vector::Origin;
        static_cast<tquat*>(mpAnimModel->BoneQuaternion)[mBoneMap[kBone_BoardChild]] = tquat::Identity;
        mpAnimModel->transform(poses);
        mpAnimModel->buildSkelMatrices();
    }
    mRiderIsPosed = true;
}
#endif

INCLUDE_ASM("fe/ferider", setPose__8cFERiderRC5tPose);
#ifdef SKIP_ASM
void cFERider::setPose(const tPose& pose)
{
    mPose = pose;
    updateModelPose();
}
#endif

// Moves the rider pose by offset, turned by its rotation (PSP name).
INCLUDE_ASM("fe/ferider", translate__8cFERiderRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::translate(const t4Vector& offset)
{
    mPose.translate(offset);
    updateModelPose();
}
#endif

// Turns the rider pose about axis by angle (PSP name).
INCLUDE_ASM("fe/ferider", rotate__8cFERiderRC8t4Vectorf);
#ifdef SKIP_ASM
void cFERider::rotate(const t4Vector& axis, float angle)
{
    mPose.rotate(axis, angle);
    updateModelPose();
}
#endif

INCLUDE_ASM("fe/ferider", setBoardPose__8cFERiderRC5tPose);
#ifdef SKIP_ASM
void cFERider::setBoardPose(const tPose& pose)
{
    mBoardPose = pose;
    updateModelPose();
}
#endif

// Moves the board pose by offset, turned by its rotation (PSP name).
INCLUDE_ASM("fe/ferider", translateBoard__8cFERiderRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::translateBoard(const t4Vector& offset)
{
    mBoardPose.translate(offset);
    updateModelPose();
}
#endif

// Turns the board pose about axis by angle (PSP name).
INCLUDE_ASM("fe/ferider", rotateBoard__8cFERiderRC8t4Vectorf);
#ifdef SKIP_ASM
void cFERider::rotateBoard(const t4Vector& axis, float angle)
{
    mBoardPose.rotate(axis, angle);
    updateModelPose();
}
#endif

// The skeleton pose position of a mapped bone (PSP name and signature).
INCLUDE_ASM("fe/ferider", getBonePosition__C8cFERider7tBoneID);
#ifdef SKIP_ASM
const t4Vector& cFERider::getBonePosition(tBoneID bone) const
{
    return mpAnimModel->SkelPoses[mBoneMap[bone]].P;
}
#endif

// Sets the skeleton pose position of a mapped bone (PSP name and signature).
INCLUDE_ASM("fe/ferider", setBonePosition__8cFERider7tBoneIDRC8t4Vector);
#ifdef SKIP_ASM
void cFERider::setBonePosition(tBoneID bone, const t4Vector& position)
{
    mpAnimModel->SkelPoses[mBoneMap[bone]].P = position;
}
#endif

// The skeleton pose rotation of a mapped bone (PSP name and signature).
INCLUDE_ASM("fe/ferider", getBoneQuaternion__C8cFERider7tBoneID);
#ifdef SKIP_ASM
const tQuaternion& cFERider::getBoneQuaternion(tBoneID bone) const
{
    return static_cast<const tQuaternion&>(mpAnimModel->SkelPoses[mBoneMap[bone]].Q);
}
#endif

// Sets the skeleton pose rotation of a mapped bone (PSP name and signature).
INCLUDE_ASM("fe/ferider", setBoneQuaternion__8cFERider7tBoneIDRC11tQuaternion);
#ifdef SKIP_ASM
void cFERider::setBoneQuaternion(tBoneID bone, const tQuaternion& rotation)
{
    mpAnimModel->SkelPoses[mBoneMap[bone]].Q = rotation;
}
#endif

// The body sequencer's current animation (PSP name).
INCLUDE_ASM("fe/ferider", getAnimID__8cFERider);
#ifdef SKIP_ASM
int cFERider::getAnimID()
{
    return mpRiderAnim->getCurrentAnimID(kSEQR_Body);
}
#endif

// How far through its animation the body sequencer is (PSP name).
INCLUDE_ASM("fe/ferider", getAnimPercent__8cFERider);
#ifdef SKIP_ASM
float cFERider::getAnimPercent()
{
    return mpRiderAnim->getCurrentAnimFramePercent(kSEQR_Body);
}
#endif

// Shows the equipped bolt-on parts of the rider's career record on the model (PSP name, by behaviour).
INCLUDE_ASM("fe/ferider", updateAnimModelParts__8cFERider);
#ifdef SKIP_ASM
void cFERider::updateAnimModelParts()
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

// The texture ID of the texture ref with this name, or -1 (PSP name from the class; the PSP inlines it).
INCLUDE_ASM("fe/ferider", getTextureID__8cFERiderPCc);
#ifdef SKIP_ASM
int cFERider::getTextureID(const char* name)
{
    for (int i = 0; i < mNumTextureRefs; i++) {
        if (strcmp(name, mTextureRefs[i].Name) == 0) {
            return mTextureRefs[i].TextureID;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/ferider", addTextureFile__8cFERiderPvb);
#ifdef SKIP_ASM
// Adds each image of a shape file as a texture under its shape name (PSP name from the class; the PSP inlines
// it). A name the
// rider already holds keeps its texture, which takes the new image data when replace is set.
void cFERider::addTextureFile(void* file, bool replace)
{
    int count = INLINESHAPE_count(file);
    tShapeImage* image = static_cast<tShapeFile*>(file)->ShapeImages;
    for (int i = 0; i < count; i++, image++) {
        SHAPE* shape = reinterpret_cast<SHAPE*>(static_cast<char*>(file) + image->Offset);
        char name[8] = "\0";
        SHAPE_name(file, i, name);
        int texture = getTextureID(name);
        if (texture >= 0) {
            if (replace) {
                cGraphicsMan::TheGraphicsMan->SetNewTextureData(texture, shape, true);
            }
        } else {
            strcpy(mTextureRefs[mNumTextureRefs].Name, name);
            mTextureRefs[mNumTextureRefs].TextureID = cGraphicsMan::TheGraphicsMan->AddTexture(
                shape, "charshp", static_cast<eGMTexLockType>(0), true, -1);
            mNumTextureRefs++;
        }
    }
}
#endif

INCLUDE_ASM("fe/ferider", func_0019FA78__8cFERiderP13cBEProfileLib);
#ifdef SKIP_ASM
// Releases the loaded texture file of every bolt-on that isn't of kind 6; mDoneLoadingTextures is set only when
// none of kind 6 is still loaded (unnamed: no PSP method fits). A null career means the rider's own.
void cFERider::func_0019FA78(cBEProfileLib* career)
{
    cBEBoltInterface* equipment =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    if (mProfileIndex >= 0 && mCharID >= 0) {
        if (!career) {
            career = equipment->func_0014AD28(mProfileIndex, mCharID);
        }
        bool done = true;
        int count = db->func_0014D988(mCharID);
        tUnknownCharBolt* bolt = db->func_0014D998(mCharID);
        for (int i = 0; i < count; i++, bolt++) {
            int index = career->Unknown288[bolt->BoltID];
            tBEProfileSlot* item = index >= 0 ? &career->Unknown290[index] : 0;
            int file = D_004A1968->func_0019CCE8(mProfileIndex, item->Unknown0);
            if (file >= 0) {
                if (bolt->Unknown02[1] != 6) {
                    files->func_0019DC20(mCharID, file);
                    D_004A1968->func_0019CD38(mProfileIndex, item->Unknown0, -1);
                } else {
                    done = false;
                }
            }
        }
        mDoneLoadingTextures = done;
    }
}
#endif

INCLUDE_ASM("fe/ferider", loadTextures__8cFERiderP13cBEProfileLibii);
#ifdef SKIP_ASM
// Requests the texture file of each equipped bolt-on not yet loaded, after releasing the others through
// func_0019FA78 (PSP name from the class; the PSP inlines it into init). unknown1 is unused.
void cFERider::loadTextures(cBEProfileLib* career, int unknown1, int unknown2)
{
    cBEBoltInterface* equipment =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    func_0019FA78(career);
    mDoneLoadingTextures = false;
    mDoneUpdatingModelParts = false;
    int count = db->func_0014D988(mCharID);
    tUnknownCharBolt* bolt = db->func_0014D998(mCharID);
    for (int i = 0; i < count; i++, bolt++) {
        int index = career->Unknown288[bolt->BoltID];
        tBEProfileSlot* item = index >= 0 ? &career->Unknown290[index] : 0;
        if (D_004A1968->func_0019CCE8(mProfileIndex, item->Unknown0) < 0 && item->isEquipped()) {
            char path[256];
            if (equipment->func_0014B988(mProfileIndex, mCharID, bolt, path)) {
                int file = files->func_0019DA10(mCharID, path, 11, unknown2, 1);
                D_004A1968->func_0019CD38(mProfileIndex, item->Unknown0, file);
            }
        }
    }
    files->func_0019E070(mCharID);
}
#endif

INCLUDE_ASM("fe/ferider", func_0019FD58__8cFERider);
#ifdef SKIP_ASM
// Once every equipped item's texture file has loaded, adds their textures (each file once) and releases the
// files (unnamed: no PSP method fits). True when all were in.
bool cFERider::func_0019FD58()
{
    if (mDoneLoadingTextures) {
        return true;
    }
    bool done = true;
    cBEBoltInterface* equipment =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cBEProfileLib* career = equipment->func_0014AD28(mProfileIndex, mCharID);
    int count = career->Unknown28C;
    tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    for (int i = 0; i < count; i++) {
        tBEProfileSlot* item = &career->Unknown290[i];
        int file = D_004A1968->func_0019CCE8(mProfileIndex, item->Unknown0);
        if (file >= 0 && !files->func_0019E238(mCharID, file)) {
            done = false;
        }
    }
    if (done) {
        int added[256];
        MEM_fill(added, 0, sizeof(added));
        tBEProfileSlot* slot = career->Unknown290;
        for (int i = 0; i < count; i++, slot++) {
            int file = D_004A1968->func_0019CCE8(mProfileIndex, slot->Unknown0);
            if (file >= 0) {
                if (files->func_0019E2B0(mCharID, file) && !added[file]) {
                    addTextureFile(files->func_0019E2B0(mCharID, file), slot->isEquipped());
                }
                added[file] = 1;
                files->func_0019DC20(mCharID, file);
                D_004A1968->func_0019CD38(mProfileIndex, slot->Unknown0, -1);
            }
        }
    }
    return done;
}
#endif

INCLUDE_ASM("fe/ferider", loadModels__8cFERiderP13cBEProfileLibP14tBEProfileSlotbi);
#ifdef SKIP_ASM
// Releases the model files of unequipped items (unless loadAll), then requests the model file of each item
// that needs one and has none: every item with loadAll, otherwise those equipped now and not in the matching
// entry of previous (when given). A new request clears mDoneLoadingModels and mCompiledModel (PSP name from the
// class; the PSP inlines it into init).
void cFERider::loadModels(cBEProfileLib* career, tBEProfileSlot* previous, bool loadAll, int unknown)
{
    int count = career->Unknown28C;
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    tBEProfileSlot* item = career->Unknown290;
    for (int i = 0; i < count; i++, item++) {
        if (!loadAll && !item->isEquipped()) {
            if (D_004A1968->func_0019CBE0(mProfileIndex, item->Unknown0) >= 0) {
                files->func_0019DC20(mCharID, D_004A1968->func_0019CBE0(mProfileIndex, item->Unknown0));
                D_004A1968->func_0019CC30(mProfileIndex, item->Unknown0, -1);
            }
        }
    }
    item = career->Unknown290;
    for (int i = 0; i < count; i++, item++) {
        if (D_004A1968->func_0019CBE0(mProfileIndex, item->Unknown0) < 0) {
            if (loadAll || (item->isEquipped() && (!previous || !previous->isEquipped()))) {
                tUnknownCharBolt* bolt = db->getBolt(mCharID, item->Unknown0);
                if (bolt->Unknown28) {
                    int file = files->func_0019DA10(mCharID, bolt->Unknown28, 8, unknown, 1);
                    D_004A1968->func_0019CC30(mProfileIndex, item->Unknown0, file);
                    mDoneLoadingModels = false;
                    mCompiledModel = false;
                } else {
                    D_004A1968->func_0019CC30(mProfileIndex, item->Unknown0, -1);
                }
            }
            if (previous) {
                previous++;
            }
        }
    }
    files->func_0019DF20(mCharID);
}
#endif

INCLUDE_ASM("fe/ferider", func_001A0100__8cFERider);
#ifdef SKIP_ASM
// Once every equipped item's model file has loaded, adds the model part each item names from its file and
// releases the files (unnamed: no PSP method fits). True when all were in.
// 98.47%: getBolt's index * 0x38 + base loads the table pointer after the multiply where retail loads it before
// (see docs/problematic_functions.md).
bool cFERider::func_001A0100()
{
    if (mDoneLoadingModels) {
        return true;
    }
    bool done = true;
    cBEBoltInterface* equipment =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cBEProfileLib* career = equipment->func_0014AD28(mProfileIndex, mCharID);
    int count = career->Unknown28C;
    tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    for (int i = 0; i < count; i++) {
        tBEProfileSlot* item = &career->Unknown290[i];
        int file = D_004A1968->func_0019CBE0(mProfileIndex, item->Unknown0);
        if (file >= 0 && !files->func_0019E238(mCharID, file)) {
            done = false;
        }
    }
    if (done) {
        for (int i = 0; i < count; i++) {
            tBEProfileSlot* slot = &career->Unknown290[i];
            int file = D_004A1968->func_0019CBE0(mProfileIndex, slot->Unknown0);
            if (file >= 0) {
                cMdfArchive archive;
                void* data = files->func_0019E2B0(mCharID, file);
                if (data) {
                    archive.attachConstArchive(data);
                }
                for (int j = i; j < count; j++, slot++) {
                    if (D_004A1968->func_0019CBE0(mProfileIndex, slot->Unknown0) == file) {
                        if (data) {
                            tUnknownCharBolt* bolt = cBEBoltInterface::func_0014BDB8()->getBolt(mCharID, slot->Unknown0);
                            if (bolt->Unknown18[0]) {
                                tMdfModelHeader* part = archive.getModelPart(bolt->Unknown18[0]);
                                if (part) {
                                    mpAnimModel->addModelPartLOD(0, part, bolt->Unknown01);
                                }
                            }
                        }
                        files->func_0019DC20(mCharID, file);
                        D_004A1968->func_0019CC30(mProfileIndex, slot->Unknown0, -1);
                    }
                }
            }
        }
    }
    return done;
}
#endif

// Has the character say its customise or select line once, clearing the flag (PSP name: the PSP's last cFERider
// method, last here too).
INCLUDE_ASM("fe/ferider", speak__8cFERider);
#ifdef SKIP_ASM
void cFERider::speak() {
    if (mCustomized) {
        cAudioInterface::bxAudio()->func_002A1778(mCharID);
        mCustomized = false;
    } else if (mSelected) {
        cAudioInterface::bxAudio()->func_002A16B0(mCharID);
        mSelected = false;
    }
}
#endif
