#ifndef RENDER_GRAPHICSMAN_H
#define RENDER_GRAPHICSMAN_H

#pragma interface

#include "common.h"
#include <string.h>
#include "vector.h"
#include "argb.h"
#include "render/garbageman.h"

// Which player view or camera a render setting applies to.
enum eRenderStateQueryId {
    eRSPlayer0 = 0,
    eRSPlayer1 = 1,
    eRSPlayer2 = 2,
    eRSPlayer3 = 3,
    eRSPlayer4 = 4,
    eRSPlayer5 = 5,
    eRSCamera0 = 6,
    eRSCamera1 = 7,
    kNumRenderStateQueryIds = 8,
};

// The textures of a draw state (PSP name; the PS2 has two ids). Size 0x4.
struct sTextureState {
    sTextureState()
    {
        for (unsigned int i = 0; i < 2; i++) {
            m_texid[i] = -1;
        }
    }
    // PSP names: the default ids (none) that SetDefaults copies, set up by the graphics manager's constructor.
    static sTextureState s_defaultTextureState;
    static void initDefaults()
    {
        for (unsigned int i = 0; i < 2; i++) {
            s_defaultTextureState.m_texid[i] = -1;
        }
    }
    void SetDefaults() { *this = s_defaultTextureState; }

    /* 0x0 */ short m_texid[2];
};

// The graphics manager's draw layers (PSP values).
enum eGMDrawLayer {
    GM_DRAWLAYER_BACKGROUND = 0,
    GM_DRAWLAYER_SHADOW = 1,
    GM_DRAWLAYER_TRACK = 2,
    GM_DRAWLAYER_TRACK_BASE_SETUP = 3,
    GM_DRAWLAYER_TRACK_BASE_PATCHES = 4,
    GM_DRAWLAYER_TRACK_HIDETAIL_PATCHES = 5,
    GM_DRAWLAYER_TRACK_LODETAIL_PATCHES = 6,
    GM_DRAWLAYER_TRACK_MODELS = 7,
    GM_DRAWLAYER_TRAIL = 8,
    GM_DRAWLAYER_GAME = 9,
    GM_DRAWLAYER_VISIBILITY = 10,
    GM_DRAWLAYER_POSTGAME = 11,
    GM_DRAWLAYER_FX = 12,
    GM_DRAWLAYER_SCREENFX = 13,
    GM_DRAWLAYER_SCREENTINT = 14,
    GM_DRAWLAYER_OVERLAY0 = 15,
    GM_DRAWLAYER_OVERLAY1 = 16,
    GM_DRAWLAYER_OVERLAY2 = 17,
    GM_DRAWLAYER_OVERLAY3 = 18,
    GM_DRAWLAYER_OVERLAY4 = 19,
    GM_DRAWLAYER_OVERLAY5 = 20,
    GM_DRAWLAYER_OVERLAY6 = 21,
    GM_DRAWLAYER_OVERLAY7 = 22,
    GM_DRAWLAYER_OVERLAY8 = 23,
    GM_DRAWLAYER_OVERLAY9 = 24,
    GM_DRAWLAYER_OVERLAY10 = 25,
    GM_DRAWLAYER_OVERLAY11 = 26,
    GM_DRAWLAYER_OVERLAY12 = 27,
    GM_DRAWLAYER_OVERLAY13 = 28,
    GM_DRAWLAYER_OVERLAY14 = 29,
    GM_DRAWLAYER_OVERLAY15 = 30,
    GM_DRAWLAYER_OVERLAY16 = 31,
    GM_DRAWLAYER_OVERLAY17 = 32,
    GM_DRAWLAYER_OVERLAY18 = 33,
    GM_DRAWLAYER_OVERLAY19 = 34,
    GM_DRAWLAYER_OVERLAY20 = 35,
    GM_DRAWLAYER_OVERLAY21 = 36,
    GM_DRAWLAYER_OVERLAY22 = 37,
    GM_DRAWLAYER_MAX = 38,
};

// Texel formats (PSP names). Only the values the PS2 handles are listed: AddTexture maps them to the GS pixel
// storage modes (ARGB8888 to PSMCT32, ARGB1555 to PSMCT16, RGB888 to PSMCT24, INDEX8(S) to PSMT8 and
// INDEX4(S) to PSMT4).
enum eGMTexelFormat {
    GM_TEXEL_ARGB8888 = 0,
    GM_TEXEL_ARGB1555 = 2,
    GM_TEXEL_RGB888 = 8,
    GM_TEXEL_INDEX8 = 9,
    GM_TEXEL_INDEX8S = 10,
    GM_TEXEL_INDEX4 = 11,
    GM_TEXEL_INDEX4S = 12,
};

// Palette formats (PSP names); only the ones the PS2 code passes are listed.
enum eGMClutFormat {
    GM_CLUT_NONE = 0,
    GM_CLUT_ARGB8888 = 1,
};

// Draw state modes (PSP names and values). The PS2 numbering is the same: cGSPacket::setAlpha turns each blend mode
// into the GS ALPHA register formula its name gives, setTest maps the depth and alpha tests to the GS ZTST/ATST
// values, setClamp the clamp modes to the CLAMP register's WMS/WMT, and setZBuffer sets ZMSK for GM_ZMASK_ON.
enum eGMBlendMode {
    GM_SRCxZERO__DSTxZERO = 0,
    GM_SRCxONE__DSTxZERO = 1,
    GM_SRCxONE__DSTxONE = 2,
    GM_SRCxZERO__DSTxONE = 3,
    GM_SRCxZERO__DSTxSRC_ALPHA = 4,
    GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA = 5,
    GM_SRCxZERO__DSTxONE_MINUS_SRC_ALPHA = 6,
    GM_SRCxSRC_ALPHA__DSTxONE = 7,
    GM_SRCxMINUS_SRC_ALPHA__DSTxSRC_ALPHA = 8,
    GM_SRCxMINUS_SRC_ALPHA__DSTxONE = 9,
    GM_SRCxZERO__DSTxONE_PLUS_SRC_ALPHA = 10,
    GM_SRCxFIX__DSTxONE_MINUS_FIX = 11,
    GM_SRCxFIX__DSTxONE = 12,
    GM_SRCxFIX__DSTxZERO = 13,
    GM_SRCxONE__FIX = 14,
    GM_SRCxSRC_ALPHA__DST_ZERO = 15,
    GM_SRCxDST_ALPHA__DSTxZERO = 16,
    GM_SRCxDST_ALPHA__DSTxONE = 17,
    GM_SRCxDST_ALPHA__DSTxINVDST_ALPHA = 18,
    GM_SRCxZERO__DSTxDST_ALPHA = 19,
    GM_SRCxZERO__DSTxINVDST_ALPHA = 20,
    GM_DSTxSRC_ALPHA__DSTxONE = 21,
    GM_SRCxSRC_ALPHA__MINUS__DSTxSRC_ALPHA = 22,
    GM_SRCxONE__DSTxCONST = 23,
    GM_SRCxDST__DSTxZERO = 24,
    GM_SRCxDST_COL__DSTxSRC_COL = 25,
    GM_SRCxDOUBLE_SRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA = 26,
    GM_SRCxDOUBLE_SRC_ALPHA__DSTxONE = 27,
    GM_SRCxDOUBLE_SRC_ALPHA__DSTxZERO = 28,
    GM_SRCxZERO__DSTxSRC_COLOR = 29,
    GM_ABLEND_NUMSTATES = 30,
};

enum eGMDepthTestMode {
    GM_DEPTH_GREATER = 0,
    GM_DEPTH_GREATER_EQUAL = 1,
    GM_DEPTH_ALWAYS = 2,
    GM_DEPTH_NONE = 3,
    GM_DEPTH_NUMSTATES = 4,
};

enum eGMAlphaTestMode {
    GM_ATEST_NONE = 0,
    GM_ATEST_EQUAL = 1,
    GM_ATEST_LESS = 2,
    GM_ATEST_GREATER = 3,
    GM_ATEST_NUMSTATES = 4,
};

