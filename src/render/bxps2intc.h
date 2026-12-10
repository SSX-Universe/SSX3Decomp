#ifndef RENDER_BXPS2INTC_H
#define RENDER_BXPS2INTC_H

// The EE interrupt and DMA handler table (render/bxps2intc.cpp). The class name isn't known; the member names
// mIntCID and mDMACID and the constants are from the July 17 prototype's asserts ("mIntCID[Interrupt] == -1",
// "0 <= Channel && Channel < kMaxDMAs"). The instance is gPS2IntC (a descriptive name).
class tUnknownPS2IntC {
public:
    enum { kMaxInterrupts = 16, kMaxDMAs = 16 };
    void func_00361F90(); // unnamed; empty on the PS2 (cPS2GraphicsMan::DrawFrame calls it)

    void addHandlers(); // unnamed; installs the VIF1 (5) and VU1 (7) interrupt handlers
    void removeHandlers(); // unnamed; removes them
    void init(); // unnamed; marks every slot free, clears the counters and installs the handlers
    void purge(); // unnamed; shuts down (removes the handlers)
    void resetCounters(); // unnamed; clears the counters
    // Unnamed: add and remove an interrupt handler, keeping its id in mIntCID.
    void addIntcHandler(int Interrupt, int (*handler)(int), int next); // descriptive name
    void removeIntcHandler(int Interrupt); // descriptive name
    // Unnamed: the same for a DMA channel and mDMACID.
    void addDmacHandler(int Channel, int (*handler)(int), int next); // descriptive name
    void removeDmacHandler(int Channel); // descriptive name

    /* 0x00 */ int mIntCID[kMaxInterrupts]; // -1 when free
    /* 0x40 */ int mDMACID[kMaxDMAs];
    // Three pairs of counters; the VIF1 handler counts in the first (member names not known).
    /* 0x80 */ struct {
        int Unknown0;
        int Unknown4;
    } Unknown80[3];
};

// The VIF1 and VU1 interrupt handlers (hand-written: they save the FPU registers and end with ei).
int vif1IntcHandler(int cause);
int vu1IntcHandler(int cause);

extern tUnknownPS2IntC gPS2IntC;

// Save and restore the 32 FPU registers (hand-written asm in this unit).
void saveRegisters(unsigned long* registers);
void restoreRegisters(const unsigned long* registers);

#endif /* RENDER_BXPS2INTC_H */
