#ifndef REALTIMER_H
#define REALTIMER_H

// EA realtimer library (C).
extern "C" {
void TIMER_waitticks(int ticks);
// The timer's tick rate (PSP name; TIMER_init sets it).
extern int TIMERhz;
// Returns TIMERhz (PSP name).
int TIMER_getfrequency();
int func_003E4E98(); // unnamed (between REAL_exit and TIMER_waitticks)
}

#endif /* REALTIMER_H */
