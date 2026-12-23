#ifndef REALTIMER_H
#define REALTIMER_H

#include "common.h"

// EA realtimer library (C).
extern "C" {
// Start and stop timer 1 (names from the PSP build and FIFA 2005; tmrint is the PSP's static name).
int TIMER_init(int hz);
void TIMER_restore(void);
int tmrint(int cause);
// hTimerId (a PSP name) is the AddIntcHandler id; timer 1's compare step; the two tick counts tmrint advances;
// its eight client functions; horizontal blanks per second.
extern int hTimerId;
extern unsigned short uSecTime;
// The tick counts are volatile: the timer interrupt advances them while other code waits on them.
extern volatile int ticks;
extern volatile int libticks;
extern void (*tmrsub[8])(void);
// Nonzero while in a timer client or other interrupt handler; the thread and mutex code then uses the i... calls
// (PSP name).
extern int bInTimerSubroutine;
// Alarm ticks (horizontal syncs) per second: 15750, 15625 or 28800, set by TIMER_setvideomode for the video mode
// (realcore/system/cmn/realexit).
extern int timerlinerate;
// Sets timerlinerate for a video mode (1, 2 or 3).
void TIMER_setvideomode(int mode);
void TIMER_waitticks(int ticks);
// The timer's tick rate (PSP name; TIMER_init sets it).
extern int TIMERhz LIBRARY_DATA;
// Returns TIMERhz (PSP name).
int TIMER_getfrequency();
// The tick count the timer interrupt advances (name from the PSP build and FIFA 2005).
int TIMER_gettick();
// Ticks since the last call (FIFA 2005's name).
int TIMER_elapsedticks(void);
// Unnamed (in no symbol table): a timeout. Start it, wait for it, test it.
void TIMER_reset(void); // clears the tick bookkeeping
void TIMER_settimeout(int ticks);
void TIMER_waittimeout(void);
int TIMER_testtimeout(void);
#ifndef VERSION_US
// PAL only (realcore/system/ps2/addtimer; PSP names): add or remove one of the eight tmrsub client functions.
void TIMER_addtask(void (*func)(void));
void TIMER_removetask(void (*func)(void));
#endif
}

#endif /* REALTIMER_H */