enum eGMDepthMaskMode {
    GM_ZMASK_OFF = 0,
    GM_ZMASK_ON = 1,
    GM_ZMASK_NUMSTATES = 2,
};

// The sort order getSortKey gives a draw state: opaque first, then transparent, then translucent by its reference.
enum eGMAlphaSort {
    GM_SORT_OPAQUE = 0,
    GM_SORT_TRANSPARENT = 1,
    GM_SORT_TRANSLUCENT = 2,
    GM_SORT_NUMSTATES = 3,
};

enum eGMClampMode {
    GM_CLAMP_WRAPU_WRAPV = 0,
    GM_CLAMP_WRAPU_CLAMPV = 1,
    GM_CLAMP_CLAMPU_WRAPV = 2,
    GM_CLAMP_CLAMPU_CLAMPV = 3,
    GM_CLAMP_NUMSTATES = 4,
};

enum eGMCullMode {
    GM_CULL_NONE = 0,
    GM_CULL_CW = 1,
    GM_CULL_CCW = 2,
    GM_CULL_NUMSTATES = 3,
};

// The VU1 program a draw state's packets run (PSP names and values; the PS2's VU1 programs: the PS2 sets
// VIFCODE_BEZ and VIFCODE_BEZ_MxN for the track patches, VIFCODE_OBJECT for models and 2D, VIFCODE_PARTICLE,
// VIFCODE_SNOWBOX, VIFCODE_CHARACTER and VIFCODE_SHADOW from the renderers of those names, and getSortKey ranks
// all nine).
enum VifCodeState {
    VIFCODE_EMPTY = 0,
    VIFCODE_BEZ = 1,
    VIFCODE_BEZ_MxN = 2,
    VIFCODE_OBJECT = 3,
    VIFCODE_PARTICLE = 4,
    VIFCODE_SNOWBOX = 5,
    VIFCODE_CHARACTER = 6,
    VIFCODE_SHADOW = 7,
    VIFCODE_FXS = 8,
    GM_VIFCODESTATE_NUMSTATES = 9,
};

// PSP names and values.
enum VUCodeInitType {
    VUC_INITFULL = 0,
    VUC_INITVIEW = 1,
    VUC_INITDATA = 2,
    GM_VIFCODEINIT_NUMSTATES = 3,
};

// The GS drawing contexts (PSP name; the PSP has eight, the PS2 GS two).
enum eDSContextId {
    DS_CONTEXT_0 = 0,
    DS_CONTEXT_1 = 1,
};

class cIrradiance;
class cFont;
struct tARGB;
struct tSnowBoxData;
struct tBoardWakeVertex;

// The draw state field masks are per-context functions in the PSP build (DS_x_MASK(int context), e.g.
// DS_ABLEND_MASK(c) = 0x1F << (c * 5 + 2), the shift blendMode uses here). The alpha test reference is the second
// word's bits 12-19, the fixed alpha the first word's bits 12-19 (context 1: 20-27).
inline int DS_ATESTREF_MASK(int elementid) { return 0xFF << (elementid * 8 + 12); }
inline int DS_ALPHAFIX_MASK(int elementid) { return 0xFF << (elementid * 8 + 12); }
// The depth and alpha test modes (PSP names; two bits each, at 23 and 20 on the PS2).
inline int DS_ZTEST_MASK(int elementid) { return 3 << (elementid * 2 + 23); }
inline int DS_ATEST_MASK(int elementid) { return 3 << (elementid * 2 + 20); }

// The packed draw state fields: the PSP's field names (mBitField0-2 of its sDrawState), the PS2 layout. The PS2
// packs its own set of fields into four words; retail's DS_x_MASKf globals (vifpacket.cpp) give each field's mask.
// The PS2 code reads and writes the words with masks and shifts: a bitfield store masks the value before it
// shifts it and a bitfield read shifts twice, where retail shifts and then masks, so each field here is a shift
// and its mask in place. The per-context fields (clamp, blend mode, alpha fix) repeat at their width for the
// GS's second context.
// Descriptive names (the PSP's DS_x field names with _SHIFT and _BITS).
enum {
    // m_bitGroups[0]
    DS_CULL_SHIFT = 0, // mCULL, 2 bits (only cleared on the PS2)
    DS_CULL_BITS = 0x3,
    DS_CLAMP_SHIFT = 2, // mCLAMP, 2 bits per context (context 1: bits 4-5)
    DS_CLAMP_BITS = 0xC,
    DS_VIFCODESTATE_SHIFT = 6, // the VU1 program (VifCodeState), 4 bits
    DS_VIFCODESTATE_BITS = 0x3C0,
    DS_VIFCODEINIT_SHIFT = 10, // VUCodeInitType, 2 bits
    DS_VIFCODEINIT_BITS = 0xC00,
    DS_ALPHAFIX_SHIFT = 12, // the GS ALPHA register's FIX, 8 bits per context (context 1: bits 20-27)
    DS_ALPHAFIX_BITS = 0xFF000,
    // m_bitGroups[1]
    DS_ASORT_SHIFT = 0, // mASORT (eGMAlphaSort), 2 bits
    DS_ASORT_BITS = 0x3,
    DS_ABLEND_SHIFT = 2, // mABLEND (eGMBlendMode), 5 bits per context (context 1: bits 7-11)
    DS_ABLEND_BITS = 0x7C,
    DS_ATESTREF_SHIFT = 12, // mATESTREF, 8 bits
    DS_ATESTREF_BITS = 0xFF000,
    DS_ATEST_SHIFT = 20, // mATEST (eGMAlphaTestMode), 2 bits
    DS_ATEST_BITS = 0x300000,
    DS_ZWRITE_SHIFT = 22, // mZWRITE (eGMDepthMaskMode), 1 bit
    DS_ZWRITE_BITS = 0x400000,
    DS_ZTEST_SHIFT = 23, // mZTEST (eGMDepthTestMode), 2 bits
    DS_ZTEST_BITS = 0x1800000,
    // m_bitGroups[2]
    DS_VIEWPORT_SHIFT = 0, // mVIEWPORT: the scissor port (cPS2DeferManager::mActivePortIndex), 5 bits
    DS_VIEWPORT_BITS = 0x1F,
    DS_LAYER_SHIFT = 5, // mLAYER, 5 bits
    DS_LAYER_BITS = 0x3E0,
    DS_ALPHASORTKEY_SHIFT = 10, // mALPHASORTKEY, 19 bits
    DS_ALPHASORTKEY_BITS = 0x1FFFFC00,
    // m_bitGroups[3]: bits 0-29 the VU1 program's data (DMADataPtr), bits 30-31 unknown (kept by every write)
    DS_DMADATAPTR_BITS = 0x3FFFFFFF,
};

