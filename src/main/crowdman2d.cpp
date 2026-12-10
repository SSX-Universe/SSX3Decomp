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
    mRender = func_002DB6D8(operator new(0x10, D_0047B320, 0x20000000, 0));
    mAnim = static_cast<tUnknownCrowdAnim2D*>(func_002DB980(mRender));
    int texture = mAnim->Unknown10;
    gCrowdMaterial.m_sTexture = texture;
    gCrowdMaterial.Unknown02[0] = -1;
    gCrowdMaterial.Unknown02[1] = -1;
    gCrowdMaterial.Unknown02[2] = -1;
    gCrowdMaterial.Unknown08 = 0;
    gCrowdMaterial.Unknown0C = 0x20000;
    gCrowdMaterial.m_TextureFlip.m_iTextureFlip = 0;
    func_002292E0();
}
#endif

INCLUDE_ASM("main/crowdman2d", _$_11cCrowdMan2d);
#ifdef SKIP_ASM
cCrowdMan2d::~cCrowdMan2d()
{
    func_00229398();
    TheCrowdMan2d = 0;
    delete mAnim;
    if (mRender != 0) {
        func_002DB700(mRender, 3);
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", func_002292E0__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::func_002292E0()
{
    mLevel = 0;
    MEM_fill(mAreas, 0, sizeof(mAreas));
    for (int i = 0; i < 128; i++) {
        mSlots[i].Id.m_ID = 0xFFFFFFFF;
        mAreas[i].Timer = BXrand() % 300 + 300;
    }
    mNextFlash = 0;
    MEM_fill(mFlashes, 0, sizeof(mFlashes));
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229398__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229398()
{
    for (int i = 0; i < 128; i++) {
        if (mSlots[i].Id != tUnknownCrowd2DSlot().Id) {
            func_00229B90(i);
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229408__11cCrowdMan2dUi);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229408(unsigned int section)
{
    for (int i = 0; i < 128; i++) {
        if (mSlots[i].Id != tUnknownCrowd2DSlot().Id) {
            if (mSlots[i].Id.m_Section == section) {
                func_00229B90(i);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229498__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229498()
{
    func_00229398();
    func_002292E0();
}
#endif

INCLUDE_ASM("main/crowdman2d", func_002294C8__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::func_002294C8()
{
    func_002DBAC0(mAnim);
    int texture = mAnim->Unknown10;
    gCrowdMaterial.m_sTexture = texture;
    for (int i = 0; i < 40; i++) {
        if (mFlashes[i].Life > 0) {
            mFlashes[i].Life--;
        }
    }
    func_00229530();
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229530__11cCrowdMan2d);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229530()
{
    int level = gSSXAudio->func_002A77C8(0);
    if (level < 0) {
        level = -level;
    }
    if (level != mLevel) {
        int intensity = level > 0 ? level : 1;
        mLevel = level;
        mAnim->Unknown00 = intensity;
    }
    int step = mLevel * 10 + 4;
    for (int i = 0; i < 128; i++) {
        if (mSlots[i].Id.m_ID != 0xFFFFFFFF) {
            mAreas[i].Timer -= step;
            if (mAreas[i].Timer <= 0) {
                float x = frand(-1.0f, 1.0f);
                float y = frand(-1.0f, 1.0f);
                func_00229738(mAreas[i].Center + mAreas[i].AxisX * x + mAreas[i].AxisY * y, 3);
                mAreas[i].Timer = BXrand() % 300 + 300;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229738__11cCrowdMan2dRC8t4Vectori);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229738(const t4Vector& position, int life)
{
    mFlashes[mNextFlash].Position = position;
    mFlashes[mNextFlash].Life = life;
    mNextFlash++;
    mNextFlash %= 40;
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229788__11cCrowdMan2dG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229788(tResourceID id)
{
    for (int i = 0; i < 64; i++) {
        if (mSlots[i].Id == tUnknownCrowd2DSlot().Id) {
            func_00229910(i, id);
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", func_002297D8__11cCrowdMan2dG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan2d::func_002297D8(tResourceID id)
{
    for (int i = 0; i < 64; i++) {
        if (mSlots[i].Id == id) {
            func_00229B90(i);
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229820__11cCrowdMan2dG11tResourceIDii);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229820(tResourceID id, int mesh, int context)
{
    tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(id);
    if (instance != 0) {
        tModelRecord* model = instance->m_pModel;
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

INCLUDE_ASM("main/crowdman2d", func_00229910__11cCrowdMan2diG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229910(int slot, tResourceID id)
{
    mSlots[slot].Id = id;
    t4Vector corners[4];
    t3Vector verts[4];
    t2Vector uvs[4];
    tARGB colours[4];
    cGraphicsMan* graphics = D_004A5B80;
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

INCLUDE_ASM("main/crowdman2d", func_00229B90__11cCrowdMan2di);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229B90(int slot)
{
    mSlots[slot] = tUnknownCrowd2DSlot();
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229BA8__11cCrowdMan2d);
#ifdef SKIP_ASM
// 73.13%: same calls and draw-state writes; GCC hoists different constants out of the loop, see
// docs/problematic_functions.md.
// Draws each live flash as a 100 x 100 white sprite of effect texture 65; the draw state is set up before the first
// one and popped after the loop.
void cCrowdMan2d::func_00229BA8()
{
    cGraphicsMan* graphics = D_004A5B80;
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
                graphics->SetDrawState(sDrawState::s_defaultDrawState);
                graphics->SetTexture(graphics->getEffectTexMap(65), 0);
                graphics->SetTextureClamp(3);
                graphics->SetDepthMask(1);
                graphics->SetPixelTest(0, 0, 0x14);
                graphics->SetAlphaSort(1, 0);
                graphics->SetDrawLayer(4);
                graphics->SetBlendMode(7);
            }
            graphics->DrawSprite(mFlashes[i].Position, size, uv0, uv1, colour);
        }
    }
    if (started) {
        graphics->PopDrawState();
    }
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229E20__11cCrowdMan2dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229E20(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(mSlots), sizeof(mSlots));
}
#endif

INCLUDE_ASM("main/crowdman2d", func_00229E58__11cCrowdMan2dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229E58(cReplayFramePtr* data)
{
    func_00229398();
    func_002292E0();
    tUnknownCrowd2DSlot slots[128];
    data->read(reinterpret_cast<char*>(slots), sizeof(slots));
    for (int i = 0; i < 128; i++) {
        if (slots[i].Id.m_ID != 0xFFFFFFFF) {
            func_00229910(i, slots[i].Id);
        }
    }
}
#endif

INCLUDE_RODATA("main/crowdman2d", D_0047B320);

