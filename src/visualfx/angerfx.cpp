#include "common.h"
#include "visualfx/angerfx.h"
#include "bx/memman.h"
#ifdef SKIP_ASM
#include "be/beintaggression.h"
#include "eamath.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "replay/replay.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"
#include "camera/cameratarget.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "animation/animmodel.h"
#endif

INCLUDE_RODATA("visualfx/angerfx", D_00487518);

INCLUDE_ASM("visualfx/angerfx", __8cAngerFXi);
#ifdef SKIP_ASM
cAngerFX::cAngerFX()
{
    Unknown04 = new ("cAngerFX", 0, 0) tAngerRecord[2];
    reset();
}
#endif

INCLUDE_ASM("visualfx/angerfx", _$_8cAngerFX);
#ifdef SKIP_ASM
cAngerFX::~cAngerFX()
{
    if (Unknown04) {
        delete[] Unknown04;
    }
}
#endif

INCLUDE_ASM("visualfx/angerfx", reset__8cAngerFX);
#ifdef SKIP_ASM
void cAngerFX::reset()
{
    MEM_fill(Unknown04, 0, sizeof(tAngerRecord) * 2);
}
#endif

INCLUDE_ASM("visualfx/angerfx", update__8cAngerFX);
#ifdef SKIP_ASM
// Updates the anger indicator of a computer rider for each viewing player: the aggression between the rider
// that player's camera follows and this one picks a colour and drives the level and the glow pulses.
void cAngerFX::update()
{
    if (isHuman()) {
        return;
    }
    for (unsigned int i = 0; i < SSXApp->Game->ViewMan->getNumView(); i++) {
        cRider* viewed = SSXApp->Game->ViewMan->getView(i)->getChaseController()->getTarget()->getRider();
        if (!viewed) {
            continue;
        }
        tAngerRecord* streamer = &Unknown04[i];
        if (mPlayingNIS) {
            streamer->Level = 0.0f;
            return;
        }
        int replayState = SSXApp->Game->Replay->State;
        bool inReplay = replayState != kGameRecording && replayState < kPreRace;
        if (inReplay) {
            streamer->Level = 0.0f;
            return;
        }
        cBEAggressionInterface* aggressionInterface = cBEAggressionInterface::getThis();
        int ownIndex = getAIIndex();
        int viewedIndex = viewed->getAIIndex();
        int aggression = aggressionInterface->getAggression(ownIndex, viewedIndex);
        int previous = streamer->Aggression;
        streamer->Aggression = aggression;
        if (aggression >= kAGG_CHASE) {
            streamer->Colour = gAngerColour1;
        } else if (aggression >= kAGG_HARD) {
            streamer->Colour = gAngerColour2;
        } else if (aggression >= kAGG_MOD) {
            streamer->Colour = gAngerColour3;
        } else {
            streamer->Colour = gAngerColour4;
        }
        if (aggression >= kAGG_MOD) {
            streamer->Level = rateslide(streamer->Level, 1.0f, 0.10000000894f);
        } else {
            streamer->Level = rateslide(streamer->Level, 0.0f, 1.0f / 15.0f);
        }
        streamer->Colour.A = streamer->Level * 0.8f;
        if (streamer->PulseA > 0 || previous != aggression) {
            streamer->PulseA++;
            streamer->PulseA %= 41;
        }
        if (streamer->PulseB > 0 || (aggression >= 4 && streamer->PulseA == 0)) {
            streamer->PulseB++;
            streamer->PulseB %= 31;
        }
        if (streamer->PulseC > 0 || previous < aggression) {
            if (previous < aggression) {
                streamer->PulseC = 0;
            }
            streamer->PulseC++;
            streamer->PulseC %= 24;
            if (streamer->PulseA > 0 || streamer->PulseB > 0) {
                streamer->PulseC = 0;
            }
        }
        float level = streamer->Level;
        float glowA = level * gAngerGlowAPulseA[streamer->PulseA] * gAngerGlowAPulseB[streamer->PulseB]
            * gAngerGlowAPulseC[streamer->PulseC];
        float glowB = level * gAngerGlowBPulseA[streamer->PulseA] * gAngerGlowBPulseB[streamer->PulseB]
            * gAngerGlowBPulseC[streamer->PulseC];
        streamer->GlowA = glowA;
        streamer->GlowB = glowB;
    }
}
#endif

INCLUDE_ASM("visualfx/angerfx", render__8cAngerFX);
#ifdef SKIP_ASM
// Fills one strip vertex (PSP name, as in cPlayerIndicatorFX's beam; the alpha is scaled by 128 on the PS2).
static inline void makebxvert(tBxVertex& vert, const t4Vector& l, const tARGB& col, float u, float v)
{
    vert.r = (int)(col.R * 255.0f);
    vert.g = (int)(col.G * 255.0f);
    vert.b = (int)(col.B * 255.0f);
    vert.a = (int)(col.A * 128.0f);
    vert.one = 1.0f;
    vert.p = l;
    vert.u = u;
    vert.v = v;
}

// Draws the anger glow of a computer rider for the current view: a camera-facing quad over its head, taller
// and wider with the glow pulses, faded out past 1500 units.
void cAngerFX::render()
{
    if (isHuman()) {
        return;
    }
    float fade = 1.0f;
    tAngerRecord* streamer = &Unknown04[SSXApp->Game->ViewMan->getCurrentViewNum()];
    if (streamer->Level == 0.0f) {
        return;
    }
    cGraphicsMan* gfx = cGraphicsMan::TheGraphicsMan;
    const t4Matrix* view = &gfx->GetView();
    const t4Matrix& headMat = AnimModel->SkelMatrices[HeadSkelIndex];
    t4Vector head = headMat.getOffset();
    t4Vector eye = *view * head;
    float depth = eye.Vector.Z;
    if (depth <= 0.0f) {
        return;
    }
    if (2000.0f <= depth) {
        return;
    }
    float widen = depth * 0.003f;
    float glowA = streamer->GlowA + widen;
    float glowB = streamer->GlowB + widen;
    if (1500.0f < depth) {
        fade = (2000.0f - depth) * 0.002f;
    }
    t4Vector right(view->Matrix.M[0][0], view->Matrix.M[1][0], view->Matrix.M[2][0], 0.0f);
    t4Vector up(view->Matrix.M[0][1], view->Matrix.M[1][1], view->Matrix.M[2][1], 0.0f);
    t4Vector low = head + up * 35.0f;
    t4Vector high = low + up * (glowB * 18.0f);
    t4Vector side = right * (glowA * 9.0f);

    cGraphicsMan::TheGraphicsMan->PushDrawState();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthMaskMode(GM_ZMASK_ON);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortMode(GM_SORT_TRANSLUCENT);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortRef(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(7);
    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(23), 0);
    tARGB colour = streamer->Colour;
    colour.A *= fade;
    tBxVertex verts[4];
    makebxvert(verts[0], low - side, colour, 0.0f, 1.0f);
    makebxvert(verts[1], low + side, colour, 1.0f, 1.0f);
    makebxvert(verts[2], high - side, colour, 0.0f, 0.0f);
    makebxvert(verts[3], high + side, colour, 1.0f, 0.0f);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif
