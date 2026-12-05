#include "common.h"
#include "eamath.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "ai/player.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"
#include "input/paddevice.h"
#include "input/input.h"

INCLUDE_ASM("ai/player", func_00125B18__FPfP10cPadDeviceb);
#ifdef SKIP_ASM
// Decays the two rumble levels one tick and drives the two actuators of the pad from them. The g++ >? operator
// keeps the operand order of retail's max.s, which EA::Math::fMax does not here.
void func_00125B18(float* rumble, cPadDevice* pad, bool on)
{
    if (!on) {
        rumble[0] = rumble[1] = 0.0f;
        pad->clearAllVibrations();
    } else {
        float impact = rumble[0] * 0.91333336f - 18.518518f;
        float level = 0.0f;
        if (0.0f <= impact) {
            level = impact;
        }
        rumble[0] = level;
        rumble[1] *= 0.99166667f;
        if (pad->numActuators() == 2) {
            pad->setActuator(0, (((rumble[1] - 0.5f) * 0.01f) >? ((rumble[0] - 2.0f) / 972.22223f)) >? 0.0f);
            pad->setActuator(1, (((rumble[1] - 70.0f) * 0.00625f) >? ((rumble[0] - 100.0f) / 5000.0f)) >? 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("ai/player", __7cPlayeri);
#ifdef SKIP_ASM
cPlayer::cPlayer()
{
    Pad = 0;
    UnknownDFC = 0.0f;
    UnknownE00 = 0.0f;
    Human = true;
    ReplayCache = SSXApp->getGame()->getReplay()->addCache();
}
#endif

INCLUDE_ASM("ai/player", _$_7cPlayer);

INCLUDE_RODATA("ai/player", D_00458360);

INCLUDE_RODATA("ai/player", D_004583A8);

INCLUDE_ASM("ai/player", getGrabHeld__7cPlayer);
#ifdef SKIP_ASM
int cPlayer::getGrabHeld()
{
    if (Input->getState(kIS_Trick1)) {
        return 0;
    }
    if (Input->getState(kIS_Trick2)) {
        return 1;
    }
    if (Input->getState(kIS_Trick3)) {
        return 2;
    }
    if (Input->getState(kIS_Trick4)) {
        return 3;
    }
    if (Input->getState(kIS_Trick5)) {
        return 4;
    }
    if (Input->getState(kIS_Trick6)) {
        return 5;
    }
    if (Input->getState(kIS_Trick7)) {
        return 6;
    }
    if (Input->getState(kIS_Trick8)) {
        return 7;
    }
    if (Input->getState(kIS_Trick9)) {
        return 8;
    }
    if (Input->getState(kIS_Trick10)) {
        return 9;
    }
    if (Input->getState(kIS_Trick11)) {
        return 10;
    }
    if (Input->getState(kIS_Trick12)) {
        return 11;
    }
    if (Input->getState(kIS_Trick13)) {
        return 12;
    }
    if (Input->getState(kIS_Trick14)) {
        return 13;
    }
    if (Input->getState(kIS_Trick15)) {
        return 14;
    }
    return -1;
}
#endif

INCLUDE_ASM("ai/player", getUberGrindHeld__7cPlayer);
#ifdef SKIP_ASM
int cPlayer::getUberGrindHeld()
{
    if (Input->getState(kIS_UberGrind1)) {
        return 0;
    }
    if (Input->getState(kIS_UberGrind2)) {
        return 1;
    }
    if (Input->getState(kIS_UberGrind3)) {
        return 2;
    }
    if (Input->getState(kIS_UberGrind4)) {
        return 3;
    }
    return -1;
}
#endif

INCLUDE_ASM("ai/player", vibrationReset__7cPlayer);
#ifdef SKIP_ASM
// cRider slot 16 (0x4583A8): stops the pad rumble.
void cPlayer::vibrationReset()
{
    UnknownE00 = 0.0f;
    UnknownDFC = 0.0f;
}
#endif

INCLUDE_ASM("ai/player", vibrationBump__7cPlayerf);
#ifdef SKIP_ASM
// cRider slot 17 (0x4583A8): a wipeout hit the ground at this speed; keeps the largest.
void cPlayer::vibrationBump(float speed)
{
    UnknownDFC = EA::Math::fMax(speed, UnknownDFC);
}
#endif

INCLUDE_ASM("ai/player", vibrationRumble__7cPlayerf);
#ifdef SKIP_ASM
// cRider slot 18 (0x4583A8): the get-up rumble.
void cPlayer::vibrationRumble(float amount)
{
    UnknownE00 = amount;
}
#endif

INCLUDE_ASM("ai/player", vibrationUpdate__7cPlayer);
#ifdef SKIP_ASM
// cRider slot 19 (0x4583A8): passes the rumble to the pad. It stays off while a replay plays back.
void cPlayer::vibrationUpdate()
{
    if (Pad) {
        bool on = false;
        cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        if (players->getUseDualShock(getAIIndex())) {
            on = !SSXApp->getGame()->getReplay()->isPlayback();
        }
        func_00125B18(&UnknownDFC, Pad, on);
    }
}
#endif

INCLUDE_ASM("ai/player", getControlCmd__7cPlayerR11tControlCmd);

