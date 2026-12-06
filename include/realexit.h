#ifndef REALEXIT_H
#define REALEXIT_H

// EA RealCore exit handlers (realcore/system/cmn/realexit, C linkage). Names from the PSP build.
extern "C" {
// Calls every registered exit function, last registered first, and clears the table.
void REAL_restore(void);
// REAL_restore, then stops at a break instruction.
void REAL_exit(void);
// Registers an exit function (up to 64; registering one twice does nothing).
void REAL_addexit(void (*func)(void));
// Takes an exit function out of the table (FIFA 2005's name).
void REAL_removeexit(void (*func)(void));
}

#endif /* REALEXIT_H */