// One entry of the graphics manager's draw state stack. Size 0x14 (the PSP's is 0x10: three bit groups, its
// texture state at 0xC and m_standardOpaque at 0xE).
struct sDrawState {
    sDrawState() { memset(this, 0, 0x10); }
    static sDrawState s_defaultDrawState;
    // The accessors (PSP names; the PSP's take a context for every field, the PS2's only for the per-context ones).
    int drawLayer() const
    {
        return static_cast<unsigned int>(m_bitGroups[2] & DS_LAYER_BITS) >> DS_LAYER_SHIFT;
    }
    void drawLayer(int layer)
    {
        int mask = ~DS_LAYER_BITS;
        m_bitGroups[2] = (m_bitGroups[2] & mask) | ((layer << DS_LAYER_SHIFT) & DS_LAYER_BITS);
    }
    int depthTestMode() const
    {
        return static_cast<unsigned int>(m_bitGroups[1] & DS_ZTEST_BITS) >> DS_ZTEST_SHIFT;
    }
    void depthTestMode(int mode)
    {
        m_bitGroups[1] = (m_bitGroups[1] & ~DS_ZTEST_MASK(0)) | ((mode << DS_ZTEST_SHIFT) & DS_ZTEST_MASK(0));
    }
    void alphaTestMode(int elementid)
    {
        m_bitGroups[1] = (m_bitGroups[1] & ~DS_ATEST_MASK(0)) | ((elementid << DS_ATEST_SHIFT) & DS_ATEST_MASK(0));
    }
    // As the PSP writes it: both masks from DS_ATESTREF_MASK(0). The out-of-line mask call leaves a register
    // holding 0xFF000 that cse then shares with a later equal mask in the same block (RenderModel's alphaFix),
    // which is what lets loop.c hoist that mask in retail.
    void alphaTestRef(int elementid)
    {
        m_bitGroups[1] =
            (m_bitGroups[1] & ~DS_ATESTREF_MASK(0)) | ((elementid << DS_ATESTREF_SHIFT) & DS_ATESTREF_MASK(0));
    }
    void depthMaskMode(int elementid)
    {
        int value = (elementid << DS_ZWRITE_SHIFT) & DS_ZWRITE_BITS;
        int mask = ~DS_ZWRITE_BITS;
        m_bitGroups[1] = (m_bitGroups[1] & mask) | value;
    }
    void blendMode(int elementid)
    {
        int mask = ~DS_ABLEND_BITS;
        m_bitGroups[1] = (m_bitGroups[1] & mask) | ((elementid << DS_ABLEND_SHIFT) & DS_ABLEND_BITS);
    }
    void alphaSort(int mode)
    {
        int mask = ~DS_ASORT_BITS;
        m_bitGroups[1] = (m_bitGroups[1] & mask) | (mode & DS_ASORT_BITS);
    }
    void alphaSortKey(unsigned int key)
    {
        int value = (key << DS_ALPHASORTKEY_SHIFT) & DS_ALPHASORTKEY_BITS;
        int mask = ~DS_ALPHASORTKEY_BITS;
        m_bitGroups[2] = (m_bitGroups[2] & mask) | value;
    }
    void clampMode(int mode)
    {
        m_bitGroups[0] = (m_bitGroups[0] & ~DS_CLAMP_BITS) | ((mode << DS_CLAMP_SHIFT) & DS_CLAMP_BITS);
    }

    // The per-context forms: the blend mode in the second word's bits 2-6 and 7-11, the fixed alpha in the first
    // word's bits 12-19 and 20-27, the clamp mode in its bits 2-3 and 4-5.
    void blendMode(int mode, unsigned int context)
    {
        int shift = context * 5 + DS_ABLEND_SHIFT;
        m_bitGroups[1] = (m_bitGroups[1] & ~(0x1F << shift)) | ((mode << shift) & (0x1F << shift));
    }
    void alphaFix(unsigned char arg, unsigned int elementid)
    {
        m_bitGroups[0] = (m_bitGroups[0] & ~DS_ALPHAFIX_MASK(elementid)) |
                         ((arg << (elementid * 8 + DS_ALPHAFIX_SHIFT)) & DS_ALPHAFIX_MASK(elementid));
    }
    void clampMode(int mode, unsigned int context)
    {
        int shift = context * 2 + DS_CLAMP_SHIFT;
        m_bitGroups[0] = (m_bitGroups[0] & ~(3 << shift)) | ((mode << shift) & (3 << shift));
    }
    sTextureState& textureState() { return m_textureState; }
    void viewport(int elementid)
    {
        m_bitGroups[2] = (m_bitGroups[2] & ~DS_VIEWPORT_BITS) | (elementid & DS_VIEWPORT_BITS);
    }
    void cullMode(int mode)
    {
        m_bitGroups[0] = (m_bitGroups[0] & ~DS_CULL_BITS) | (mode & DS_CULL_BITS);
    }
    void vifCodeState(int state)
    {
        m_bitGroups[0] =
            (m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | ((state << DS_VIFCODESTATE_SHIFT) & DS_VIFCODESTATE_BITS);
    }
    void vifCodeInitType(int type)
    {
        m_bitGroups[0] =
            (m_bitGroups[0] & ~DS_VIFCODEINIT_BITS) | ((type << DS_VIFCODEINIT_SHIFT) & DS_VIFCODEINIT_BITS);
    }
    void DMADataPtr(int ptr)
    {
        m_bitGroups[3] = (m_bitGroups[3] & ~DS_DMADATAPTR_BITS) | (ptr & DS_DMADATAPTR_BITS);
    }

    // PSP names: the defaults every draw state starts from, set up by the graphics manager's constructor. The PSP
    // also sets its fog, stencil, colour write and shader fields, which the PS2 doesn't have.
    static void initDefaults()
    {
        memset(&s_defaultDrawState, 0, 0x10);
        s_defaultDrawState.depthTestMode(GM_DEPTH_GREATER_EQUAL);
        s_defaultDrawState.depthMaskMode(GM_ZMASK_OFF);
        s_defaultDrawState.alphaTestMode(GM_ATEST_GREATER);
        s_defaultDrawState.alphaTestRef(0);
        s_defaultDrawState.alphaSort(GM_SORT_OPAQUE);
        s_defaultDrawState.drawLayer(4); // the game layer (9 in the PSP's eGMDrawLayer)
        s_defaultDrawState.viewport(0);
        s_defaultDrawState.cullMode(GM_CULL_NONE);
        s_defaultDrawState.vifCodeInitType(VUC_INITFULL);
        s_defaultDrawState.vifCodeState(VIFCODE_EMPTY);
        s_defaultDrawState.DMADataPtr(0);
        for (unsigned int i = 0; i < 2; i++) {
            s_defaultDrawState.blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA, i);
            s_defaultDrawState.alphaFix(0, i);
        }
        for (unsigned int i = 0; i < 2; i++) {
            s_defaultDrawState.clampMode(GM_CLAMP_WRAPU_WRAPV, i);
        }
        s_defaultDrawState.textureState().SetDefaults();
    }
    void SetDefaults() { *this = s_defaultDrawState; }

    /* 0x0 */ int m_bitGroups[4]; // the packed fields (DS_x_SHIFT/DS_x_BITS above); the PSP has three
    /* 0x10 */ sTextureState m_textureState;
};

class cDynamicColourEmitter;
struct tParticleEmitter;
class cDynamicEmitter;
class cGridMesh;
struct tRect;
struct tScreenGrabHandle;

// The graphics manager. Same layout as the PSP build up to m_ScreenTintOffsetB; the PS2 build has no
// m_SmallTextureId[8], so mFarPlane, mNumViews and mViewIndex are 0x20 lower. Only the members used by
// decompiled code are declared.
// How the picture is fitted to the TV (PSP names).
enum GMDisplayFormat {
    GM_FULLSCREEN = 0,
    GM_WIDESCREEN = 1,
    GM_ANIMORPHIC = 2,
};

struct SHAPE;

// How a texture added to the graphics manager is held (PSP names).
enum eGMTexLockType {
    GM_TEXTYPE_DYNAMIC = 0,
    GM_TEXTYPE_LOCKED = 1,
    GM_TEXTYPE_LOCKED8H = 2,
    GM_TEXTYPE_WINDOW = 3,
    GM_TEXTYPE_VRAM = 4,
};

struct tTVDisplayFormat { // size 0x14
    /* 0x00 */ GMDisplayFormat mDisplayFormat;
    /* 0x04 */ float mfTVYOffset;
    /* 0x08 */ float mfTVYScale;
    /* 0x0C */ float mfXAspectAdjust;
    /* 0x10 */ float mfYAspectAdjust;
};

struct tInstanceRecord;
struct tMdfBlendedMatrix;
struct tMaterialBlockRecord;

enum eGMFilterMode {
    GM_FILTER_NONE = 0,
    GM_FILTER_LINEAR = 1,
    GM_FILTER_NUMSTATES = 2,
};

struct tMdfModelHeader;
struct tColourUVVertex;
struct BoardTrailInfoT;
struct tGlobalBuffer;
struct tResourceID;

// x to the integer power n (PSP name; out of line there).
inline float ipowf(float x, int n)
{
    if (x == 0.0f) {
        return 0.0f;
    }
    if (n < 0) {
        x = 1.0f / x;
        n = -n;
    }
    float t = 1.0f;
    while (n != 0) {
        if (n & 1) {
            t *= x;
        }
        n >>= 1;
        x *= x;
    }
    return t;
}

