#ifndef REALTIMER_H
#define REALTIMER_H

// EA realtimer library (C).
extern "C" {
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
