#include "common.h"
#include "visualfx/airstreamer.h"
#include "bx/memman.h"
#include "ai/ai.h"
#include "animation/animmodel.h"
#include "util/menu.h"
#include "ui/uivector.h"
#include "render/powerupfxtoggles.h"
#include "render/graphicsman.h"
#include "visualfx/visualeffectsman.h"
#include "visualfx/aivisualeffectsman.h"

INCLUDE_ASM("visualfx/airstreamer", __14cAirStreamerFXi);
#ifdef SKIP_ASM
cAirStreamerFX::cAirStreamerFX()
{
    StreamBuf = new ("cAirStreamerFX", 0, 0) tAirStreamerSeg[25];
    reset();
}
#endif

INCLUDE_ASM("visualfx/airstreamer", _$_14cAirStreamerFX);
#ifdef SKIP_ASM
cAirStreamerFX::~cAirStreamerFX()
{
    if (StreamBuf) {
        delete[] StreamBuf;
    }
}
#endif

INCLUDE_ASM("visualfx/airstreamer", reset__14cAirStreamerFX);
#ifdef SKIP_ASM
void cAirStreamerFX::reset()
{
    mMaxStreamerSegments = ViewIndex >= 0 ? 25 : 18;
    StreamBufHead = 0;
    StreamBufLen = 0;
    mVOffset = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/airstreamer", update__14cAirStreamerFX);
#ifdef SKIP_ASM
// While airborne, records the streamer's edge points beside the board
// each frame (a new segment every other AI tick); otherwise shrinks the streamer. Then scrolls the texture by
// the rider's speed.
void cAirStreamerFX::update()
{
    if (getMotionState() == MS_Air) {
        const t4Matrix& hipMat = AnimModel->SkelMatrices[HipSkelIndex];
        t4Vector hip = hipMat.getOffset();
        const t4Matrix& boardMat = AnimModel->SkelMatrices[BoardChildSkelIndex];
        t4Vector board = boardMat.getOffset();
        const t4Matrix& boardScaled = AnimModel->SkelMatricesScaled[BoardChildSkelIndex];
        t4Vector side = boardScaled.getXAxis();
        t4Vector centre = board - hip * 0.7f;
        StreamBuf[StreamBufHead].l = centre + side * 90.0f;
        StreamBuf[StreamBufHead].r = centre - side * 90.0f;
        if ((AITick() & 1) == 0) {
            int prev = StreamBufHead;
            StreamBufHead++;
            StreamBufHead %= 25;
            if (StreamBufLen < mMaxStreamerSegments) {
                StreamBufLen++;
            }
            StreamBuf[StreamBufHead] = StreamBuf[prev];
        }
    } else {
        StreamBufLen = rateslide(StreamBufLen, 0, 2);
    }
    mVOffset -= ~Velocity * (1.0f / 6000.0f);
    if (mVOffset < 0.0f) {
        mVOffset += 1.0f;
    }
    if (mVOffset > 1.0f) {
        mVOffset -= 1.0f;
    }
}
#endif

INCLUDE_ASM("visualfx/airstreamer", render__14cAirStreamerFX);
#ifdef SKIP_ASM
// kTrickBoostStreamerColour: the colour channels of a trick-boost streamer (0.5).
extern float kTrickBoostStreamerColour;

// Writes one streamer vertex: an 8-bit colour from colour (alpha out of 128), UVs and a position.
static inline void addStreamerVertex(tBxVertex* vertex, const tARGB& colour, float u, float v, const t4Vector& position)
{
    vertex->r = static_cast<int>(colour.R * 255.0f);
    vertex->g = static_cast<int>(colour.G * 255.0f);
    vertex->b = static_cast<int>(colour.B * 255.0f);
    vertex->a = static_cast<int>(colour.A * 128.0f);
    vertex->one = 1.0f;
    vertex->p = position;
    vertex->u = u;
    vertex->v = v;
}

// Draws the recorded segments, newest first, as two triangle strips
// (one per edge), fading out along the streamer. A trick boost makes it brighter, wider and scrolling.
void cAirStreamerFX::render()
{
    if (StreamBufLen < 2) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetDefaultDrawState();
    float alpha = 0.3f;
    bool boost = false;
    float vStart = 0.0f;
    if (cPowerUpFXToggles::m_TestTrickBoost || TrickBoostSec > 0.0f) {
        boost = true;
        alpha = 1.0f;
        cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(61), 0);
        cGraphicsMan::TheGraphicsMan->SetTextureClamp(GM_CLAMP_WRAPU_WRAPV);
        vStart = mVOffset;
    } else {
        cGraphicsMan::TheGraphicsMan->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV);
        cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(63), 0);
    }
    cGraphicsMan::TheGraphicsMan->SetDepthMask(GM_ZMASK_ON);
    cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_GREATER, GM_ATEST_NONE, 0x14);
    cGraphicsMan::TheGraphicsMan->SetAlphaSort(GM_SORT_OPAQUE, 0);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(8);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE);

    tBxVertex left[52];
    tBxVertex right[52];
    float v = vStart;
    int last = mMaxStreamerSegments - 1;
    float age = 0.0f;
    int count = 0;
    const t4Matrix& hipMat = AnimModel->SkelMatrices[HipSkelIndex];
    t4Vector offset = hipMat.getOffset() * 0.7f;
    float fadeScale = 1.0f / static_cast<float>(last * last);
    float vStep = 1.0f / static_cast<float>(StreamBufLen);
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    t4Vector l;
    t4Vector r;
    float width = 15.0f;
    const t4Matrix& boardScaled = AnimModel->SkelMatricesScaled[BoardChildSkelIndex];
    t4Vector side = boardScaled.getZAxis();
    if (boost) {
        colour = tARGB(1.0f, kTrickBoostStreamerColour, kTrickBoostStreamerColour, kTrickBoostStreamerColour);
        width = 37.5f;
    }
    t4Vector halfSide = side * (width * 0.5f);
    int index = StreamBufHead;
    for (int i = 0; i < StreamBufLen; i++) {
        if (index < 0) {
            index = 24;
        }
        colour.A = alpha * (1.0f - age * age * fadeScale);
        if (colour.A < 0.0f) {
            colour.A = 0.0f;
        }
        l = StreamBuf[index].l + offset;
        r = StreamBuf[index].r + offset;
        addStreamerVertex(&left[count], colour, 0.0f, v, l - halfSide);
        addStreamerVertex(&right[count], colour, 0.0f, v, r - halfSide);
        count++;
        addStreamerVertex(&left[count], colour, 1.0f, v, l + halfSide);
        addStreamerVertex(&right[count], colour, 1.0f, v, r + halfSide);
        count++;
        v += vStep;
        index--;
        age += 1.0f;
    }
    // tBxVertex has the layout of tBxVertex.
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(count, reinterpret_cast<const tBxVertex*>(left), 0);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(count, reinterpret_cast<const tBxVertex*>(right), 0);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

INCLUDE_ASM("visualfx/airstreamer", visualEffectsMan__Fv);
#ifdef SKIP_ASM
// Returns gVisualEffectsMan. It sits right before visualfx/visualeffectsman; no caller in retail, and neither
// the PSP map nor the July 17 linkonce names give an accessor for it.
cVisualEffectsMan* visualEffectsMan()
{
    return gVisualEffectsMan;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
float kIrradianceBlend = 0.5f;
#endif
float kTrickBoostStreamerColour = 0.5f;
cVisualEffectsMan* gVisualEffectsMan = 0;
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cAIVisualEffectsMan* gAIVisualEffectsMan = 0;
#endif