// One texture a front-end rider holds (PSP name and layout). Size 0xC.
struct tTextureRef {
    /* 0x0 */ int TextureID; // below 0: none
    /* 0x4 */ char Name[8];
};

class cGraphicsMan;
// The graphics manager pointer that its constructor sets (see docs/unnamed_symbols.md). getGraphicsMan returns it.
extern cGraphicsMan* GrMan;

class cGraphicsMan {
public:
    enum { kDrawStateStackSize = 4 }; // July 17 assert name (PushDrawState/PopDrawState bounds)

    // Makes the matrix's weights those of a near-equal matrix in the history, or adds it.
    void AddBlendedMatrix(tMdfBlendedMatrix& matrix);
    void UploadTextures();
    void PurgeTextures();
    void SetNumViews(int numViews);
    int GetNumViews() const;
    void SetViewIndex(int viewIndex);
    int GetViewIndex() const;

    void setSpecularTextureId(int value, eRenderStateQueryId id);
    int getSpecularTextureId(eRenderStateQueryId id) const;
    void setPatchSpecularTextureId(int id, eRenderStateQueryId queryid);
    int getPatchSpecularTextureId(eRenderStateQueryId queryid) const;
    void setSnowSparkleTextureId(int id, eRenderStateQueryId queryid);
    int getSnowSparkleTextureId(eRenderStateQueryId queryid) const;
    void setRimTextureId(int value, eRenderStateQueryId id);
    int getRimTextureId(eRenderStateQueryId id) const;
    void setisInNIS(int id, eRenderStateQueryId queryid);
    int getisInNIS(eRenderStateQueryId queryid) const;
    void setSnowSparkleDensity(float id, eRenderStateQueryId queryid);
    float getSnowSparkleDensity(eRenderStateQueryId id) const;
    void setDrawDistance(float id, eRenderStateQueryId queryid);
    float getDrawDistance(eRenderStateQueryId id) const;
    void setFogDensity(float id, eRenderStateQueryId queryid);
    float getFogDensity(eRenderStateQueryId queryid) const;
    void setFogColourR(float id, eRenderStateQueryId queryid);
    float getFogColourR(eRenderStateQueryId queryid) const;
    void setFogColourG(float id, eRenderStateQueryId queryid);
    float getFogColourG(eRenderStateQueryId queryid) const;
    void setFogColourB(float id, eRenderStateQueryId queryid);
    float getFogColourB(eRenderStateQueryId queryid) const;
    void setFogNear(float id, eRenderStateQueryId queryid);
    float getFogNear(eRenderStateQueryId id) const;
    void setFogFar(float id, eRenderStateQueryId queryid);
    float getFogFar(eRenderStateQueryId id) const;
    void setScreenTintScaleR(float id, eRenderStateQueryId queryid);
    float getScreenTintScaleR(eRenderStateQueryId id) const;
    void setScreenTintScaleG(float id, eRenderStateQueryId queryid);
    float getScreenTintScaleG(eRenderStateQueryId id) const;
    void setScreenTintScaleB(float id, eRenderStateQueryId queryid);
    float getScreenTintScaleB(eRenderStateQueryId id) const;
    void setScreenTintOffsetR(float id, eRenderStateQueryId queryid);
    float getScreenTintOffsetR(eRenderStateQueryId id) const;
    void setScreenTintOffsetG(float id, eRenderStateQueryId queryid);
    float getScreenTintOffsetG(eRenderStateQueryId id) const;
    void setScreenTintOffsetB(float id, eRenderStateQueryId queryid);
    float getScreenTintOffsetB(eRenderStateQueryId id) const;
    void InitTextureFiles(int NumTextureFiles, const char** TextureFiles);
    void ResetBlendedMatrixHistory();
    // Unnamed (see docs/unnamed_symbols.md): copies count texture references into mTexRefs.
    void SetTextureRefs(int count, const tTextureRef* refs);
    // PSP name: the texture id of a 4 character name from the texture refs, loading it from the shape files when new.
    int GetTextureID(char* rname);
    void PushDrawState()
    {
        m_pCurrentDrawState[1] = m_pCurrentDrawState[0];
        m_pCurrentDrawState++;
    }
    void PopDrawState() { m_pCurrentDrawState--; }
    // Before DrawStateChanged: GCC inlines only bodies it has already read (retail inlines it there).
    sDrawState* CurrentDrawState() { return m_pCurrentDrawState; }
    const sDrawState* CurrentDrawState() const { return m_pCurrentDrawState; } // PSP name
    // Descriptive name: true when the current draw state differs from the one last sent to the GS.
    // The first loop compares the four bit groups.
    bool DrawStateChanged()
    {
        for (int i = 0; i < 4; i++) {
            if (CurrentDrawState()->m_bitGroups[i] != ActiveDrawState()->m_bitGroups[i]) {
                return true;
            }
        }
        for (unsigned int i = 0; i < 2; i++) {
            if (CurrentDrawState()->m_textureState.m_texid[i] != ActiveDrawState()->m_textureState.m_texid[i]) {
                return true;
            }
        }
        return false;
    }
    void SetDrawLayer(int layer) { CurrentDrawState()->drawLayer(layer); }
    void SetPixelTest(int depthtestmode, int atestmode, unsigned int aref)
    {
        CurrentDrawState()->depthTestMode(depthtestmode);
        CurrentDrawState()->alphaTestMode(atestmode);
        CurrentDrawState()->alphaTestRef(aref);
    }
    // PSP name; the PS2 packs five bits per context into the second word.
    void SetBlendMode(int mode) { CurrentDrawState()->blendMode(mode); }
    void SetBlendMode(int mode, unsigned int context)
    {
        unsigned int shift = context * 5 + DS_ABLEND_SHIFT;
        int* bits = &CurrentDrawState()->m_bitGroups[1];
        *bits = (*bits & ~(0x1F << shift)) | ((mode << shift) & (0x1F << shift));
    }
    void SetAlphaSort(int mode, unsigned int ref)
    {
        CurrentDrawState()->alphaSort(mode);
        CurrentDrawState()->alphaSortKey(ref);
    }
    void SetDepthMask(int mode) { CurrentDrawState()->depthMaskMode(mode); }
    // PSP name; the PS2 packs two bits per texture stage into the first word.
    void SetTextureClamp(int mode) { CurrentDrawState()->clampMode(mode); }
    void SetTextureClamp(int mode, unsigned int stage)
    {
        unsigned int shift = stage * 2 + DS_CLAMP_SHIFT;
        int* bits = &CurrentDrawState()->m_bitGroups[0];
        *bits = (*bits & ~(3 << shift)) | ((mode << shift) & (3 << shift));
    }
    void SetConstantColour(tARGB colour, int id) { m_constantColours[id] = colour; } // PSP name
    // Unnamed: the getter next to it; colour is not read.
    tARGB GetConstantColour(tARGB colour, int id) { return m_constantColours[id]; } // descriptive name
    int GetDrawLayer() const { return CurrentDrawState()->drawLayer(); } // PSP name
    // PSP names (the PSP declares SetDmaDataPtr between SetTextureClamp and GetDrawLayer, retail's order of the
    // out-of-line copies); the parameter type is a guess.
    void SetDmaDataPtr(unsigned int ptr)
    {
        unsigned int mask = DS_DMADATAPTR_BITS;
        CurrentDrawState()->m_bitGroups[3] = (CurrentDrawState()->m_bitGroups[3] & ~mask) | (ptr & mask);
    }
    int GetBlendMode() const
    {
        return static_cast<unsigned int>(CurrentDrawState()->m_bitGroups[1] & DS_ABLEND_BITS) >> DS_ABLEND_SHIFT;
    }
    int GetAlphaSort() const { return CurrentDrawState()->m_bitGroups[1] & DS_ASORT_BITS; }
    unsigned int GetAlphaSortKey() const
    {
        return static_cast<unsigned int>(CurrentDrawState()->m_bitGroups[2] & DS_ALPHASORTKEY_BITS) >> DS_ALPHASORTKEY_SHIFT;
    }
    int GetNumTexRefs() const { return mNumTexRefs; } // PSP name
    const tTextureRef* GetTexRef(int i) const { return &mTexRefs[i]; } // PSP name
    // PSP name; the PSP returns TheGraphicsMan, but the PS2 copy (0x394690, July 17
    // .gnu.linkonce.t.getGraphicsMan__12cGraphicsMan) returns GrMan.
    static cGraphicsMan* getGraphicsMan() { return GrMan; }
    void SetSpecID(int id) { mSpecTexID = id; } // PSP name
    void SetPatchSpecID(int texid) { mPatchSpecTexID = texid; } // PSP name
    void SetCharSpecID(int index, int texid) { mCharSpecTexID[index] = texid; } // PSP name
    // Descriptive names: the getters that go with the PSP setters above.
    int GetSpecID() { return mSpecTexID; }
    int GetPatchSpecID() { return mPatchSpecTexID; }
    int GetCharSpecID(int index) { return mCharSpecTexID[index]; }
    void SetTexture(int textureId, unsigned int contextID) { short* texid = m_pCurrentDrawState->m_textureState.m_texid; texid[contextID] = textureId; }
    void SetDrawState(const sDrawState& state) { *m_pCurrentDrawState = state; }
    void SetDefaultDrawState() { SetDrawState(sDrawState::s_defaultDrawState); }
    int getEffectTexMap(int effectID) const { return m_EffectTexMap[effectID]; }
    void setEffectTexMap(int effectID, int texID) { m_EffectTexMap[effectID] = texID; }

    // Retail vtable 0x00493950 (0x00493260 is cPS2GraphicsMan's). Only the slots decompiled code calls are named; the others hold their place.
    cGraphicsMan(); // PSP name
    virtual ~cGraphicsMan();
    virtual void Init() = 0;
    virtual void Purge() = 0;
    virtual bool SetDisplayMode(int mode) = 0; // slot 4 (PSP name, PSP order: Init, Purge, SetDisplayMode)
    // slots 5-7 (names from retail's cPS2GraphicsMan): the current display mode, a mode's name, the mode count
    virtual int GetDisplayMode() = 0;
    virtual const char* GetDisplayModeName(int mode) = 0;
    virtual int GetNumDisplayModes() = 0;
    virtual void SetDTV(bool Enable); // slot 8 (PSP name)
    virtual bool GetDTV() const; // slot 9 (PSP name and order)
    virtual unsigned int GetScreenWidth() = 0;  // slot 10 (PSP name)
    virtual unsigned int GetScreenHeight() = 0; // slot 11 (PSP name)
    virtual void SetScreenOffset(int x, int y); // slot 12 (retail vtable entry and PSP name)
    virtual int GetScreenXOffset();             // slot 13 (retail vtable entry and PSP name)
    virtual int GetScreenYOffset();             // slot 14 (retail vtable entry and PSP name)
    virtual void SetScreenClearColour(const tRGB& colour) = 0;
    virtual void SetAIUpdatesPerRender(int aiupdatesperrender); // slot 16 (July 17 and PSP name; empty on the PS2)
    virtual bool IsRenderReady(); // slot 17
    virtual bool IsRenderIdle(); // slot 18: the video driver waits until it returns true
    // Sends a draw state to the GS whatever was sent last (PSP name).
    virtual void FlushRenderer(); // slot 19 (PSP name, from cGame::updateStreamLoading)
    virtual void DrawFrame() = 0; // slot 20 (PSP name)
    virtual void PushViewport() = 0; // slot 21 (PSP name)
    virtual void PopViewport() = 0;
    virtual void SetViewportWindow(float x, float y, float w, float h, bool flag) = 0; // slot 23 (PSP name and order)
    // slots 24 and 25 (PSP names, from the calls in cAvalanche::render)
    virtual void SetViewportWindow(const tRect& rect, bool flag) = 0;
    virtual void SetViewportPerspective(float fov, float nearPlane, float farPlane) = 0;
    virtual void SetViewportOrthographic(float left, float top, float right, float bottom, float nearZ,
                                         float farZ, bool unknown1, bool unknown2) = 0; // slot 26 (PSP name)
    virtual void SetViewportZBias(float bias, const t4Vector& pos) = 0; // slot 27 (PSP name and signature)
    virtual tRect GetViewportWindow() = 0; // slot 28 (PSP name, from cSplashManager::render)
    virtual float GetViewportFOV() = 0; // slot 29 (PSP name and order; returns the FOV cRider::updateLOD uses)
    // slot 30: writes the viewport's field of view and near and far planes (cLensFxMan::ProcessLens)
    virtual void GetViewportPerspective(float& fov, float& zNear, float& zFar) = 0;
    virtual void PushView() = 0; // slot 31 (PSP name)
    virtual void PopView() = 0;
    virtual void SetView(float fov, float nearPlane, float farPlane, const t4Vector& position) = 0;
    virtual void SetView(const t4Matrix& view) = 0; // slot 34 (PSP name)
    virtual const t4Matrix& GetView() = 0; // slot 35: the view matrix (cLensFxMan::ProcessLens)
    virtual void AppendView(const t4Matrix& view) = 0;
    virtual void IdentityView() = 0; // slot 37 (PSP name, from the PSP call in cTransitionMan::render)
    virtual void TranslateView(const t4Vector& translation) = 0;
    virtual void RotateView(float angle, const t4Vector& axis) = 0;
    virtual void SetTVDisplayFormat(GMDisplayFormat format) = 0; // slot 40 (PSP name): cVidEngine restores its saved one
    virtual void SetTVDisplayFormat(const tTVDisplayFormat& format) = 0; // slot 41 (PSP name)
    virtual const tTVDisplayFormat& GetTVDisplayFormat() = 0; // slot 42 (PSP name)
    virtual t4Matrix GetNetMatrix() = 0; // slot 43 (PSP name)
    // Slots 44-61 follow the PSP cGraphicsMan declaration order (anchored by AddTexture, RemoveTexture and the
    // screen grab slots); the PS2 overrides' code agrees with each name.
    virtual void InitTextures(int memType) = 0;      // slot 44 (PSP name)
    virtual void SetTextureMemType(int memType) = 0; // slot 45 (PSP name)
    virtual int AddTexture(const SHAPE* shape, const char* name, eGMTexLockType lockType, bool flag, int index) = 0; // slot 46 (PSP name)
    // slot 47 (PSP name and signature): makes a texture from raw pixels and a palette. The formats are
    // eGMTexelFormat and eGMClutFormat values.
    virtual int AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                           unsigned int unknown, int texelFormat, int clutFormat, const char* clut,
                           eGMTexLockType lockType, bool flag, int index) = 0;
    // slot 48 (PSP name, by its order and arguments): replaces a texture with a shape
    virtual void SetNewTextureData(int textureId, const SHAPE* shape, bool copy) = 0;
    // slot 49 (PSP name): replaces a texture's pixels. The formats are eGMTexelFormat and eGMClutFormat values.
    virtual void SetNewTextureData(int textureId, const char* data, unsigned int width, unsigned int height,
                                   unsigned int depth, int texelFormat, int clutFormat, const char* clut, bool copy) = 0;
    virtual void RemoveTexture(int textureId) = 0;
    virtual bool IsValidTexture(int textureId) = 0;                               // slot 51 (PSP name)
    virtual int AddLockedFrameTexture(int width, int height, int texelFormat) = 0; // slot 52 (PSP name)
    virtual bool LockFrameToTexture(int textureId, bool flag) = 0; // slot 53 (PSP name and order)
    virtual bool RestoreFrameLock() = 0; // slot 54 (PSP name and order)
    virtual void ShadowClearLockTexture(int textureId, const tARGB& colour) = 0; // slot 55 (PSP name and order)
    virtual unsigned int GetTextureWidth(int textureId) = 0;  // slot 56 (PSP name)
    virtual unsigned int GetTextureHeight(int textureId) = 0; // slot 57 (PSP name)
    virtual tARGB GetTexel(unsigned int textureId, float u, float v, eGMFilterMode filter); // slot 58 (vtable 0x00493950)
    virtual void CreateScreenGrabTexture(tScreenGrabHandle& screenGrabHandle, unsigned int width,
                                         unsigned int height); // slot 59 (PSP name)
    virtual void RemoveScreenGrabTexture(tScreenGrabHandle& screenGrabHandle) {} // slot 60 (PSP name)
    // slot 61 (PSP name, from the PSP call in cTransitionMan::render)
    virtual void TakeScreenGrab(const tScreenGrabHandle& screenGrabHandle) {}
    virtual void SetActiveDrawState(const sDrawState& drawstate) {} // slot 62 (PSP name)
    virtual void ForceActiveDrawState(const sDrawState& drawstate); // slot 63: sends a draw state to the GS
    // slot 64 (PSP name): the draw state last sent to the GS
    virtual const sDrawState* ActiveDrawState() const { return &m_activeDrawState; }
    virtual void SetActiveTexture(int texid, unsigned int contextID) {} // slot 65 (PSP name and order)
    virtual void ClearProjTextures() {} // slot 66 (July 17 prototype name)
    // slot 67 (PSP name): adds one projected texture's position, two matrices and values.
    virtual void AddProjectiveTexture(const t4Vector& pos, const t4Matrix& clipMat, const t4Matrix& projMat,
                                      float intensity, int texid) {}
    virtual void SetLightMats(const struct tLightMats& mats) = 0; // slot 68 (name from cPS2GraphicsMan)
    // slot 69: PSP name, placed by its use (cFERider::render passes a lighting set).
    virtual void SetIrradiance(const cIrradiance& irradiance, int unknown) = 0;
    virtual cIrradiance& GetIrradiance() = 0;
    // slot 71 (name from cPS2GraphicsMan): draws a list of the menu system's vertices as a strip.
    virtual void DrawMenuStrip(int numVertices, const struct tBxVertex* vertices, int unknown) = 0;
    // slot 72 (PSP name and signature): the PSP cUIVector::render2D calls cGraphicsMan::RenderIndexedTriList(int, int,
    // const unsigned char*, const t3Vector*, const t2Vector*, const tARGB*, const t3Vector&) where the PS2 one calls
    // this slot with the same seven arguments.
    virtual void RenderIndexedTriList(int NumTris, int NumVerts, const unsigned char* Indices,
                                      const t3Vector* P, const t2Vector* UV, const tARGB* Color,
                                      const t3Vector& Offset);
    // slot 73: PSP name (the PSP tActiveAvalanche::render calls cPSPGraphicsMan::RenderLineStrip(int, const tBxVertex*,
    // bool) where the PS2 calls this slot; the PSP method order RenderTriStrip, RenderEyeTriStrip, RenderLineStrip x2,
    // RenderSpline fits slots 71-75). The PSP takes a const tBxVertex* and a bool; tBxVertex has the
    // tBxVertex layout.
    virtual void RenderLineStrip(int numVertices, const struct tBxVertex* vertices, int unknown) = 0;
    virtual void RenderLineStrip(int numverts, char* packedoffsets, float scale) {} // slot 74 (PSP name and signature)
    // slot 75 (PSP name and slot): draws the cubic with the matrix as a strip of up to 20 points of the colour
    // (retail has no overrun check). cPS2GraphicsMan overrides it.
    virtual void RenderSpline(const t4Matrix& BezMat, const tARGB& col, int NumPoints);
    virtual cGridMesh* CreateGridMesh(int width, int height, int flags) = 0; // slot 76 (PSP name and signature)
    virtual void DeleteGridMesh(cGridMesh* pData);
    // slot 78 (PSP name, from the PSP's slot order DeleteGridMesh, DrawSprite, DrawRotatedSprite): the PS2 call
    // in cBoardSparkFX::render draws one sprite at a position, with a size, a UV range and a colour.
    virtual void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                            const tARGB& colour) = 0;
    // slot 79: draws a rotated textured quad, count times (PSP signature)
    virtual void DrawRotatedSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                   const t2Vector& uv1, const tARGB& colour, float rotation, int count) = 0;
    // slot 80 (PSP name): draws str with font at a screen position
    virtual void DrawString3D(cFont& font, float x, float y, const char* str, float scaleX, float scaleY,
                              float uScale, float vScale, const tARGB& colour, float z) = 0;
    // slot 81: the same for a UTF-16 string (cFont::text's overload calls it)
    virtual void DrawString3D(cFont& font, float x, float y, const unsigned short* str, float scaleX, float scaleY,
                              float uScale, float vScale, const tARGB& colour, float z) = 0;
    // slot 82 (PSP name, from the PSP call in cStaticEmitter::render)
    virtual void RenderParticleEmitter(const tParticleEmitter& emitter) = 0;
    // slot 83: the same for a cDynamicEmitter (PSP name and call)
    virtual void RenderDynamicParticleEmitter(const cDynamicEmitter* emitter) = 0;
    // slot 84 (PSP name, cPSPGraphicsMan): from the PSP call in cDynamicColourEmitter::render
    virtual void RenderDynamicParticleEmitter(const cDynamicColourEmitter* emitter) = 0;
    // slots 85 and 86 (PSP names, cPSPGraphicsMan; PSP method order): cSnowBox::render's two box types
    virtual void RenderSnowBoxFlakes(const tSnowBoxData& data) = 0;
    virtual void RenderSnowBoxFluffs(const tSnowBoxData& data) = 0;
    virtual void DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail) = 0; // PSP name and signature (the PS2 symbol DrawSphere__15cPS2GraphicsManRC8t4VectorfRC5tARGBi)
    // slots 88 and 89 (PSP names and signatures; empty in the base class on the PS2)
    virtual void RenderBoardTrail(const t3Vector& L2WOffset, tColourUVVertex* verts, unsigned short* topindices, int numtopindices,
                                  unsigned short* troughindices, int numtroughindices, unsigned short* sliceindices, int numsliceindices) {}
    virtual void RenderMultipleBoardTrails(BoardTrailInfoT* pTrails, int nTrails) {}
    // slot 90: draws the board wake strips (the PSP's RenderBoardWake is slot 88 there; cBoardWakeFX::render
    // calls this one, which takes no offset vector).
    virtual void RenderBoardWake(tBoardWakeVertex** verts, int numSegmentsWide, int startIndex, int numIndices, int stripLength,
                                 float alphaMultiplier, float alphaDelta) {}
    // slots 91 and 92 (PSP names and order, after RenderBoardWakeWithOffset): nonzero when a point is outside the
    // view, and a point's screen position (cSunHalo::Process).
    virtual int GetOutCode(const t4Vector& pos) = 0;
    virtual t4Vector GetScreenCoord(const t4Vector& pos) = 0;
    // slot 93 (PSP name): how a box under a transform is clipped; 1 means it is entirely outside the view.
    virtual int ClipBoundBox(const t4Vector& min, const t4Vector& max, const t4Matrix& transform) = 0;
    virtual void DeformMeshMatrix(t4Matrix& mat);
    // slot 95 (PSP name and signature): draws an instance's model.
    virtual void RenderModel(const tInstanceRecord* instance, const tMaterialBlockRecord* materials,
                             const t4Matrix& transform, float alpha, const t4Matrix* animMats,
                             const t4Matrix* animMats2, int flags) = 0;
    // slot 96 (PSP name and signature): draws an instance's model with no material block.
    virtual void RenderModel(const tInstanceRecord* pInstance, const t4Matrix* animMats, const t4Matrix* TexMat,
                             int Flags);
    // slot 97 (PSP name and signature): the corners, UVs and colours of one quad of an instance's mesh.
    virtual void GetMeshQuad(const tInstanceRecord* instance, int quad, t3Vector* verts, t2Vector* uvs,
                             tARGB* colours) = 0;
    virtual void SetShinyBoarder(bool State) {}
    // slot 99 (PSP name, called by cAnimModel::render; the PS2 passes no matrix list)
    virtual void DrawCharModel(const tMdfModelHeader* header, const char* data, float scale, bool flag, int unknown) = 0;
    // slot 100 (PSP name, next after DrawCharModel as on the PSP; cAnimModel::rendershadow).
    virtual void DrawCharShadowModel(const tMdfModelHeader* model, const char* data, const tARGB& shdwcol) {}
    // slot 101 (PSP name and signature, next after DrawCharShadowModel as on the PSP; cRider::RenderShadow)
    virtual void SetShadowCharMatrices(const t4Matrix& uvProjMat, const t4Vector& uvScale, const t4Vector& uvTrans) = 0;
    virtual void SectionLoaded(unsigned int sectionId) {} // cWorldView::update: a section has loaded
    // slots 103-108 (PSP names and signatures, in the PSP order between SectionLoaded and ResolveCharModel)
    virtual void InitGlobalBuffer(tGlobalBuffer* pGlobalBuffer, const tResourceID* rid) {}
    virtual void PurgeGlobalBuffer(const tResourceID* rid) {}
    virtual void InitGlobalRGBBuffer(tGlobalBuffer* pGlobalBuffer, const tResourceID* rid) {}
    virtual void PurgeGlobalRGBBuffer(const tResourceID* rid) {}
    virtual void PurgeMeshData() {}
    virtual void RemapModelMaterialId(tMdfModelHeader* model, char* modeldata, char* name, int id) {}
    // slot 109 (PSP name and signature)
    virtual void ResolveCharModel(tMdfModelHeader* model, char* modeldata, int* partBoneOffset, int& numBlendedMats,
                                  tMdfBlendedMatrix* blendedMats, float* morphWeights) {}
    virtual void InitCharModelPart(tMdfModelHeader* mdfheader, int nummats, tMdfBlendedMatrix* blendmats,
                                   const t4Matrix* mats) {} // slot 110 (July 17 and PSP name)
    // slot 111 (PSP name and signature, just before PurgeCharModel as on the PSP; cAnimModel::render)
    virtual void GenerateBlendedMatrices(const t4Matrix* matlist, int* partBoneOffsets, const tMdfBlendedMatrix* blendedMatrixTranslationTable,
                                         int numMatrices, t4Matrix* blendedmatlist) {}
    virtual void PurgeCharModel(tMdfModelHeader* model) {} // slot 112 (PSP name: ~cAnimModel calls it here)
    virtual void PurgeCharModels() {} // slot 113 (PSP name and order)
    virtual int getCurrentFrameCount() { return 0; } // slot 114 (PSP name)
    virtual void UpdateFullScreenEffects(int View) {}
    virtual void RenderFullScreenEffects(int view) {}
    // slot 117: sets the function called with data as a frame is drawn; 0, 0 removes it (cLensFxMan)
    virtual void SetLensFXCallBack(void (*callback)(void* data), void* data) = 0;
    virtual void update() = 0;
    virtual void loadexecpurge() {}
    virtual void PlatformPurgeTextures() = 0; // slot 120 (PSP name, the last two cGraphicsMan virtuals)
    virtual void PlatformUploadTextures() = 0; // slot 121 (PSP name): what UploadTextures calls

    // Light falloff helpers (PSP names; inlined into cWorldLightMan::GetIntensity on the PS2).
    // Descriptive name (the companion of the PSP's getIntensityInv): the falloff at a distance.
    static float getIntensity(float distance, int decayRate)
    {
        switch (decayRate) {
        case 1:
            if (distance < 100.0f) {
                return 1.0f;
            }
            return 100.0f / distance;
        case 2:
            if (distance < 100.0f) {
                return 1.0f;
            }
            return 10000.0f / (distance * distance);
        case 3:
            if (distance < 100.0f) {
                return 1.0f;
            }
            return 1000000.0f / (distance * distance * distance);
        }
        return 1.0f;
    }
    static float getIntensityInv(float invDistance, int decayRate)
    {
        invDistance *= 100.0f;
        if (invDistance < 1.0f) {
            switch (decayRate) {
            case 1:
                return invDistance;
            case 2:
                return invDistance * invDistance;
            case 3:
                return invDistance * invDistance * invDistance;
            }
        }
        return 1.0f;
    }
    static float calcLightPowf(float x, int n)
    {
        switch (n) {
        case 0:
            return 1.0f;
        case 1:
            return x;
        case 2:
            return x * x;
        case 3:
            return x * x * x;
        case 4:
            return x * x * x * x;
        }
        return ipowf(x, n);
    }
    static float adjustDistanceIntensity(float maxDistance, float distance)
    {
        const float fadeEnd = 5000.0f;
        const float fadeStart = fadeEnd * 0.75f;
        if (maxDistance < fadeEnd) {
            return 1.0f;
        }
        if (distance <= fadeStart) {
            return 1.0f;
        }
        return 1.0f - (distance - fadeStart) * (1.0f / (fadeEnd - fadeStart));
    }

    // Creates the platform graphics manager.
    static cGraphicsMan* construct();
    static cGraphicsMan* TheGraphicsMan;
    void SkipNextPageFlip() { mSkipNextPageFlip = true; } // PSP name

    /* 0x000 */ t2Vector m_screenOffset;
    /* 0x008 */ int m_AIUpdatesPerRender;
    /* 0x00C */ int m_SpecularTextureId[kNumRenderStateQueryIds];
    /* 0x02C */ int m_PatchSpecularTextureId[kNumRenderStateQueryIds];
    /* 0x04C */ int m_SnowSparkleTextureId[kNumRenderStateQueryIds];
    /* 0x06C */ int m_RimTextureId[kNumRenderStateQueryIds];
    /* 0x08C */ int m_isInNIS[kNumRenderStateQueryIds];
    /* 0x0AC */ float m_SnowSparkleDensity[kNumRenderStateQueryIds];
    /* 0x0CC */ float m_DrawDistance[kNumRenderStateQueryIds];
    /* 0x0EC */ float m_FogDensity[kNumRenderStateQueryIds];
    /* 0x10C */ float m_FogColourR[kNumRenderStateQueryIds];
    /* 0x12C */ float m_FogColourG[kNumRenderStateQueryIds];
    /* 0x14C */ float m_FogColourB[kNumRenderStateQueryIds];
    /* 0x16C */ float m_FogNear[kNumRenderStateQueryIds];
    /* 0x18C */ float m_FogFar[kNumRenderStateQueryIds];
    /* 0x1AC */ float m_ScreenTintScaleR[kNumRenderStateQueryIds];
    /* 0x1CC */ float m_ScreenTintScaleG[kNumRenderStateQueryIds];
    /* 0x1EC */ float m_ScreenTintScaleB[kNumRenderStateQueryIds];
    /* 0x20C */ float m_ScreenTintOffsetR[kNumRenderStateQueryIds];
    /* 0x22C */ float m_ScreenTintOffsetG[kNumRenderStateQueryIds];
    /* 0x24C */ float m_ScreenTintOffsetB[kNumRenderStateQueryIds];
    /* 0x26C */ float mFarPlane;
    /* 0x270 */ int mNumViews;
    /* 0x274 */ int mViewIndex;
    /* 0x278 */ int mNumTextureFiles; // PSP names from here to m_drawStateStack (0x20 later there)
    /* 0x27C */ const char** mTextureFiles;
    /* 0x280 */ tTextureRef mTexRefs[256]; // copied in by SetTextureRefs
    /* 0xE80 */ int mNumTexRefs;
    /* 0xE84 */ sDrawState* m_pCurrentDrawState; // the top of the draw state stack
    /* 0xE88 */ sDrawState m_drawStateStack[kDrawStateStackSize];
    /* 0xED8 */ sDrawState m_activeDrawState; // the draw state last sent to the GS
    /* 0xEEC */ sTextureState* m_pCurrentTextureState; // PSP names
    /* 0xEF0 */ sTextureState m_textureStateStack[4];
    /* 0xF00 */ sTextureState m_activeTextureState;
    /* 0xF04 */ tARGB m_constantColours[2]; // PSP names
    /* 0xF24 */ tARGB m_lastConstantColours[2];
    /* 0xF44 */ bool mSkipNextPageFlip; // PSP name (0xF50 there, also just before m_blendedMatrixHistory)
    // The blended matrices seen so far (PSP names), so that near-equal ones share their weights.
    /* 0xF48 */ tMdfBlendedMatrix* m_blendedMatrixHistory;
    /* 0xF4C */ int m_blendedMatrixHistorySize;
    /* 0xF50 */ int m_EffectTexMap[86]; // _EffectTexMap[86] in the PSP build
    /* 0x10A8 */ int mSpecTexID;          // PSP names; the PSP has them right after _EffectTexMap too
    /* 0x10AC */ int mPatchSpecTexID;
    /* 0x10B0 */ int mCharSpecTexID[10]; // PSP name; // cFXLoader copies m_EffectTexMap[71..80] here
    // vtable pointer at 0x10D8
};


