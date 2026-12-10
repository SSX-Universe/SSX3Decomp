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

// One register of the save and restore below, through $2.
#define SAVE_FPR(n, offset) "mfc1 $2, $f" #n "\n" "sd $2, " #offset "(%0)\n"
#define LOAD_FPR(n, offset) "ld $2, " #offset "(%0)\n" "mtc1 $2, $f" #n "\n"

INCLUDE_ASM("render/bxps2intc", func_00362120__FPUl);
#ifdef SKIP_ASM
void func_00362120(unsigned long* registers)
{
    asm volatile(
        ".set push\n"
        ".set noreorder\n"
        "por $2, $0, $0\n"
        SAVE_FPR(0, 0x0)
        SAVE_FPR(1, 0x8)
        SAVE_FPR(2, 0x10)
        SAVE_FPR(3, 0x18)
        SAVE_FPR(4, 0x20)
        SAVE_FPR(5, 0x28)
        SAVE_FPR(6, 0x30)
        SAVE_FPR(7, 0x38)
        SAVE_FPR(8, 0x40)
        SAVE_FPR(9, 0x48)
        SAVE_FPR(10, 0x50)
        SAVE_FPR(11, 0x58)
        SAVE_FPR(12, 0x60)
        SAVE_FPR(13, 0x68)
        SAVE_FPR(14, 0x70)
        SAVE_FPR(15, 0x78)
        SAVE_FPR(16, 0x80)
        SAVE_FPR(17, 0x88)
        SAVE_FPR(18, 0x90)
        SAVE_FPR(19, 0x98)
        SAVE_FPR(20, 0xA0)
        SAVE_FPR(21, 0xA8)
        SAVE_FPR(22, 0xB0)
        SAVE_FPR(23, 0xB8)
        SAVE_FPR(24, 0xC0)
        SAVE_FPR(25, 0xC8)
        SAVE_FPR(26, 0xD0)
        SAVE_FPR(27, 0xD8)
        SAVE_FPR(28, 0xE0)
        SAVE_FPR(29, 0xE8)
        SAVE_FPR(30, 0xF0)
        SAVE_FPR(31, 0xF8)
        ".set pop\n"
        :
        : "r"(registers)
        : "$2", "memory");
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00362230__FPCUl);
#ifdef SKIP_ASM
void func_00362230(const unsigned long* registers)
{
    asm volatile(
        ".set push\n"
        ".set noreorder\n"
        "por $2, $0, $0\n"
        LOAD_FPR(0, 0x0)
        LOAD_FPR(1, 0x8)
        LOAD_FPR(2, 0x10)
        LOAD_FPR(3, 0x18)
        LOAD_FPR(4, 0x20)
        LOAD_FPR(5, 0x28)
        LOAD_FPR(6, 0x30)
        LOAD_FPR(7, 0x38)
        LOAD_FPR(8, 0x40)
        LOAD_FPR(9, 0x48)
        LOAD_FPR(10, 0x50)
        LOAD_FPR(11, 0x58)
        LOAD_FPR(12, 0x60)
        LOAD_FPR(13, 0x68)
        LOAD_FPR(14, 0x70)
        LOAD_FPR(15, 0x78)
        LOAD_FPR(16, 0x80)
        LOAD_FPR(17, 0x88)
        LOAD_FPR(18, 0x90)
        LOAD_FPR(19, 0x98)
        LOAD_FPR(20, 0xA0)
        LOAD_FPR(21, 0xA8)
        LOAD_FPR(22, 0xB0)
        LOAD_FPR(23, 0xB8)
        LOAD_FPR(24, 0xC0)
        LOAD_FPR(25, 0xC8)
        LOAD_FPR(26, 0xD0)
        LOAD_FPR(27, 0xD8)
        LOAD_FPR(28, 0xE0)
        LOAD_FPR(29, 0xE8)
        LOAD_FPR(30, 0xF0)
        LOAD_FPR(31, 0xF8)
        ".set pop\n"
        :
        : "r"(registers)
        : "$2", "memory");
}
#endif

INCLUDE_ASM("render/bxps2intc", func_00362340__Fi);
#ifdef SKIP_ASM
// The VIF1 interrupt handler: restarts a stalled VIF1 and counts the interrupt.
int func_00362340(int cause)
{
    unsigned long fpRegisters[32];

    func_00362120(fpRegisters);
    tUnknownPS2IntC* intc = &gPS2IntC;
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
