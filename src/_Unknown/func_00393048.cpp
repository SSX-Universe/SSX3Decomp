#include "common.h"
#include "cfm_sav.h"
#include "render/graphicsman.h"
#include "render/irradiance.h"
#include "render/plants.h"
#include "render/depthfog.h"
#include "render/ps2scratchpad.h"
#include "render/snowfalltoggles.h"
#include "visualfx/splashfx.h"
#include "bx/bxutil.h"
#include "eamath.h"

#ifdef SKIP_ASM
// The draw state field masks (PSP names: DS_x_MASK(int) gives the bits of field x set to a value; the masks are
// globals filled in at start-up). The PS2 has no fog field.
static inline int DS_CULL_MASK(int value) { return value & 0x3; }
static inline int DS_CLAMP_MASK(int value) { return (value << 2) & 0xC; }
static inline int DS_STENCILENABLE_MASK(int value) { return value & 0; }
static inline int DS_STENCILTEST_MASK(int value) { return value & 0; }
static inline int DS_STENCILOP_MASK(int value) { return value & 0; }
static inline int DS_STENCILREF_MASK(int value) { return value & 0; }
static inline int DS_STENCILMASK_MASK(int value) { return value & 0; }
static inline int DS_ZTEST_MASK(int value) { return (value << 23) & 0x1800000; }
static inline int DS_ZWRITE_MASK(int value) { return (value << 22) & 0x400000; }
static inline int DS_ATEST_MASK(int value) { return (value << 20) & 0x300000; }
static inline int DS_ATESTREF_MASK(int value) { return (value << 12) & 0xFF000; }
static inline int DS_ABLEND_MASK(int value) { return (value << 2) & 0x7C; }
static inline int DS_CONSTCOLOUR_MASK(int value) { return value & 0; }
static inline int DS_ASORT_MASK(int value) { return value & 0x3; }
static inline int DS_ALPHASORTKEY_MASK(int value) { return (value << 10) & 0x1FFFFC00; }
static inline int DS_LAYER_MASK(int value) { return (value << 5) & 0x3E0; }
static inline int DS_VIFCODESTATE_MASK(int value) { return (value << 6) & 0x3C0; }
static inline int DS_VIFCODEINIT_MASK(int value) { return (value << 10) & 0xC00; }
static inline int DS_ALPHAFIX_MASK(int value) { return (value << 12) & 0xFF000; }
static inline int DS_VIEWPORT_MASK(int value) { return value & 0x1F; }
static inline int DS_COLOURWRITEENABLE_MASK(int value) { return value & 0; }
static inline int DS_BLENDOP_MASK(int value) { return value & 0; }
static inline int DS_DMADATAPTR_MASK(int value) { return value & 0x3FFFFFFF; }
static inline int DS_SHADER_MASK(int value) { return value & 0; }
static inline int DS_YUVENABLE_MASK(int value) { return value & 0; }

int DS_CULL_MASKf = DS_CULL_MASK(-1);
int DS_CLAMP_MASKf = DS_CLAMP_MASK(-1);
int DS_STENCILENABLE_MASKf = DS_STENCILENABLE_MASK(-1);
int DS_STENCILTEST_MASKf = DS_STENCILTEST_MASK(-1);
int DS_STENCILOP_MASKf = DS_STENCILOP_MASK(-1);
int DS_STENCILREF_MASKf = DS_STENCILREF_MASK(-1);
int DS_STENCILMASK_MASKf = DS_STENCILMASK_MASK(-1);
int DS_ZTEST_MASKf = DS_ZTEST_MASK(-1);
int DS_ZWRITE_MASKf = DS_ZWRITE_MASK(-1);
int DS_ATEST_MASKf = DS_ATEST_MASK(-1);
int DS_ATESTREF_MASKf = DS_ATESTREF_MASK(-1);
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

// A record of the unnamed class _Unknown/func_00372AA0 builds (no source name); the constructor does nothing.
struct tUnknownSharedRecord {
    tUnknownSharedRecord() {}
    char Unknown00[0x30];
};
tUnknownSharedRecord D_00504560[8];

// A 32-bit colour: an 8-bit field, then 24 bits, all set (no source name).
struct tUnknownColour32 {
    tUnknownColour32()
    {
        Unknown0[0] = 0xFF;
        Word = Unknown0[0] | 0xFFFFFF00;
    }
    union {
        unsigned char Unknown0[4];
        unsigned int Word;
    };
};
tUnknownColour32 D_004A5A18;

