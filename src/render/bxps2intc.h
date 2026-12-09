#ifndef RENDER_BXPS2INTC_H
#define RENDER_BXPS2INTC_H

// The EE interrupt and DMA handler table (render/bxps2intc.cpp). The class name isn't known; the member names
// mIntCID and mDMACID and the constants are from the July 17 prototype's asserts ("mIntCID[Interrupt] == -1",
// "0 <= Channel && Channel < kMaxDMAs"). The instance is gPS2IntC (a descriptive name).
class tUnknownPS2IntC {
public:
    enum { kMaxInterrupts = 16, kMaxDMAs = 16 };
    void func_00361F90(); // unnamed; empty on the PS2 (cPS2GraphicsMan::DrawFrame calls it)

    void func_00361E30(); // unnamed; installs the VIF1 (5) and VU1 (7) interrupt handlers
    void func_00361E80(); // unnamed; removes them
    void func_00361EB8(); // unnamed; marks every slot free, clears the counters and installs the handlers
    void func_00361F40(); // unnamed; shuts down (removes the handlers)
    void func_00361F60(); // unnamed; clears the counters
    // Unnamed: add and remove an interrupt handler, keeping its id in mIntCID.
    void func_00361F98(int Interrupt, int (*handler)(int), int next);
    void func_00362008(int Interrupt);
    // Unnamed: the same for a DMA channel and mDMACID.
    void func_00362058(int Channel, int (*handler)(int), int next);
    void func_003620C8(int Channel);

    /* 0x00 */ int mIntCID[kMaxInterrupts]; // -1 when free
    /* 0x40 */ int mDMACID[kMaxDMAs];
    // Three pairs of counters; the VIF1 handler counts in the first (member names not known).
    /* 0x80 */ struct {
        int Unknown0;
        int Unknown4;
    } Unknown80[3];
};

// The VIF1 and VU1 interrupt handlers (hand-written: they save the FPU registers and end with ei).
int func_00362340(int cause);
int func_003623A8(int cause);

extern tUnknownPS2IntC gPS2IntC;

// Save and restore the 32 FPU registers (hand-written asm in this unit).
extern "C" void func_00362120(unsigned long* registers);
extern "C" void func_00362230(const unsigned long* registers);

#endif /* RENDER_BXPS2INTC_H */
