#include "common.h"
#include "bx/memman.h"
#include "be/beintecon.h"

INCLUDE_ASM("be/beintecon", getThis__16cBEEconInterface);
#ifdef SKIP_ASM
// Same behaviour, partial: retail stores the inlined constructor's fields before `instance`, this build
// stores `instance` first (see docs/problematic_functions.md, the getThis singletons).
cBEEconInterface* cBEEconInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BEEconInt", 0, 0) cBEEconInterface;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintecon", func_00150928);

INCLUDE_ASM("be/beintecon", func_00150960);

INCLUDE_ASM("be/beintecon", getTotalMoneyEarned__C16cBEEconInterfacei13eBECharacters);

INCLUDE_ASM("be/beintecon", getTotalMoneyEarned__C16cBEEconInterfacei);
#ifdef SKIP_ASM
// 98.75%: the final add takes its operands the other way round. See docs/problematic_functions.md.
// Money is kept per character within each profile.
unsigned int cBEEconInterface::getTotalMoneyEarned(int rider) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return cBELibrary::profileLib[profile][character].mTotalMoneyEarned;
}
#endif

INCLUDE_ASM("be/beintecon", func_00150A58);

INCLUDE_ASM("be/beintecon", func_00150A90);

INCLUDE_ASM("be/beintecon", func_00150AE0);

INCLUDE_ASM("be/beintecon", func_00150B48);

INCLUDE_ASM("be/beintecon", func_00150B88);

INCLUDE_ASM("be/beintecon", func_00150C20);

INCLUDE_ASM("be/beintecon", func_00150E50);

INCLUDE_ASM("be/beintecon", func_00150E68);

INCLUDE_ASM("be/beintecon", func_00151040);

INCLUDE_ASM("be/beintecon", func_00151178);

INCLUDE_ASM("be/beintecon", func_001511B0);

