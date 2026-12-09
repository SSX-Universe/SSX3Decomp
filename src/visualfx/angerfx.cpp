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

INCLUDE_ASM("visualfx/angerfx", __8cAngerFXi);
#ifdef SKIP_ASM
cAngerFX::cAngerFX()
{
    Unknown04 = new ("cAngerFX", 0, 0) tUnknownAngerStreamer[2];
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
    MEM_fill(Unknown04, 0, sizeof(tUnknownAngerStreamer) * 2);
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
        tUnknownAngerStreamer* streamer = &Unknown04[i];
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
            streamer->Colour = D_004D5B30;
        } else if (aggression >= kAGG_HARD) {
            streamer->Colour = D_004D5B40;
        } else if (aggression >= kAGG_MOD) {
            streamer->Colour = D_004D5B50;
        } else {
            streamer->Colour = D_004D5B60;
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
        float glowA = level * D_00488EA0[streamer->PulseA] * D_00488FF0[streamer->PulseB]
            * D_004890F0[streamer->PulseC];
        float glowB = level * D_00488F48[streamer->PulseA] * D_00489070[streamer->PulseB]
            * D_00489150[streamer->PulseC];
        streamer->GlowA = glowA;
        streamer->GlowB = glowB;
    }
}
#endif

INCLUDE_ASM("visualfx/angerfx", render__8cAngerFX);
#ifdef SKIP_ASM
// 82.52%: see docs/problematic_functions.md.
// Draws the anger glow of a computer rider for the current view: a camera-facing quad over its head, taller
// and wider with the glow pulses, faded out past 1500 units.
void cAngerFX::render()
{
    if (isHuman()) {
        return;
    }
    float fade = 1.0f;
    tUnknownAngerStreamer* streamer = &Unknown04[SSXApp->Game->ViewMan->getCurrentViewNum()];
    if (streamer->Level == 0.0f) {
        return;
    }
    cGraphicsMan* gfx = cGraphicsMan::TheGraphicsMan;
    const t4Matrix* view = &gfx->GetView();
    t4Vector head = AnimModel->SkelMatrices[HeadSkelIndex].getOffset();
    t4Vector eye = *view * head;
    float depth = eye.z;
    if (depth <= 0.0f) {
        return;
    }
    if (2000.0f <= depth) {
        return;
    }
    float widen = depth * 0.003f;
    if (1500.0f < depth) {
        fade = (2000.0f - depth) * 0.002f;
    }
    float glowA = streamer->GlowA + widen;
    float glowB = streamer->GlowB + widen;
    t4Vector right(view->Unknown00[0][0], view->Unknown00[1][0], view->Unknown00[2][0], 0.0f);
    t4Vector up(view->Unknown00[0][1], view->Unknown00[1][1], view->Unknown00[2][1], 0.0f);
    t4Vector low = head + up * 35.0f;
    t4Vector high = low + up * (glowB * 18.0f);
    t4Vector side = right * (glowA * 9.0f);

    cGraphicsMan::TheGraphicsMan->PushDrawState();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthMaskMode(1);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortMode(2);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortRef(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(7);
    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(23), 0);
    tARGB colour = streamer->Colour;
    colour.A *= fade;
    tUnknownMenuVertex verts[4];
    verts[0].Uv.x = 0.0f;
    verts[0].Uv.y = 1.0f;
    verts[0].Uv.z = 1.0f;
    verts[0].R = (int)(colour.R * 255.0f);
    verts[0].G = (int)(colour.G * 255.0f);
    verts[0].B = (int)(colour.B * 255.0f);
    verts[0].A = (int)(colour.A * 128.0f);
    verts[0].Position = low - side;
    verts[1].Uv.x = 1.0f;
    verts[1].Uv.y = 1.0f;
    verts[1].Uv.z = 1.0f;
    verts[1].R = (int)(colour.R * 255.0f);
    verts[1].G = (int)(colour.G * 255.0f);
    verts[1].B = (int)(colour.B * 255.0f);
    verts[1].A = (int)(colour.A * 128.0f);
    verts[1].Position = low + side;
    verts[2].Uv.x = 0.0f;
    verts[2].Uv.y = 0.0f;
    verts[2].Uv.z = 1.0f;
    verts[2].R = (int)(colour.R * 255.0f);
    verts[2].G = (int)(colour.G * 255.0f);
    verts[2].B = (int)(colour.B * 255.0f);
    verts[2].A = (int)(colour.A * 128.0f);
    verts[2].Position = high - side;
    verts[3].Uv.x = 1.0f;
    verts[3].Uv.y = 0.0f;
    verts[3].Uv.z = 1.0f;
    verts[3].R = (int)(colour.R * 255.0f);
    verts[3].G = (int)(colour.G * 255.0f);
    verts[3].B = (int)(colour.B * 255.0f);
    verts[3].A = (int)(colour.A * 128.0f);
    verts[3].Position = high + side;
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif
