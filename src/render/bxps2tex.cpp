#include "common.h"
#include "bx/memman.h"
#include "render/bxps2tex.h"

INCLUDE_ASM("render/bxps2tex", func_00365E40);

INCLUDE_ASM("render/bxps2tex", func_00365F68);

INCLUDE_ASM("render/bxps2tex", func_00365FA8);

INCLUDE_ASM("render/bxps2tex", func_00365FE8);

INCLUDE_ASM("render/bxps2tex", func_00366008);

INCLUDE_ASM("render/bxps2tex", func_003660A8);

INCLUDE_ASM("render/bxps2tex", func_00366238);

INCLUDE_ASM("render/bxps2tex", func_003662D0);

INCLUDE_ASM("render/bxps2tex", func_003663D8);

INCLUDE_ASM("render/bxps2tex", func_00366548);

INCLUDE_ASM("render/bxps2tex", func_00366618);

INCLUDE_ASM("render/bxps2tex", func_003666F8);

INCLUDE_ASM("render/bxps2tex", func_003667F8);

INCLUDE_ASM("render/bxps2tex", func_00366888);

INCLUDE_ASM("render/bxps2tex", func_003668F8);

INCLUDE_ASM("render/bxps2tex", func_003669F0);

INCLUDE_ASM("render/bxps2tex", func_00366CE0);

INCLUDE_ASM("render/bxps2tex", func_00366DD8);

INCLUDE_ASM("render/bxps2tex", func_00366E30);

INCLUDE_ASM("render/bxps2tex", func_00366E90);

INCLUDE_ASM("render/bxps2tex", func_00366FE0);

INCLUDE_ASM("render/bxps2tex", func_00366FE8);

INCLUDE_ASM("render/bxps2tex", func_00367078);

INCLUDE_ASM("render/bxps2tex", func_003670E0);

INCLUDE_ASM("render/bxps2tex", NewNonBindTexID__10cPS2TexMan);
#ifdef SKIP_ASM
// Takes a slot off the free list and gives it a new texture record. Returns the slot index.
int cPS2TexMan::NewNonBindTexID()
{
    tPS2TexSlot* slot = FreeNonBindSlot;
    int id = slot - TexSlots;
    FreeNonBindSlot = slot->NextFree;
    NumNonBindTextures++;
    TexSlots[id].Info = new ("NBTexInfo", 0x21000000, 0) tPS2TexInfo;
    return id;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003671C8);

INCLUDE_ASM("render/bxps2tex", func_00367230);

INCLUDE_ASM("render/bxps2tex", NewBindTexID__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::NewBindTexID(int id)
{
    TexSlots[id].Info = new ("BTexInfo", 0x21000000, 0) tPS2TexInfo;
    NumBindTextures++;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003672C0);

INCLUDE_ASM("render/bxps2tex", func_00367310);

INCLUDE_ASM("render/bxps2tex", func_00367340);

INCLUDE_ASM("render/bxps2tex", func_00367360);

INCLUDE_ASM("render/bxps2tex", func_003673D0__Fv);

INCLUDE_ASM("render/bxps2tex", func_003673D8);

INCLUDE_RODATA("render/bxps2tex", D_00492068);

INCLUDE_RODATA("render/bxps2tex", D_00492078);

INCLUDE_ASM("render/bxps2tex", func_00367440);

INCLUDE_ASM("render/bxps2tex", func_00367B60);

INCLUDE_ASM("render/bxps2tex", func_00367BC0);

INCLUDE_ASM("render/bxps2tex", func_00367CD0);

INCLUDE_ASM("render/bxps2tex", func_00367D20);

INCLUDE_ASM("render/bxps2tex", func_00367DB8);

INCLUDE_ASM("render/bxps2tex", func_00367F18);

INCLUDE_ASM("render/bxps2tex", func_00368138);

INCLUDE_ASM("render/bxps2tex", func_00368170);

INCLUDE_ASM("render/bxps2tex", func_003684F0);

INCLUDE_ASM("render/bxps2tex", func_00368660);

INCLUDE_ASM("render/bxps2tex", func_00368970);

INCLUDE_ASM("render/bxps2tex", func_00369098);

INCLUDE_ASM("render/bxps2tex", func_00369130);

