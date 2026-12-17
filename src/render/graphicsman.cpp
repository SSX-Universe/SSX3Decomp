#include "common.h"
#include "render/graphicsman.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "ai/rideranim.h"
#include "shape.h"
#include "string.h"
#include "render/mdfblendedmatrix.h"
#include "bx/memman.h"
#include "bx/appman.h"
#include "synctask.h"
#include "thread.h"
#include "object/instancenode.h"
#include "util/menu.h"
#include "argb.h"
#include "ui/uivector.h"
#include "object/flagnode.h"
#include "render/garbageman.h"
#include "render/plants.h"
#include "visualfx/transitionman.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A41A0[] = "charshp";
#endif

INCLUDE_ASM("render/graphicsman", __12cGraphicsMan);
#ifdef SKIP_ASM
cGraphicsMan::cGraphicsMan()
{
    mSkipNextPageFlip = false;
    GrMan = this;

    sTextureState::initDefaults();
    sDrawState::initDefaults();
    for (int i = 0; i < kDrawStateStackSize; i++) {
        m_drawStateStack[i].SetDefaults();
    }
    m_pCurrentDrawState = &m_drawStateStack[0];

    m_screenOffset = t2Vector::Zero;
    m_AIUpdatesPerRender = 0;
    MEM_fill(m_EffectTexMap, 0xFFFFFFFF, sizeof(m_EffectTexMap));
    mFarPlane = 0.0f;
    mNumViews = 1;
    mViewIndex = 0;
    m_blendedMatrixHistory = 0;
    m_blendedMatrixHistorySize = 0;
}
#endif

INCLUDE_ASM("render/graphicsman", _$_12cGraphicsMan);
#ifdef SKIP_ASM
cGraphicsMan::~cGraphicsMan()
{
    GrMan = 0;
}
#endif

INCLUDE_ASM("render/graphicsman", ForceActiveDrawState__12cGraphicsManRC10sDrawState);
#ifdef SKIP_ASM
void cGraphicsMan::ForceActiveDrawState(const sDrawState& state)
{
    // Every bit of the active state is made different from the new one, so all of it is sent.
    const int* bits = reinterpret_cast<const int*>(&state);
    for (int i = 0; i < 4; i++) {
        reinterpret_cast<int*>(&m_activeDrawState)[i] = ~bits[i];
    }
    for (unsigned int i = 0; i < 2; i++) {
        m_activeDrawState.m_textureState.m_texid[i] = 0x7FFF;
    }
    SetActiveDrawState(state);
}
#endif

INCLUDE_ASM("render/graphicsman", SetTextureRefs__12cGraphicsManiPC11tTextureRef);
#ifdef SKIP_ASM
void cGraphicsMan::SetTextureRefs(int count, const tTextureRef* refs)
{
    mNumTexRefs = count;
    MEM_copy(mTexRefs, refs, count * sizeof(tTextureRef));
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cGraphicsMan* cGraphicsMan::TheGraphicsMan = 0;
#endif

INCLUDE_ASM("render/graphicsman", GetTextureID__12cGraphicsManPc);
#ifdef SKIP_ASM
// Looks the first 4 characters of name up in the texture refs; a new name gets a ref, and its texture is added from
// the first texture file that has a shape of that name (-1 if none does).
int cGraphicsMan::GetTextureID(char* name)
{
    char shortName[0x10];
    char* src = name;
    if (*src != 0) {
        char* dest = shortName;
        do {
            *dest++ = *src++;
        } while (*src != 0 && src - name < 4);
    }
    shortName[src - name] = 0;
    for (int i = 0; i < mNumTexRefs; i++) {
        if (strcmp(shortName, mTexRefs[i].Name) == 0) {
            return mTexRefs[i].TextureID;
        }
    }
    strcpy(mTexRefs[mNumTexRefs].Name, shortName);
    for (int file = 0; file < mNumTextureFiles; file++) {
        SHAPE* shape = SHAPE_locatez(const_cast<char*>(mTextureFiles[file]), mTexRefs[mNumTexRefs].Name);
        if (shape) {
            mTexRefs[mNumTexRefs].TextureID = AddTexture(shape, "charshp", GM_TEXTYPE_DYNAMIC, true, -1);
            return mTexRefs[mNumTexRefs++].TextureID;
        }
    }
    mTexRefs[mNumTexRefs].TextureID = -1;
    return mTexRefs[mNumTexRefs++].TextureID;
}
#endif

INCLUDE_ASM("render/graphicsman", InitTextureFiles__12cGraphicsManiPPCc);
#ifdef SKIP_ASM
void cGraphicsMan::InitTextureFiles(int numFiles, const char** files)
{
    mTextureFiles = files;
    mNumTextureFiles = numFiles;
    mNumTexRefs = 0;
}
#endif

INCLUDE_ASM("render/graphicsman", ResetBlendedMatrixHistory__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::ResetBlendedMatrixHistory()
{
    if (m_blendedMatrixHistory) {
        delete[] m_blendedMatrixHistory;
    }
    m_blendedMatrixHistory = 0;
    m_blendedMatrixHistorySize = 0;
}
#endif

INCLUDE_ASM("render/graphicsman", AddBlendedMatrix__12cGraphicsManR17tMdfBlendedMatrix);
#ifdef SKIP_ASM
void cGraphicsMan::AddBlendedMatrix(tMdfBlendedMatrix& matrix)
{
    if (!m_blendedMatrixHistory) {
        // 512 matrices followed by three weights for each.
        m_blendedMatrixHistory =
            reinterpret_cast<tMdfBlendedMatrix*>(new ("BlendedMatrixHistory", 0x100, 0) char[0x3000]);
        tMdfBlendedMatrixComponent* components =
            reinterpret_cast<tMdfBlendedMatrixComponent*>(m_blendedMatrixHistory + 512);
        for (int i = 0; i < 512; i++) {
            m_blendedMatrixHistory[i].m_matrixList = components;
            components += 3;
        }
    }
    tMdfBlendedMatrix* entry = m_blendedMatrixHistory;
    for (int i = 0; i < m_blendedMatrixHistorySize; i++, entry++) {
        if (isSameBlendedMatrix(entry, &matrix, 10, 20, 20)) {
            for (int j = 0; j < entry->m_iNumMatrices; j++) {
                matrix.m_matrixList[j].m_iWeight = entry->m_matrixList[j].m_iWeight;
            }
            return;
        }
    }
    m_blendedMatrixHistory[m_blendedMatrixHistorySize].m_iNumMatrices = matrix.m_iNumMatrices;
    for (int j = 0; j < matrix.m_iNumMatrices; j++) {
        m_blendedMatrixHistory[m_blendedMatrixHistorySize].m_matrixList[j] = matrix.m_matrixList[j];
    }
    m_blendedMatrixHistorySize++;
}
#endif

// A component's matrix id and part id as one halfword: retail compares the two bytes with a single lhu.
static inline unsigned short componentKey(const tMdfBlendedMatrixComponent* c)
{
    return *(const unsigned short*)&c->m_iMatrixId;
}

static inline int AbsInt(int v)
{
    return v < 0 ? -v : v;
}

INCLUDE_ASM("render/graphicsman", isSameBlendedMatrix__FPC17tMdfBlendedMatrixT0iii);
#ifdef SKIP_ASM
// Whether two blended matrices (a count and up to three weight/id components) name the same matrices with weights
// within the tolerances. The counts and first ids must be equal; count 1 matches when the first weights are equal and
// count 2 when the first weights, second ids and second weights are. Otherwise the second and third components are
// compared in order, or crosswise when their ids are swapped. (An inexact count 1 or 2 falls into this test and reads
// components such a record does not have.)
bool isSameBlendedMatrix(const tMdfBlendedMatrix* a, const tMdfBlendedMatrix* b, int tolerance0, int tolerance1,
                   int tolerance2)
{
    if (a->m_iNumMatrices == b->m_iNumMatrices &&
        componentKey(&a->m_matrixList[0]) == componentKey(&b->m_matrixList[0])) {
        switch (a->m_iNumMatrices) {
        case 1:
            if (a->m_matrixList[0].m_iWeight == b->m_matrixList[0].m_iWeight) {
                return true;
            }
            break;
        case 2:
            if (a->m_matrixList[0].m_iWeight == b->m_matrixList[0].m_iWeight &&
                componentKey(&a->m_matrixList[1]) == componentKey(&b->m_matrixList[1]) &&
                a->m_matrixList[1].m_iWeight == b->m_matrixList[1].m_iWeight) {
                return true;
            }
            break;
        case 3:
            break;
        default:
            return false;
        }
        if (componentKey(&a->m_matrixList[1]) == componentKey(&b->m_matrixList[1]) &&
            componentKey(&a->m_matrixList[2]) == componentKey(&b->m_matrixList[2])) {
            if (AbsInt(a->m_matrixList[0].m_iWeight - b->m_matrixList[0].m_iWeight) <= tolerance0 &&
                AbsInt(a->m_matrixList[1].m_iWeight - b->m_matrixList[1].m_iWeight) <= tolerance1 &&
                AbsInt(a->m_matrixList[2].m_iWeight - b->m_matrixList[2].m_iWeight) <= tolerance2) {
                return true;
            }
        } else if (componentKey(&a->m_matrixList[2]) == componentKey(&b->m_matrixList[1]) &&
                   componentKey(&a->m_matrixList[1]) == componentKey(&b->m_matrixList[2])) {
            if (AbsInt(a->m_matrixList[0].m_iWeight - b->m_matrixList[0].m_iWeight) <= tolerance0 &&
                AbsInt(a->m_matrixList[2].m_iWeight - b->m_matrixList[1].m_iWeight) <= tolerance1 &&
                AbsInt(a->m_matrixList[1].m_iWeight - b->m_matrixList[2].m_iWeight) <= tolerance2) {
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("render/graphicsman", FlushRenderer__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::FlushRenderer()
{
    while (!IsRenderIdle()) {
        cAppMan::getAppMan()->prepause();
        SYNCTASK_run(0);
        THREAD_yield(0);
        cAppMan::getAppMan()->postpause();
    }
}
#endif

INCLUDE_ASM("render/graphicsman", RenderModel__12cGraphicsManPC15tInstanceRecordPC8t4MatrixT2i);
#ifdef SKIP_ASM
// Draws the instance with its own material block and transform, fully opaque.
void cGraphicsMan::RenderModel(const tInstanceRecord* instance, const t4Matrix* animMats, const t4Matrix* textureMat,
                               int flags)
{
    RenderModel(instance, reinterpret_cast<tMaterialBlockRecord*>(instance->m_MaterialBlock), instance->m_fmTransform,
                1.0f, animMats, textureMat, flags);
}
#endif

INCLUDE_ASM("render/graphicsman", RenderIndexedTriList__12cGraphicsManiiPCUcPC8t3VectorPC8t2VectorPC5tARGBRC8t3Vector);
#ifdef SKIP_ASM
// A component read through a reference (the PSP's t2vect::x() and y() return float&; no PS2 source name).
static inline const float& component(const float& value)
{
    return value;
}

// Draws an indexed triangle list one triangle at a time as a three-vertex strip. Each vertex is the indexed position
// moved by offset, with the indexed colour halved and the indexed texture coordinates (0, 0 without uvs).
void cGraphicsMan::RenderIndexedTriList(int numTriangles, int numVertices, const unsigned char* triangles,
                                        const t3Vector* positions, const t2Vector* uvs, const tARGB* colours,
                                        const t3Vector& offset)
{
    tBxVertex verts[3];
    verts[2].one = 1.0f;
    verts[1].one = 1.0f;
    verts[0].one = 1.0f;
    if (uvs) {
        for (int i = 0; i < numTriangles; i++) {
            for (int j = 0; j < 3; j++) {
                int index = triangles[j];
                verts[j].p = t4Vector(positions[index] + offset, 1.0f);
                verts[j].a = static_cast<int>(colours[index].A * 0.5f);
                verts[j].r = static_cast<int>(colours[index].R * 0.5f);
                verts[j].g = static_cast<int>(colours[index].G * 0.5f);
                verts[j].b = static_cast<int>(colours[index].B * 0.5f);
                verts[j].u = component(uvs[index].x);
                verts[j].v = component(uvs[index].y);
            }
            triangles += 3;
            DrawMenuStrip(3, verts, 0);
        }
    } else {
        for (int i = 0; i < numTriangles; i++) {
            for (int j = 0; j < 3; j++) {
                int index = triangles[j];
                verts[j].p = t4Vector(positions[index] + offset, 1.0f);
                verts[j].a = static_cast<int>(colours[index].A * 0.5f);
                verts[j].r = static_cast<int>(colours[index].R * 0.5f);
                verts[j].g = static_cast<int>(colours[index].G * 0.5f);
                verts[j].b = static_cast<int>(colours[index].B * 0.5f);
                verts[j].one = 1.0f;
                verts[j].u = 0.0f;
                verts[j].v = 0.0f;
            }
            triangles += 3;
            DrawMenuStrip(3, verts, 0);
        }
    }
}
#endif

INCLUDE_ASM("render/graphicsman", update__12cGraphicsMan);
#ifdef SKIP_ASM
// The base class's empty update (PSP cGraphicsMan::update); cPS2GraphicsMan::update calls it.
void cGraphicsMan::update() {}
#endif

INCLUDE_ASM("render/graphicsman", UploadTextures__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::UploadTextures()
{
    PlatformUploadTextures();
}
#endif

INCLUDE_ASM("render/graphicsman", PurgeTextures__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::PurgeTextures()
{
    PlatformPurgeTextures();
}
#endif

INCLUDE_ASM("render/graphicsman", RenderSpline__12cGraphicsManRC8t4MatrixRC5tARGBi);
#ifdef SKIP_ASM
// The vector times the matrix (a VU0 multiply: the four rows scaled by x, y, z and w and summed).
static inline t4Vector MultiplyMatrix(const t4Matrix* m, const t4Vector& v)
{
    t4Vector r;
    __asm__("lqc2         $vf8, %1
"
            "lqc2         $vf4, 0x0(%2)
"
            "lqc2         $vf5, 0x10(%2)
"
            "lqc2         $vf6, 0x20(%2)
"
            "lqc2         $vf7, 0x30(%2)
"
            "vmulax.xyzw  ACC, $vf4, $vf8x
"
            "vmadday.xyzw ACC, $vf5, $vf8y
"
            "vmaddaz.xyzw ACC, $vf6, $vf8z
"
            "vmaddw.xyzw  $vf12, $vf7, $vf8w
"
            "sqc2         $vf12, %0
"
            : "=m"(r)
            : "m"(v), "r"(m)
            : "memory");
    return r;
}

// Draws a cubic as a strip of count points through RenderLineStrip: point i is (t^3, t^2, t, 1) times the matrix at
// t = i / (count - 1), all with texture coordinates (0, 0, 1) and the colour scaled by 128 (devvy: RenderSpline).
void cGraphicsMan::RenderSpline(const t4Matrix& matrix, const tARGB& colour, int count)
{
    float step = 1.0f / ((float)count - 1.0f);
    int red = (int)(colour.R * 128.0f);
    int green = (int)(colour.G * 128.0f);
    int blue = (int)(colour.B * 128.0f);
    int alpha = (int)(colour.A * 128.0f);
    float t = 0.0f;
    t4Vector pos;
    tBxVertex verts[20];
    for (int i = 0; i < count; i++) {
        float t2 = t * t;
        pos = MultiplyMatrix(&matrix, t4Vector(t * t2, t2, t, 1.0f));
        verts[i].u = 0.0f;
        verts[i].v = 0.0f;
        verts[i].one = 1.0f;
        verts[i].r = red;
        verts[i].g = green;
        verts[i].b = blue;
        verts[i].a = alpha;
        verts[i].p = pos;
        t += step;
    }
    RenderLineStrip(count, reinterpret_cast<const tBxVertex*>(verts), 0);
}
#endif

INCLUDE_ASM("render/graphicsman", DeleteGridMesh__12cGraphicsManP9cGridMesh);
#ifdef SKIP_ASM
void cGraphicsMan::DeleteGridMesh(cGridMesh* mesh)
{
    mesh->Trash();
}
#endif

INCLUDE_ASM("render/graphicsman", CreateScreenGrabTexture__12cGraphicsManR17tScreenGrabHandleUiUi);
#ifdef SKIP_ASM
// The base graphics manager makes no texture: the handle is left empty (PSP name).
void cGraphicsMan::CreateScreenGrabTexture(tScreenGrabHandle& handle, unsigned int width, unsigned int height)
{
    handle.mMemory = 0;
    handle.mTextureId = -1;
}
#endif

INCLUDE_ASM("render/graphicsman", Trash__11cGarbageMan);
#ifdef SKIP_ASM
void cGarbageMan::Trash()
{
    mNext = mCan[mCurCan];
    mCan[mCurCan] = this;
}
#endif

INCLUDE_ASM("render/graphicsman", Update__11cGarbageMan);
#ifdef SKIP_ASM
void cGarbageMan::Update()
{
    mCurCan = (mCurCan + 1) % 4;
    cGarbageMan* garbage = mCan[mCurCan];
    while (garbage != 0) {
        cGarbageMan* next = garbage->mNext;
        delete garbage;
        garbage = next;
    }
    mCan[mCurCan] = 0;
}
#endif

INCLUDE_ASM("render/graphicsman", Purge__11cGarbageMan);
#ifdef SKIP_ASM
void cGarbageMan::Purge()
{
    for (int i = 3; i >= 0; i--) {
        Update();
    }
}
#endif

INCLUDE_ASM("render/graphicsman", DeformMeshMatrix__12cGraphicsManR8t4Matrix);
#ifdef SKIP_ASM
void cGraphicsMan::DeformMeshMatrix(t4Matrix& matrix)
{
    if (m_isInNIS[eRSCamera0]) {
        matrix = cPlants::getDeformationMatrix(matrix.getOffset()) * matrix;
    }
}
#endif

INCLUDE_ASM("render/graphicsman", spreadBits__FUi);
#ifdef SKIP_ASM
#define SPREAD(x, shift, mask) ((((x) | ((x) << (shift))) & (mask)))
// Spreads the 8 bits of the argument to the even bit positions of a 16-bit value (Morton interleave step).
unsigned int spreadBits(unsigned int x)
{
    unsigned int a = x & 0xFF;
    unsigned int b = SPREAD(a, 4, 0xF0F);
    unsigned int c = SPREAD(b, 2, 0x3333);
    return SPREAD(c, 1, 0x5555);
}
#endif

INCLUDE_ASM("render/graphicsman", interleaveBits__FUsUs);
#ifdef SKIP_ASM
unsigned int spreadBits(unsigned int x);

// Interleaves the low bytes of x and y into a 16-bit Morton code (x in the even bits, y in the odd bits).
unsigned int interleaveBits(unsigned short x, unsigned short y)
{
    return spreadBits(x) | (spreadBits(y) << 1);
}
#endif

INCLUDE_RODATA("render/graphicsman", D_00492638);

INCLUDE_RODATA("render/graphicsman", D_00492650);

INCLUDE_RODATA("render/graphicsman", D_00492670);

INCLUDE_RODATA("render/graphicsman", D_00492690);

