#include "common.h"
#include "render/bxps2intc.h"
#include "eekernel.h"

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

INCLUDE_ASM("render/bxps2intc", func_00361F90__Fv);
#ifdef SKIP_ASM
void func_00361F90() {}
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

INCLUDE_ASM("render/bxps2intc", func_003623A8__Fi);
