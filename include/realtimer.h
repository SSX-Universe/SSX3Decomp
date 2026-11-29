#ifndef REALTIMER_H
#define REALTIMER_H

// EA realtimer library (C).
extern "C" {
void TIMER_waitticks(int ticks);
int func_003E4E98(); // unnamed (between REAL_exit and TIMER_waitticks)
}

#endif /* REALTIMER_H */
