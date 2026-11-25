#include "common.h"
#include "bx/memman.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("be/beintnetwork", getThis__19cBENetworkInterface);
#ifdef SKIP_ASM
// Same behaviour, 92-93%: retail stores the inlined constructor's fields before `instance`, this build
// stores `instance` first (see docs/problematic_functions.md, the getThis singletons).
cBENetworkInterface* cBENetworkInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BENetworkInt", 0, 0) cBENetworkInterface;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintnetwork", func_0014E130);

INCLUDE_ASM("be/beintnetwork", func_0014E1F8);

INCLUDE_ASM("be/beintnetwork", getSyncDataSize__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getSyncDataSize() const
{
    return 0xc44;
}
#endif

INCLUDE_ASM("be/beintnetwork", func_0014E2C8);

INCLUDE_ASM("be/beintnetwork", func_0014E5C8);

INCLUDE_ASM("be/beintnetwork", func_0014E9C0);

INCLUDE_ASM("be/beintnetwork", func_0014E9F8);

INCLUDE_ASM("be/beintnetwork", postInitBE__19cBENetworkInterface);

INCLUDE_ASM("be/beintnetwork", func_0014EB08);

