#include "common.h"
#include "render/bxps2intc.h"
#include "eekernel.h"

#define VIF1_STAT (*reinterpret_cast<int*>(0x10003C00))
#define VIF1_FBRST (*reinterpret_cast<volatile int*>(0x10003C10))

INCLUDE_ASM("render/bxps2intc", func_00361E30__15tUnknownPS2IntC);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00361E30()
{
    func_00361F98(5, func_00362340, 0);
    func_00361F98(7, func_003623A8, 0);
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00361E80__15tUnknownPS2IntC);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00361E80()
{
    func_00362008(5);
    func_00362008(7);
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00361EB8__15tUnknownPS2IntC);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00361EB8()
{
    for (int i = kMaxInterrupts - 1; i >= 0; i--) {
        mIntCID[i] = -1;
    }
    int free = -1;
    for (int j = kMaxDMAs - 1; j >= 0; j--) {
        mDMACID[j] = free;
    }
    func_00361F60();
    func_00361E30();
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00361F40__15tUnknownPS2IntC);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00361F40()
{
    func_00361E80();
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00361F60__15tUnknownPS2IntC);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00361F60()
{
    for (int i = 0; i < 3; i++) {
        Unknown80[i].Unknown0 = 0;
        Unknown80[i].Unknown4 = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00361F90__15tUnknownPS2IntC);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00361F90() {}
#endif

INCLUDE_ASM("render/bxps2intc", func_00361F98__15tUnknownPS2IntCiPFi_ii);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00361F98(int Interrupt, int (*handler)(int), int next)
{
    DisableIntc(Interrupt);
    mIntCID[Interrupt] = AddIntcHandler(Interrupt, handler, next);
    EnableIntc(Interrupt);
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00362008__15tUnknownPS2IntCi);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00362008(int Interrupt)
{
    DisableIntc(Interrupt);
    int id = mIntCID[Interrupt];
    mIntCID[Interrupt] = -1;
    RemoveIntcHandler(Interrupt, id);
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00362058__15tUnknownPS2IntCiPFi_ii);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_00362058(int Channel, int (*handler)(int), int next)
{
    DisableDmac(Channel);
    mDMACID[Channel] = AddDmacHandler(Channel, handler, next);
    EnableDmac(Channel);
}
#endif

INCLUDE_ASM("render/bxps2intc", func_003620C8__15tUnknownPS2IntCi);
#ifdef SKIP_ASM
void tUnknownPS2IntC::func_003620C8(int Channel)
{
    DisableDmac(Channel);
    int id = mDMACID[Channel];
    mDMACID[Channel] = -1;
    RemoveDmacHandler(Channel, id);
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00362120);

INCLUDE_ASM("render/bxps2intc", func_00362230);

INCLUDE_ASM("render/bxps2intc", func_00362340__Fi);
#ifdef SKIP_ASM
// The VIF1 interrupt handler: restarts a stalled VIF1 and counts the interrupt.
int func_00362340(int cause)
{
    unsigned long fpRegisters[32];

    func_00362120(fpRegisters);
    tUnknownPS2IntC* intc = &D_005059D8;
    if (VIF1_STAT & 0x400) {
        VIF1_FBRST = 8;
    }
    intc->Unknown80[0].Unknown0++;
    func_00362230(fpRegisters);
    asm volatile("sync\n"
                 "ei");
    return 1;
}
#endif

INCLUDE_ASM("render/bxps2intc", func_003623A8__Fi);
#ifdef SKIP_ASM
// The VU1 interrupt handler: does nothing.
int func_003623A8(int cause)
{
    unsigned long fpRegisters[32];

    func_00362120(fpRegisters);
    func_00362230(fpRegisters);
    asm volatile("sync\n"
                 "ei");
    return 1;
}
#endif
