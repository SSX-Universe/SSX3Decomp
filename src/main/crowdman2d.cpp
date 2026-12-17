#include "common.h"
#include "replay/frameptr.h"
#include "main/crowdman2d.h"
#include "bx/memman.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "sound/ssxaudio.h"
#include "visualfx/crowdrender2d.h"
#include "render/graphicsman.h"
#include "world/chunkresolve.h"
#include "world/worldcache.h"
#include "util/objectinterface.h"

// The material the crowd meshes are drawn with; its texture is the current animation frame.
extern tMaterialRecord gCrowdMaterial;
extern const char D_0047B320[];

INCLUDE_ASM("main/crowdman2d", __11cCrowdMan2d);
#ifdef SKIP_ASM
cCrowdMan2d::cCrowdMan2d()
{
    TheCrowdMan2d = this;
    mRender = new (D_0047B320, 0x20000000, 0) cCrowdRender2D;
    mAnim = static_cast<cCrowdAnim2D*>(newCrowdAnim(mRender));
    int texture = mAnim->m_iCurrentFrameTexID;
    gCrowdMaterial.m_sTexture = texture;
    gCrowdMaterial.Unknown02[0] = -1;
    gCrowdMaterial.Unknown02[1] = -1;
    gCrowdMaterial.Unknown02[2] = -1;
    gCrowdMaterial.Unknown08 = 0;
    gCrowdMaterial.Unknown0C = 0x20000;
    gCrowdMaterial.m_TextureFlip.m_iTextureFlip = 0;
    reset();
}
#endif

INCLUDE_ASM("main/crowdman2d", _$_11cCrowdMan2d);
#ifdef SKIP_ASM
cCrowdMan2d::~cCrowdMan2d()
{
    removeAll();
    TheCrowdMan2d = 0;
    delete mAnim;
    delete static_cast<cCrowdRender2D*>(mRender);
}
#endif

