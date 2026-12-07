#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/satospkr", SNDI_equalpower__FP11SNDGAINPAIRiii);
#ifdef SKIP_ASM
void SNDI_equalpower(SNDGAINPAIR* gains, int az1, int az2, int az)
{
    float first = az1;
    float second = az2;
    float angle = az;

    first /= 65535.0f;
    second /= 65535.0f;
    angle /= 65535.0f;
    first *= 2.0f;
    second *= 2.0f;
    angle *= 2.0f;
    first *= 3.14159265f;
    second *= 3.14159265f;
    angle *= 3.14159265f;
    first -= second;
    angle -= second;
    angle /= first;
    angle *= 1.57079633f;
    gains->gain1 = SNDI_sin(angle);
    gains->gain2 = SNDI_cos(angle);
}
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_precalcaztospkrvol__Fv);
#ifdef SKIP_ASM
// The PSP build calls this (same name); the PS2 build has it inlined.
static inline int SNDI_ftoiround(float value)
{
    float half = 0.5f;
    if (value < 0.0f) {
        half = -0.5f;
    }
    return static_cast<int>(half + value);
}

// Builds each output channel's table of volumes by azimuth (256 steps per turn): the two speakers around an
// azimuth share it with equal power. turn is a full turn (65535).
// 72.86%: same behaviour (docs/problematic_functions.md).
void SNDI_precalcaztospkrvol()
{
    SNDGAINPAIR gains;
    unsigned short* cfg;
    int az;
    int angle;
    int i;
    int turn;

    SNDSYS_entercritical();
    sndaztospkr_buf = static_cast<unsigned char*>(SNDMEMI_allocz(D_0050A8E8.sso.set.outputchannels << 8));
    SNDSYS_leavecritical();
    for (i = 0; i < D_0050A8E8.sso.set.outputchannels; i++) {
        sndaztospkr[i] = sndaztospkr_buf + i * 0x100;
    }
    for (az = 0; az < 0x100; az++) {
        angle = az << 8;
        if (D_0050A8E8.sso.set.outputchannels == 1) {
            sndaztospkr[0][az] = 0x7F;
        } else {
            for (i = 0; i < D_0050A8E8.sso.set.outputchannels; i++) {
                sndaztospkr[i][az] = 0;
            }
            cfg = D_0050A8E8.sso.set.virtualspkrcfg3d[D_0050A8E8.sso.set.outputchannels - 1];
            if (cfg[0] >= angle) {
                if (D_0050A8E8.sso.set.outputchannels >= 5) {
                    SNDI_equalpower(&gains, cfg[0], cfg[1], angle);
                    sndaztospkr[0][az] = SNDI_ftoiround(gains.gain1 * 65535.0f) >> 8;
                    sndaztospkr[1][az] = SNDI_ftoiround(gains.gain2 * 65535.0f) >> 8;
                } else {
                    turn = 0xFFFF;
                    SNDI_equalpower(&gains, cfg[0], cfg[D_0050A8E8.sso.set.outputchannels - 1] - turn, angle);
                    sndaztospkr[0][az] = SNDI_ftoiround(gains.gain1 * 65535.0f) >> 8;
                    sndaztospkr[D_0050A8E8.sso.set.outputchannels - 1][az] = SNDI_ftoiround(gains.gain2 * 65535.0f) >> 8;
                }
            } else if (angle >= cfg[D_0050A8E8.sso.set.outputchannels - 1]) {
                turn = 0xFFFF;
                SNDI_equalpower(&gains, cfg[0], cfg[D_0050A8E8.sso.set.outputchannels - 1] - turn, angle - turn);
                sndaztospkr[0][az] = SNDI_ftoiround(gains.gain1 * 65535.0f) >> 8;
                sndaztospkr[D_0050A8E8.sso.set.outputchannels - 1][az] = SNDI_ftoiround(gains.gain2 * 65535.0f) >> 8;
            } else {
                for (i = 0; i < D_0050A8E8.sso.set.outputchannels; i++) {
                    if (angle >= cfg[i] && angle <= cfg[i + 1]) {
                        SNDI_equalpower(&gains, cfg[i], cfg[i + 1], angle);
                        sndaztospkr[i][az] = SNDI_ftoiround(gains.gain1 * 65535.0f) >> 8;
                        sndaztospkr[i + 1][az] = SNDI_ftoiround(gains.gain2 * 65535.0f) >> 8;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_aztospkrvol__FiPf);
#ifdef SKIP_ASM
void SNDI_aztospkrvol(int az, float* vol)
{
    int step = (az & 0xFFFF) >> 8;
    int i;

    for (i = 0; i < D_0050A8E8.sso.set.outputchannels; i++) {
        vol[i] = sndaztospkr[i][step] / 255.0f;
    }
}
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_freespkrtable__Fv);
#ifdef SKIP_ASM
void SNDI_freespkrtable()
{
    SNDSYS_entercritical();
    if (sndaztospkr) {
        SNDMEMI_free(sndaztospkr_buf);
    }
    SNDSYS_leavecritical();
}
#endif
