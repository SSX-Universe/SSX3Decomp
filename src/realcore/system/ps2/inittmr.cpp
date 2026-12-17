#include "common.h"
#include "eekernel.h"
#include "realexit.h"
#include "realtimer.h"
#include "abortmsg.h"

// This unit's .data: the timer subroutines, the rate and tick counts, the abort flag and handler, and tmrint's state.
void (*tmrsub[8])(void) = { 0 };
int TIMERhz = 0;
volatile int ticks = 0;
volatile int libticks = 0;
int REALabortflag = 0;
void (*REALabortmessage)(const char* format, ...) = SYSTEM_abortmessage;
int hTimerId = 0;
unsigned short uSecTime = 0;
int bInTimerSubroutine = 0;

// EE timers 0 and 1.
#define T0_COUNT (*reinterpret_cast<volatile int*>(0x10000000))
#define T0_MODE (*reinterpret_cast<volatile int*>(0x10000010))
#define T1_COUNT (*reinterpret_cast<volatile int*>(0x10000800))
#define T1_MODE (*reinterpret_cast<volatile int*>(0x10000810))
#define T1_COMP (*reinterpret_cast<volatile int*>(0x10000820))

INCLUDE_ASM("realcore/system/ps2/inittmr", TIMER_init);
#ifdef SKIP_ASM
// Starts timer 1 interrupting hz times a second (0 means 100) and returns the rate it got. Once, while the video
// mode's line rate (timerlinerate) isn't known, it also measures it with timer 0.
int TIMER_init(int hz)
{
    int clock;

    if (hTimerId != 0) {
        return TIMERhz;
    }
    if (hz == 0) {
        hz = 100;
    }
    if (hz < 3150) {
        if (hz < 196) {
            uSecTime = (0x8CA00 + hz / 2) / hz;
            TIMERhz = 0x8CA00 / uSecTime;
            clock = 2;
        } else {
            uSecTime = (0x8CA000 + hz / 2) / hz;
            TIMERhz = 0x8CA000 / uSecTime;
            clock = 1;
        }
    } else {
        uSecTime = (0x8CA0000 + hz / 2) / hz;
        TIMERhz = 0x8CA0000 / uSecTime;
        clock = 0;
    }
    T1_COUNT = 0;
    T1_COMP = uSecTime;
    T1_MODE = clock | 0x180;
    hTimerId = AddIntcHandler(INTC_TIM1, tmrint, 0);
    EnableIntc(INTC_TIM1);
    if (timerlinerate == 0) {
        // Count horizontal blanks for one second.
        int count = T0_COUNT;
        int mode = T0_MODE;
        int end;
        int lines;

        T0_MODE = 0x83;
        end = ticks + TIMERhz;
        while (ticks < end) {
        }
        lines = T0_COUNT - count;
        T0_COUNT = count;
        T0_COUNT = mode; // retail writes the saved mode to the count register
        if (lines < 0) {
            lines += 0x10000;
        }
        if (lines >= 15701 && lines < 15800) {
            TIMER_setvideomode(1);
        } else if (lines >= 15576 && lines < 15675) {
            TIMER_setvideomode(2);
        } else if (lines >= 28801 && lines < 32000) {
            TIMER_setvideomode(3);
        }
    }
    REAL_addexit(TIMER_restore);
    return TIMERhz;
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", TIMER_restore);
#ifdef SKIP_ASM
void TIMER_restore(void)
{
    if (hTimerId != 0) {
        T1_MODE = 0;
        DisableIntc(INTC_TIM1);
        RemoveIntcHandler(INTC_TIM1, hTimerId);
        hTimerId = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", tmrint);
#ifdef SKIP_ASM
// Timer 1's interrupt handler: moves the compare value on, advances the tick counts and calls the timer clients.
int tmrint(int cause)
{
    T1_COMP = uSecTime + T1_COMP - T1_COUNT;
    T1_COUNT = 0;
    T1_MODE |= 0x400;
    ticks++;
    libticks++;
    for (int i = 0; i < 8; i++) {
        if (tmrsub[i] != 0) {
            bInTimerSubroutine = 1;
            tmrsub[i]();
            bInTimerSubroutine = 0;
        }
    }
    asm volatile("sync\n"
                 "ei");
    return 0;
}
#endif
