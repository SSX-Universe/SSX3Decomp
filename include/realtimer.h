#ifndef REALTIMER_H
#define REALTIMER_H

// EA realtimer library (C).
extern "C" {
// Start and stop timer 1 (names from the PSP build and FIFA 2005; tmrint is the PSP's static name).
int TIMER_init(int hz);
void TIMER_restore(void);
int tmrint(int cause);
// hTimerId (a PSP name) is the AddIntcHandler id; timer 1's compare step; the two tick counts tmrint advances;
// its eight client functions; horizontal blanks per second.
extern int hTimerId;
extern unsigned short D_00450DE0;
// The tick counts are volatile: the timer interrupt advances them while other code waits on them.
extern volatile int D_00450DCC[];
extern volatile int D_00450DD0;
extern void (*D_00450DA8[])(void);
// Nonzero while in a timer client or other interrupt handler; the thread and mutex code then uses the i... calls
// (PSP name).
extern int bInTimerSubroutine;
extern int D_00450DA0;
// Sets D_00450DA0 for a video mode (1, 2 or 3).
void func_003E6690(int mode);
void TIMER_waitticks(int ticks);
// The timer's tick rate (PSP name; TIMER_init sets it).
extern int TIMERhz;
// Returns TIMERhz (PSP name).
int TIMER_getfrequency();
// The tick count the timer interrupt advances (name from the PSP build and FIFA 2005).
int TIMER_gettick();
// Ticks since the last call (FIFA 2005's name).
int TIMER_elapsedticks(void);
// Unnamed (in no symbol table): a timeout. Start it, wait for it, test it.
void func_003E4F08(int ticks);
void func_003E4F40(void);
int func_003E4F80(void);
}

#endif /* REALTIMER_H */