INCLUDE_ASM("main/crowdman2d", reset__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::reset()
{
    mLevel = 0;
    MEM_fill(mAreas, 0, sizeof(mAreas));
    for (int i = 0; i < 128; i++) {
        mSlots[i].Id.m_uiRID = 0xFFFFFFFF;
        mAreas[i].Timer = BXrand() % 300 + 300;
    }
    mNextFlash = 0;
    MEM_fill(mFlashes, 0, sizeof(mFlashes));
}
#endif

INCLUDE_ASM("main/crowdman2d", removeAll__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::removeAll()
{
    for (int i = 0; i < 128; i++) {
        if (mSlots[i].Id != tCrowd2DSlot().Id) {
            clearSlot(i);
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", removeSection__11cCrowdMan2dUi);
#ifdef SKIP_ASM
void cCrowdMan2d::removeSection(unsigned int section)
{
    for (int i = 0; i < 128; i++) {
        if (mSlots[i].Id != tCrowd2DSlot().Id) {
            if (mSlots[i].Id.m_bfRID.m_uiSectionID == section) {
                clearSlot(i);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", clear__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::clear()
{
    removeAll();
    reset();
}
#endif

INCLUDE_ASM("main/crowdman2d", update__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::update()
{
    updateCrowdAnim(mAnim);
    int texture = mAnim->m_iCurrentFrameTexID;
    gCrowdMaterial.m_sTexture = texture;
    for (int i = 0; i < 40; i++) {
        if (mFlashes[i].Life > 0) {
            mFlashes[i].Life--;
        }
    }
    updateLevel();
}
#endif

INCLUDE_ASM("main/crowdman2d", updateLevel__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::updateLevel()
{
    int level = gSSXAudio->GetInstanceIntensity(0);
    if (level < 0) {
        level = -level;
    }
    if (level != mLevel) {
        int intensity = level > 0 ? level : 1;
        mLevel = level;
        mAnim->m_TargetState = intensity;
    }
    int step = mLevel * 10 + 4;
    for (int i = 0; i < 128; i++) {
        if (mSlots[i].Id.m_uiRID != 0xFFFFFFFF) {
            mAreas[i].Timer -= step;
            if (mAreas[i].Timer <= 0) {
                float x = frand(-1.0f, 1.0f);
                float y = frand(-1.0f, 1.0f);
                addFlash(mAreas[i].Center + mAreas[i].AxisX * x + mAreas[i].AxisY * y, 3);
                mAreas[i].Timer = BXrand() % 300 + 300;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", addFlash__11cCrowdMan2dRC8t4Vectori);
#ifdef SKIP_ASM
void cCrowdMan2d::addFlash(const t4Vector& position, int life)
{
    mFlashes[mNextFlash].Position = position;
    mFlashes[mNextFlash].Life = life;
    mNextFlash++;
    mNextFlash %= 40;
}
#endif

INCLUDE_ASM("main/crowdman2d", add__11cCrowdMan2dG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan2d::add(tResourceID id)
{
    for (int i = 0; i < 64; i++) {
        if (mSlots[i].Id == tCrowd2DSlot().Id) {
            setSlot(i, id);
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", remove__11cCrowdMan2dG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan2d::remove(tResourceID id)
{
    for (int i = 0; i < 64; i++) {
        if (mSlots[i].Id == id) {
            clearSlot(i);
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", setCrowdMaterial__11cCrowdMan2dG11tResourceIDii);
#ifdef SKIP_ASM
void cCrowdMan2d::setCrowdMaterial(tResourceID id, int mesh, int context)
{
    tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(id);
    if (instance != 0) {
        tModelRecord* model = instance->m_Model.m_pModel;
        tMaterialID* list = reinterpret_cast<tMaterialBlockRecord*>(instance->m_MaterialBlock)->m_Materials;
        tMeshHeirarchyRecord* meshes = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
        if (mesh < model->m_iNumMeshes) {
            tMeshRecord* record = meshes[mesh].m_Mesh.m_pMesh;
            if (context < record->m_iNumContexts) {
                list[record->m_pContexts[context].m_pContext->m_sMaterialIndex].m_pMaterial = &gCrowdMaterial;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", setSlot__11cCrowdMan2diG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan2d::setSlot(int slot, tResourceID id)
{
    mSlots[slot].Id = id;
    t4Vector corners[4];
    t3Vector verts[4];
    t2Vector uvs[4];
    tARGB colours[4];
    cGraphicsMan* graphics = GrMan;
    tInstanceRecord* instance = cWorld::getTheWorld()->getInstanceResource(id);
    graphics->GetMeshQuad(instance, 0, verts, uvs, colours);
    for (int i = 0; i < 4; i++) {
        corners[i] = instance->m_fmTransform * t4Vector(verts[i], 1.0f);
    }
    float edge = 0.45f;
    mAreas[slot].Center = corners[0] + (corners[3] - corners[0]) * 0.5f;
    float height = 150.0f;
    mAreas[slot].AxisX = (corners[2] - corners[0]) * edge;
    mAreas[slot].AxisY = (corners[1] - corners[0]) * edge;
    mAreas[slot].Center += t4Vector(0.0f, 0.0f, height, 0.0f);
}
#endif

INCLUDE_ASM("main/crowdman2d", clearSlot__11cCrowdMan2di);
#ifdef SKIP_ASM
void cCrowdMan2d::clearSlot(int slot)
{
    mSlots[slot] = tCrowd2DSlot();
}
#endif

INCLUDE_ASM("main/crowdman2d", renderFlashes__11cCrowdMan2d);
#ifdef SKIP_ASM
// Draws each live flash as a 100 x 100 white sprite of effect texture 65; the draw state is set up before the first
// one and popped after the loop.
void cCrowdMan2d::renderFlashes()
{
    cGraphicsMan* graphics = GrMan;
    int started = 0;
    t2Vector uv0(0.0f, 0.0f);
    t2Vector uv1(1.0f, 1.0f);
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    t2Vector size(100.0f, 100.0f);
    for (int i = 0; i < 40; i++) {
        if (mFlashes[i].Life > 0) {
            if (!started) {
                started = 1;
                graphics->PushDrawState();
                *graphics->CurrentDrawState() = sDrawState::s_defaultDrawState;
                graphics->SetTexture(graphics->getEffectTexMap(65), 0);
                graphics->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV, 0);
                graphics->SetDepthMask(GM_ZMASK_ON);
                graphics->SetPixelTest(GM_DEPTH_GREATER, GM_ATEST_NONE, 0x14);
                graphics->SetAlphaSort(GM_SORT_TRANSPARENT, 0);
                graphics->SetDrawLayer(4);
                graphics->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE);
            }
            graphics->DrawSprite(mFlashes[i].Position, size, uv0, uv1, colour);
        }
    }
    if (started) {
        graphics->PopDrawState();
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", writeToReplayFrame__11cCrowdMan2dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan2d::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(mSlots), sizeof(mSlots));
}
#endif

INCLUDE_ASM("main/crowdman2d", readFromReplayFrame__11cCrowdMan2dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan2d::readFromReplayFrame(cReplayFramePtr* data)
{
    removeAll();
    reset();
    tCrowd2DSlot slots[128];
    data->read(reinterpret_cast<char*>(slots), sizeof(slots));
    for (int i = 0; i < 128; i++) {
        if (slots[i].Id.m_uiRID != 0xFFFFFFFF) {
            setSlot(i, slots[i].Id);
        }
    }
}
#endif

INCLUDE_RODATA("main/crowdman2d", D_0047B320);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cCrowdMan2d* TheCrowdMan2d = 0;
#endif
