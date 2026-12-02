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
#endif

INCLUDE_ASM("visualfx/angerfx", __8cAngerFXi);
#ifdef SKIP_ASM
cAngerFX::cAngerFX()
{
    Unknown04 = new ("cAngerFX", 0, 0) tUnknownAngerStreamer[2];
    func_002D4BE0();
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

INCLUDE_ASM("visualfx/angerfx", func_002D4BE0__8cAngerFX);
#ifdef SKIP_ASM
void cAngerFX::func_002D4BE0()
{
    MEM_fill(Unknown04, 0, sizeof(tUnknownAngerStreamer) * 2);
}
#endif

INCLUDE_ASM("visualfx/angerfx", func_002D4C08__8cAngerFX);
#ifdef SKIP_ASM
// Updates the anger indicator of a computer rider for each viewing player: the aggression between the rider
// that player's camera follows and this one picks a colour and drives the level and the glow pulses.
void cAngerFX::func_002D4C08()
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
        if (aggression >= 4) {
            streamer->Colour = D_004D5B30;
        } else if (aggression >= 3) {
            streamer->Colour = D_004D5B40;
        } else if (aggression >= 2) {
            streamer->Colour = D_004D5B50;
        } else {
            streamer->Colour = D_004D5B60;
        }
        if (aggression >= 2) {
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

INCLUDE_ASM("visualfx/angerfx", func_002D5048__8cAngerFX);