// Inline bodies; their out-of-line copies are in inline/graphicsman_393FA8.cpp.

inline void cGraphicsMan::SetDTV(bool Enable) {}

// The base graphics manager has no DTV mode (PSP name).
inline bool cGraphicsMan::GetDTV() const
{
    return false;
}

inline void cGraphicsMan::SetScreenOffset(int x, int y)
{
    m_screenOffset.Vector.X = x;
    m_screenOffset.Vector.Y = y;
}

inline int cGraphicsMan::GetScreenXOffset()
{
    return (int)m_screenOffset.Vector.X;
}

inline int cGraphicsMan::GetScreenYOffset()
{
    return (int)m_screenOffset.Vector.Y;
}

inline void cGraphicsMan::SetAIUpdatesPerRender(int aiupdatesperrender) {}

inline bool cGraphicsMan::IsRenderReady()
{
    return true;
}

inline bool cGraphicsMan::IsRenderIdle()
{
    return true;
}

inline void cGraphicsMan::SetNumViews(int numViews)
{
    mNumViews = numViews;
}

inline int cGraphicsMan::GetNumViews() const
{
    return mNumViews;
}

inline void cGraphicsMan::SetViewIndex(int viewIndex)
{
    mViewIndex = viewIndex;
}

inline int cGraphicsMan::GetViewIndex() const
{
    return mViewIndex;
}