tARGB cSplashToggles::m_DropTintMin(0.6f, 0.8f, 0.85f, 1.0f);
tARGB cSplashToggles::m_DropTintMax(0.8f, 0.8f, 0.85f, 1.0f);
tARGB cSplashToggles::m_CrystalTintMin(0.6f, 0.8f, 0.85f, 1.0f);
tARGB cSplashToggles::m_CrystalTintMax(0.8f, 0.8f, 0.85f, 1.0f);
tARGB cDepthFog::m_Colour(1.0f, 0.462f, 0.568f, 0.741f);
t4Vector D_00504730[3];

// The screen-to-texture projection (x and y halved, y flipped, then moved to the middle).
t4Matrix D_00504760(0.5f, 0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
// An axis swap.
t4Matrix D_005047A0(0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
cRandom D_005047E0;

cIrradianceDataBase cIrradianceDataBase::TheDataBase;
const t4Vector cIrradiance::kv4White(1.0f, 1.0f, 1.0f, 1.0f);
tARGB D_00504820(tRGB(1.0f, 1.0f, 1.0f));
tARGB D_00504830 = cfm_sav::Render_Irradiance_kAmbientModulate;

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
extern char D_948[];
extern char D_980[];
extern char D_9A0[];
extern char D_A38[];
extern char D_B00[];
extern char D_B68[];
extern char D_C48[];
extern char D_CF0[];
// A VU program address in doublewords (MSCAL's operand).
#define VU_PROGRAM(program) (reinterpret_cast<int>(program) >> 3)
long D_00504840[12] = {VU_PROGRAM(D_610), VU_PROGRAM(D_610), VU_PROGRAM(D_6B8), VU_PROGRAM(D_790),
                       VU_PROGRAM(D_868), VU_PROGRAM(D_8A0), VU_PROGRAM(D_8D8), VU_PROGRAM(D_910),
                       VU_PROGRAM(D_948), VU_PROGRAM(D_980), VU_PROGRAM(D_948), VU_PROGRAM(D_980)};
long D_005048A0[12] = {VU_PROGRAM(D_648), VU_PROGRAM(D_648), VU_PROGRAM(D_700), VU_PROGRAM(D_7D8),
                       VU_PROGRAM(D_868), VU_PROGRAM(D_8A0), VU_PROGRAM(D_8D8), VU_PROGRAM(D_910),
                       VU_PROGRAM(D_948), VU_PROGRAM(D_980), VU_PROGRAM(D_948), VU_PROGRAM(D_980)};
long D_00504900[12] = {VU_PROGRAM(D_680), VU_PROGRAM(D_680), VU_PROGRAM(D_748), VU_PROGRAM(D_820),
                       VU_PROGRAM(D_868), VU_PROGRAM(D_8A0), VU_PROGRAM(D_8D8), VU_PROGRAM(D_910),
                       VU_PROGRAM(D_948), VU_PROGRAM(D_980), VU_PROGRAM(D_948), VU_PROGRAM(D_980)};
long D_00504960[12] = {VU_PROGRAM(D_930), VU_PROGRAM(D_930), VU_PROGRAM(D_9A0), VU_PROGRAM(D_A38),
                       VU_PROGRAM(D_B00), VU_PROGRAM(D_B68), VU_PROGRAM(D_C48), VU_PROGRAM(D_C48),
                       VU_PROGRAM(D_CF0), VU_PROGRAM(D_CF0), VU_PROGRAM(D_CF0), VU_PROGRAM(D_CF0)};
t4Matrix D_005049C0(0.5f, 0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
t4Vector D_00504A00[5][5];
t4Vector D_00504B90[8][8];
t4Matrix cPlants::m_meshDeformationMatrixList[8];

tUnknownScratchpadRing D_00504F80;

// Builds cSinCosTable::gSinCosTable at start-up (the PSP build's table is a cSinCosTable whose constructor fills
// it; no source name for this object).
struct tUnknownSinCosInit {
    tUnknownSinCosInit()
    {
        Unknown0 = 0;
        func_00392DF0(cSinCosTable::gSinCosTable);
    }
    int Unknown0;
};
tUnknownSinCosInit D_004A5A20;

tARGB cSnowfallToggles::m_SnowFlakeColour(1.0f, 1.0f, 1.0f, 1.0f);
tARGB cSnowfallToggles::m_SnowFluffColour(0.06f, 1.0f, 1.0f, 1.0f);
#endif

INCLUDE_ASM("_Unknown/func_00393048", func_00393048__Fii);
#ifdef SKIP_ASM
// 59.95%: same objects, values and calls in retail order; the scheduling differs (retail spills the VU program
// addresses early and keeps a 0x120 frame), see docs/problematic_functions.md.
// The render statics' initialiser (PSP: __sti__all_in_one_render_cpp), which GCC builds from the statics above and
// the colours of cfm_sav.h. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif
