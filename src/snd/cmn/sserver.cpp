#include "common.h"
#include "snd.h"

// The variabletimertick value SNDSYSI_variabletimerservice last saw (lastTick: a static of sserver.c in the MOH, NASCAR and
// GoldenEye GameCube symbol maps).
int lastTick = 0;

namespace Snd {
void DefaultMutexLockFn();
void DefaultMutexUnlockFn();
}
void (*gMutexLockFn)() = Snd::DefaultMutexLockFn;
void (*gMutexUnlockFn)() = Snd::DefaultMutexUnlockFn;

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_variabletimerservice__Fv);
#ifdef SKIP_ASM
void SNDSYSI_variabletimerservice()
{
    if (sndgs.variabletimertick != lastTick) {
        lastTick = sndgs.variabletimertick;
        for (SNDTIMERCLIENT* client = sndgs.variabletimerclients; client; client = client->pnext) {
            client->func(client->data);
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_timerservice__Fi);
#ifdef SKIP_ASM
// Runs the 100 Hz server as often as needed to keep up with a timer calling this at hz.
void SNDSYSI_timerservice(int timerhertz)
{
    if (sndgs.installed) {
        if (timerhertz != sndgs.currenttimerhz) {
            sndgs.currenttimerhz = timerhertz;
            sndgs.audiotick = 0;
            sndgs.servertick = 0;
        }
        sndgs.servertick++;
        unsigned int target = sndgs.servertick * 100 / timerhertz;
        while (target >= sndgs.audiotick) {
            SNDSYSI_100hzserver();
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_100hzserver__Fv);
#ifdef SKIP_ASM
// Runs the 100 Hz clients, then steps every playing channel's LFOs, fade and envelope.
void SNDSYSI_100hzserver()
{
    sndgs.audiotick++;
    iSNDserve();
    for (int client = 0; client < sndgs.numserverclients100hz; client++) {
        sndgs.serverclient100hz[client]();
    }
    for (int i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];
        if (chan->status == 1 && chan->handle >= 0) {
            if (chan->ppitchlfo) {
                if (++chan->curpitchlfoentry >= chan->pitchlfolength) {
                    chan->curpitchlfoentry = 0;
                }
                chan->detunepitch = 0;
                iSNDcalcpitch(i);
                SNDPLATFORM_setpitch(i);
            }
            int update = 0;
            if (chan->pvollfo) {
                update = 1;
                if (++chan->curvollfoentry >= chan->vollfolength) {
                    chan->curvollfoentry = 0;
                }
            }
            if (chan->fadePer100Hz != 0) {
                chan->programmedVol += chan->fadePer100Hz;
                update = 1;
                if (chan->fadePer100Hz < 0) {
                    if (chan->programmedVol <= chan->fadeTargetVol) {
                        chan->programmedVol = chan->fadeTargetVol;
                        chan->fadePer100Hz = 0;
                    }
                } else {
                    if (chan->programmedVol >= chan->fadeTargetVol) {
                        chan->programmedVol = chan->fadeTargetVol;
                        chan->fadePer100Hz = 0;
                    }
                }
                if (chan->programmedVol < 0) {
                    SNDstop(chan->handle);
                    continue;
                }
            }
            chan->envduration--;
            if (chan->envpertick != 0) {
                chan->envvol += chan->envpertick;
                update = 1;
            }
            if (chan->envduration == 0) {
                if (++chan->curenvelope >= chan->numenvelopes) {
                    SNDstop(chan->handle);
                    continue;
                }
                ENVELOPE* envelope = &chan->paenvelope[chan->curenvelope];
                chan->envduration = envelope->duration;
                if (chan->envduration < 0) {
                    chan->envduration = 0x7FFFFFFF;
                }
                chan->envpertick = ((envelope->targetvol << 16) - chan->envvol) / chan->envduration;
            }
            if (update) {
                iSNDcalcvol(i);
                if (chan->handle >= 0) {
                    SNDPLATFORM_setvol(i);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sserver", DefaultMutexLockFn__3Sndv);
#ifdef SKIP_ASM
// The default lock and unlock hooks of SNDSYS_entercritical and SNDSYS_leavecritical.
namespace Snd {
void DefaultMutexLockFn()
{
    SNDI_mutexlock();
}
}
#endif

INCLUDE_ASM("snd/cmn/sserver", DefaultMutexUnlockFn__3Sndv);
#ifdef SKIP_ASM
namespace Snd {
void DefaultMutexUnlockFn()
{
    SNDI_mutexunlock();
}
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_entercritical);
#ifdef SKIP_ASM
void SNDSYS_entercritical()
{
    gMutexLockFn();
    sndgs.incritical++;
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_leavecritical);
#ifdef SKIP_ASM
void SNDSYS_leavecritical()
{
    sndgs.incritical--;
    gMutexUnlockFn();
}
#endif