inline void cGraphicsMan::setSpecularTextureId(int value, eRenderStateQueryId id)
{
    m_SpecularTextureId[id] = value;
}

inline int cGraphicsMan::getSpecularTextureId(eRenderStateQueryId id) const
{
    return m_SpecularTextureId[id];
}

inline void cGraphicsMan::setPatchSpecularTextureId(int id, eRenderStateQueryId queryid)
{
    m_PatchSpecularTextureId[queryid] = id;
}

inline int cGraphicsMan::getPatchSpecularTextureId(eRenderStateQueryId queryid) const
{
    return m_PatchSpecularTextureId[queryid];
}

inline void cGraphicsMan::setSnowSparkleTextureId(int id, eRenderStateQueryId queryid)
{
    m_SnowSparkleTextureId[queryid] = id;
}

inline int cGraphicsMan::getSnowSparkleTextureId(eRenderStateQueryId queryid) const
{
    return m_SnowSparkleTextureId[queryid];
}

inline void cGraphicsMan::setRimTextureId(int value, eRenderStateQueryId id)
{
    m_RimTextureId[id] = value;
}

inline int cGraphicsMan::getRimTextureId(eRenderStateQueryId id) const
{
    return m_RimTextureId[id];
}

inline void cGraphicsMan::setisInNIS(int id, eRenderStateQueryId queryid)
{
    m_isInNIS[queryid] = id;
}

inline int cGraphicsMan::getisInNIS(eRenderStateQueryId queryid) const
{
    return m_isInNIS[queryid];
}

inline void cGraphicsMan::setSnowSparkleDensity(float id, eRenderStateQueryId queryid)
{
    m_SnowSparkleDensity[queryid] = id;
}

inline float cGraphicsMan::getSnowSparkleDensity(eRenderStateQueryId id) const
{
    return m_SnowSparkleDensity[id];
}

inline void cGraphicsMan::setDrawDistance(float id, eRenderStateQueryId queryid)
{
    m_DrawDistance[queryid] = id;
}

inline float cGraphicsMan::getDrawDistance(eRenderStateQueryId id) const
{
    return m_DrawDistance[id];
}

inline void cGraphicsMan::setFogDensity(float id, eRenderStateQueryId queryid)
{
    m_FogDensity[queryid] = id;
}

inline float cGraphicsMan::getFogDensity(eRenderStateQueryId queryid) const
{
    return m_FogDensity[queryid];
}

inline void cGraphicsMan::setFogColourR(float id, eRenderStateQueryId queryid)
{
    m_FogColourR[queryid] = id;
}

inline float cGraphicsMan::getFogColourR(eRenderStateQueryId queryid) const
{
    return m_FogColourR[queryid];
}

inline void cGraphicsMan::setFogColourG(float id, eRenderStateQueryId queryid)
{
    m_FogColourG[queryid] = id;
}

inline float cGraphicsMan::getFogColourG(eRenderStateQueryId queryid) const
{
    return m_FogColourG[queryid];
}

inline void cGraphicsMan::setFogColourB(float id, eRenderStateQueryId queryid)
{
    m_FogColourB[queryid] = id;
}

inline float cGraphicsMan::getFogColourB(eRenderStateQueryId queryid) const
{
    return m_FogColourB[queryid];
}

inline void cGraphicsMan::setFogNear(float id, eRenderStateQueryId queryid)
{
    m_FogNear[queryid] = id;
}

inline float cGraphicsMan::getFogNear(eRenderStateQueryId id) const
{
    return m_FogNear[id];
}

inline void cGraphicsMan::setFogFar(float id, eRenderStateQueryId queryid)
{
    m_FogFar[queryid] = id;
}

inline float cGraphicsMan::getFogFar(eRenderStateQueryId id) const
{
    return m_FogFar[id];
}

inline void cGraphicsMan::setScreenTintScaleR(float id, eRenderStateQueryId queryid)
{
    m_ScreenTintScaleR[queryid] = id;
}

inline float cGraphicsMan::getScreenTintScaleR(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleR[id];
}

inline void cGraphicsMan::setScreenTintScaleG(float id, eRenderStateQueryId queryid)
{
    m_ScreenTintScaleG[queryid] = id;
}

inline float cGraphicsMan::getScreenTintScaleG(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleG[id];
}

inline void cGraphicsMan::setScreenTintScaleB(float id, eRenderStateQueryId queryid)
{
    m_ScreenTintScaleB[queryid] = id;
}

inline float cGraphicsMan::getScreenTintScaleB(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleB[id];
}

inline void cGraphicsMan::setScreenTintOffsetR(float id, eRenderStateQueryId queryid)
{
    m_ScreenTintOffsetR[queryid] = id;
}

inline float cGraphicsMan::getScreenTintOffsetR(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetR[id];
}

inline void cGraphicsMan::setScreenTintOffsetG(float id, eRenderStateQueryId queryid)
{
    m_ScreenTintOffsetG[queryid] = id;
}

inline float cGraphicsMan::getScreenTintOffsetG(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetG[id];
}

inline void cGraphicsMan::setScreenTintOffsetB(float id, eRenderStateQueryId queryid)
{
    m_ScreenTintOffsetB[queryid] = id;
}

inline float cGraphicsMan::getScreenTintOffsetB(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetB[id];
}

// Not implemented here: always returns opaque magenta.
inline tARGB cGraphicsMan::GetTexel(unsigned int textureId, float u, float v, eGMFilterMode filter)
{
    return tARGB(1.0f, 1.0f, 0.0f, 1.0f);
}

#endif /* RENDER_GRAPHICSMAN_H */
