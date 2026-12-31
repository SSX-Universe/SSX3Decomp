#include "common.h"
#include "render/vifpacket.h"
#include "vu0micro.h"

#include "eamath.h"

INCLUDE_ASM("render/vifpacket", buildSinTable__FPf);
#ifdef SKIP_ASM
// Fills a table of 640 sine values, 512 steps to a turn (unnamed); returns the table.
float* buildSinTable(float* table)
{
    for (int i = 0; i < 640; i++) {
        table[i] = EA::Math::fSin(i * 0.012271846f);
    }
    return table;
}
#endif

INCLUDE_ASM("render/vifpacket", openUnpack__10cDMABufferiiii);
#ifdef SKIP_ASM
void cDMABuffer::openUnpack(int writeLength, int cycleLength, int format, int vuAddr)
{
    char* ptr = m_dmabuffer;
    UnpackStart = ptr;
    m_mode = 1;
    m_cyclelength = cycleLength;
    VuAddr = vuAddr;
    m_writelength = writeLength;
    m_unpackformattype = format;
    UseTops = vuAddr != 0;
    m_dmabuffer = ptr + 0x10;
}
#endif

INCLUDE_ASM("render/vifpacket", closeUnpack__10cDMABufferi);
#ifdef SKIP_ASM
// The STCYCL/UNPACK word pair's second word: the VU address (low 16 bits), the element count, the FLG bit when the
// address was nonzero and the format, as the high word.
static inline long PackUnpackWord(int vuAddr, int count, int useTops, int format, int flagBit)
{
    return (long)(vuAddr | ((count << 16) | (useTops ? flagBit : 0)) | ((format | 0x60) << 24)) << 32;
}

// Closes the unpack block openUnpack opened: writes its STCYCL and UNPACK codes at the block start. A negative count
// takes the element count from the bytes written since the start (less the 16 byte header) divided by the format's
// element size, then scaled by the larger over the smaller of the cycle lengths (devvy: vifPacket_closeUnpack).
void cDMABuffer::closeUnpack(int count)
{
    int n;
    int requested = count;
    if (requested < 0) {
        n = m_dmabuffer - UnpackStart - 16;
        switch (m_unpackformattype) {
        case 0:
            n /= 4;
            break;
        case 1:
            n /= 2;
            break;
        case 4:
            n /= 8;
            break;
        case 5:
            n /= 4;
            break;
        case 6:
            n /= 2;
            break;
        case 8:
            n /= 12;
            break;
        case 9:
            n /= 6;
            break;
        case 10:
            n /= 3;
            break;
        case 12:
            n /= 16;
            break;
        case 13:
            n /= 8;
            break;
        case 14:
            n /= 4;
            break;
        case 15:
            n /= 2;
            break;
        }
        int low = m_writelength < m_cyclelength ? m_writelength : m_cyclelength;
        int high = m_cyclelength < m_writelength ? m_writelength : m_cyclelength;
        n = n / low * high;
    } else {
        n = requested;
    }
    n &= 0xFF;
    m_mode = 0;
    *(long*)UnpackStart = (long)(m_cyclelength | (m_writelength << 8) | 0x1000000) << 32;
    long* unpackWord = (long*)(UnpackStart + 8);
    *unpackWord = PackUnpackWord(VuAddr, n, UseTops, m_unpackformattype, 0x8000);
}
#endif

INCLUDE_ASM("render/vifpacket", func_00393008__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_00393008(const char* format, ...)
{
    return format;
}
#endif

#include "confman/cfm_def.h"
#include "confman/cfm_sav.h"
#include "render/graphicsman.h"
#include "render/irradiance.h"
#include "render/plants.h"
#include "render/depthfog.h"
#include "render/ps2scratchpad.h"
#include "render/snowfalltoggles.h"
#include "visualfx/splashfx.h"
#include "bx/bxutil.h"
#include "eamath.h"
#include "render/vu0patch.h"
#include "animation/animsequencer.h"
#include "render/tube.h"
#include "bx/bxvertex.h"
#include "visualfx/avalanche.h"

#ifdef SKIP_ASM
// The draw state field masks (PSP names: DS_x_MASK(int) gives the bits of field x set to a value; the masks are
// globals filled in at start-up). The PS2 has no fog field.
static inline int DS_CULL_MASK(int elementid) { return elementid & 0x3; }
static inline int DS_CLAMP_MASK(int elementid) { return (elementid << 2) & 0xC; }
static inline int DS_STENCILENABLE_MASK(int elementid) { return elementid & 0; }
static inline int DS_STENCILTEST_MASK(int elementid) { return elementid & 0; }
static inline int DS_STENCILOP_MASK(int elementid) { return elementid & 0; }
static inline int DS_STENCILREF_MASK(int elementid) { return elementid & 0; }
static inline int DS_STENCILMASK_MASK(int elementid) { return elementid & 0; }
static inline int DS_ZWRITE_MASK(int elementid) { return (elementid << 22) & 0x400000; }
static inline int DS_ABLEND_MASK(int elementid) { return (elementid << 2) & 0x7C; }
static inline int DS_CONSTCOLOUR_MASK(int elementid) { return elementid & 0; }
static inline int DS_ASORT_MASK(int elementid) { return elementid & 0x3; }
static inline int DS_ALPHASORTKEY_MASK(int elementid) { return (elementid << 10) & 0x1FFFFC00; }
static inline int DS_LAYER_MASK(int elementid) { return (elementid << 5) & 0x3E0; }
static inline int DS_VIFCODESTATE_MASK(int elementid) { return (elementid << 6) & 0x3C0; }
static inline int DS_VIFCODEINIT_MASK(int elementid) { return (elementid << 10) & 0xC00; }
static inline int DS_ALPHAFIX_MASK(int elementid) { return (elementid << 12) & 0xFF000; }
static inline int DS_VIEWPORT_MASK(int elementid) { return elementid & 0x1F; }
static inline int DS_COLOURWRITEENABLE_MASK(int elementid) { return elementid & 0; }
static inline int DS_BLENDOP_MASK(int elementid) { return elementid & 0; }
static inline int DS_DMADATAPTR_MASK(int elementid) { return elementid & 0x3FFFFFFF; }
static inline int DS_SHADER_MASK(int elementid) { return elementid & 0; }
static inline int DS_YUVENABLE_MASK(int elementid) { return elementid & 0; }

int DS_CULL_MASKf = DS_CULL_MASK(-1);
int DS_CLAMP_MASKf = DS_CLAMP_MASK(-1);
int DS_STENCILENABLE_MASKf = DS_STENCILENABLE_MASK(-1);
int DS_STENCILTEST_MASKf = DS_STENCILTEST_MASK(-1);
int DS_STENCILOP_MASKf = DS_STENCILOP_MASK(-1);
int DS_STENCILREF_MASKf = DS_STENCILREF_MASK(-1);
int DS_STENCILMASK_MASKf = DS_STENCILMASK_MASK(-1);
int DS_ZTEST_MASKf = DS_ZTEST_MASK(0); // graphicsman.h's per-context form
int DS_ZWRITE_MASKf = DS_ZWRITE_MASK(-1);
int DS_ATEST_MASKf = DS_ATEST_MASK(0); // graphicsman.h's per-context form
int DS_ATESTREF_MASKf = DS_ATESTREF_MASK(0); // graphicsman.h's per-context form
int DS_ABLEND_MASKf = DS_ABLEND_MASK(-1);
int DS_CONSTCOLOUR_MASKf = DS_CONSTCOLOUR_MASK(-1);
int DS_ASORT_MASKf = DS_ASORT_MASK(-1);
int DS_ALPHASORTKEY_MASKf = DS_ALPHASORTKEY_MASK(-1);
int DS_LAYER_MASKf = DS_LAYER_MASK(-1);
int DS_VIFCODESTATE_MASKf = DS_VIFCODESTATE_MASK(-1);
int DS_VIFCODEINIT_MASKf = DS_VIFCODEINIT_MASK(-1);
int DS_ALPHAFIX_MASKf = DS_ALPHAFIX_MASK(-1);
int DS_VIEWPORT_MASKf = DS_VIEWPORT_MASK(-1);
int DS_COLOURWRITEENABLE_MASKf = DS_COLOURWRITEENABLE_MASK(-1);
int DS_BLENDOP_MASKf = DS_BLENDOP_MASK(-1);
int DS_DMADATAPTR_MASKf = DS_DMADATAPTR_MASK(-1);
int DS_SHADER_MASKf = DS_SHADER_MASK(-1);
int DS_YUVENABLE_MASKf = DS_YUVENABLE_MASK(-1);

sTextureState sTextureState::s_defaultTextureState;
sDrawState sDrawState::s_defaultDrawState;

// cSimpleTube::m_vertices (PSP map: 0x3120 bytes; 0x501440 here): its implicit constructor's loop leaves only
// the counter (0x105) in retail.
tBxVertex cSimpleTube::m_vertices[262];
tBxVertex cPathArrow::m_vertices[8];

tARGB cSplashToggles::m_DropTintMin(0.6f, 0.8f, 0.85f, 1.0f);
tARGB cSplashToggles::m_DropTintMax(0.8f, 0.8f, 0.85f, 1.0f);
tARGB cSplashToggles::m_CrystalTintMin(0.6f, 0.8f, 0.85f, 1.0f);
tARGB cSplashToggles::m_CrystalTintMax(0.8f, 0.8f, 0.85f, 1.0f);
tARGB cDepthFog::m_Colour(1.0f, 0.462f, 0.568f, 0.741f);
// A header file static (PSP name: kAnimIDInvalid, one copy in each of several PSP units; the symbol map's
// kOpaqueWhite32 at gp 0x2928): retail's byte store, then the word read back, masked and or-ed, is tAnimID's
// 8/24 bitfield constructor with (-1, -1). Only this initialiser touches it.
static tAnimID kAnimIDInvalid(-1, -1);
t4Vector gLightSetup[3];

// The screen-to-texture projection (x and y halved, y flipped, then moved to the middle).
t4Matrix gModelViewMatrix(0.5f, 0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
// An axis swap.
t4Matrix kAxisSwapMatrix(0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
cRandom gRenderRandom;

cIrradianceDataBase cIrradianceDataBase::TheDataBase;
const t4Vector cIrradiance::kv4White(1.0f, 1.0f, 1.0f, 1.0f);
tARGB cfm_def::Render_Irradiance_kAmbientModulate(tRGB(1.0f, 1.0f, 1.0f));
tARGB kAmbientModulate = cfm_sav::Render_Irradiance_kAmbientModulate;

// The VU1 microprograms the bezier patches run, per level of detail (render/ps2bezierman's
// kBezierVUProgramsByLevel): each entry is a program's VU address in doublewords.
extern char D_610[];
extern char D_648[];
extern char D_680[];
extern char D_6B8[];
extern char D_700[];
extern char D_748[];
extern char D_790[];
extern char D_7D8[];
extern char D_820[];
extern char D_868[];
extern char D_8A0[];
extern char D_8D8[];
extern char D_910[];
extern char D_930[];
extern char D_980[];
extern char D_9A0[];
extern char D_A38[];
extern char D_B00[];
extern char D_B68[];
extern char D_C48[];
extern char D_CF0[];
// REVISIT (invented names, 2026-12-16): second labels at the same VU addresses (no names known): retail computes the first two entries of each table,
// Level3's two D_C48 entries and its D_CF0 pairs separately, which only distinct symbols give (one symbol is
// shared through CSE, as D_948 and D_980 are).
extern char D_610_1[];
extern char D_648_1[];
extern char D_680_1[];
extern char D_930_1[];
extern char D_C48_1[];
extern char D_CF0_1[];
// A VU program address in doublewords (MSCAL's operand).
#define VU_PROGRAM(program) (reinterpret_cast<int>(program) >> 3)
long kBezierVUProgramsLevel0[12] = {VU_PROGRAM(D_610), VU_PROGRAM(D_610_1), VU_PROGRAM(D_6B8), VU_PROGRAM(D_790),
                       VU_PROGRAM(D_868), VU_PROGRAM(D_8A0), VU_PROGRAM(D_8D8), VU_PROGRAM(D_910),
                       VU_PROGRAM(D_948), VU_PROGRAM(D_980), VU_PROGRAM(D_948), VU_PROGRAM(D_980)};
long kBezierVUProgramsLevel1[12] = {VU_PROGRAM(D_648), VU_PROGRAM(D_648_1), VU_PROGRAM(D_700), VU_PROGRAM(D_7D8),
                       VU_PROGRAM(D_868), VU_PROGRAM(D_8A0), VU_PROGRAM(D_8D8), VU_PROGRAM(D_910),
                       VU_PROGRAM(D_948), VU_PROGRAM(D_980), VU_PROGRAM(D_948), VU_PROGRAM(D_980)};
long kBezierVUProgramsLevel2[12] = {VU_PROGRAM(D_680), VU_PROGRAM(D_680_1), VU_PROGRAM(D_748), VU_PROGRAM(D_820),
                       VU_PROGRAM(D_868), VU_PROGRAM(D_8A0), VU_PROGRAM(D_8D8), VU_PROGRAM(D_910),
                       VU_PROGRAM(D_948), VU_PROGRAM(D_980), VU_PROGRAM(D_948), VU_PROGRAM(D_980)};
long kBezierVUProgramsLevel3[12] = {VU_PROGRAM(D_930), VU_PROGRAM(D_930_1), VU_PROGRAM(D_9A0), VU_PROGRAM(D_A38),
                       VU_PROGRAM(D_B00), VU_PROGRAM(D_B68), VU_PROGRAM(D_C48), VU_PROGRAM(D_C48_1),
                       VU_PROGRAM(D_CF0), VU_PROGRAM(D_CF0_1), VU_PROGRAM(D_CF0), VU_PROGRAM(D_CF0_1)};
t4Matrix gPatchBaseMatrix(0.5f, 0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
// Two arrays with empty constructors (no names or users known): 6 by 6, then 8 by 8 with the inner loop gone, like
// m_vertices', from retail's loop counts. One of them has elements with a constructed member past their start, which
// the pair of points stands for (see docs/problematic_functions.md); together they fill 0x504A00-0x504D80.
struct tUnknownPointPair {
    t2Vector Unknown0;
    t2Vector Unknown8;
};
tUnknownPointPair D_00504A00[6][6];
t4Vector D_00504B90[8][8];
t4Matrix cPlants::m_meshDeformationMatrixList[8];

tScratchpadRing gScratchpadRing;
float cSinCosTable::gSinCosTable[640]; // the sine table (retail has it after gScratchpadRing)

tVu0Patch gVu0Patch;

tARGB cSnowfallToggles::m_SnowFlakeColour(1.0f, 1.0f, 1.0f, 1.0f);
tARGB cSnowfallToggles::m_SnowFluffColour(0.06f, 1.0f, 1.0f, 1.0f);
#endif

INCLUDE_ASM("render/vifpacket", func_00393048__Fii);
#ifdef SKIP_ASM
// 98.65%: the same code; the rows left are the second VU labels above (D_610_1 and so on) against retail's one name
// per address, see docs/problematic_functions.md.
// The render statics' initialiser (PSP: __sti__all_in_one_render_cpp), which GCC builds from the statics above and
// the colours of cfm_sav.h. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif

INCLUDE_RODATA("render/vifpacket", _vt$11cScreenTint);

INCLUDE_RODATA("render/vifpacket", _vt$18cVisualEffectsTest);

INCLUDE_RODATA("render/vifpacket", _vt$13cDetailSystem);

INCLUDE_RODATA("render/vifpacket", _vt$10cPathArrow);

INCLUDE_RODATA("render/vifpacket", _vt$11cSimpleTube);

INCLUDE_RODATA("render/vifpacket", _vt$5cTube);

INCLUDE_RODATA("render/vifpacket", _vt$21cDynamicColourEmitter);

INCLUDE_RODATA("render/vifpacket", _vt$25cBaseClass_DynamicEmitter);

INCLUDE_RODATA("render/vifpacket", _vt$14cStaticEmitter);

INCLUDE_RODATA("render/vifpacket", _vt$7cPlants);

INCLUDE_RODATA("render/vifpacket", _vt$14cRenderToggles);

INCLUDE_RODATA("render/vifpacket", _vt$12cPS2GridMesh);

INCLUDE_RODATA("render/vifpacket", _vt$15cPS2GraphicsMan);

INCLUDE_RODATA("render/vifpacket", D_00493650);

