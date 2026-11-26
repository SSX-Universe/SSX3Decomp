#include "common.h"
#include "bx/memman.h"
#include "be/beintnetwork.h"
#include "be/belibrary.h"

INCLUDE_ASM("be/beintnetwork", getThis__19cBENetworkInterface);
#ifdef SKIP_ASM
// The singleton, created on first use. Its constructor leaves bIsActive alone; it is cleared here (as in the
// PSP build).
cBENetworkInterface* cBENetworkInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BENetworkInt", 0, 0) cBENetworkInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintnetwork", submit__19cBENetworkInterface);

INCLUDE_ASM("be/beintnetwork", discard__19cBENetworkInterface);

INCLUDE_ASM("be/beintnetwork", getSyncDataSize__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getSyncDataSize() const
{
    return 0xc44;
}
#endif

INCLUDE_ASM("be/beintnetwork", getSyncData__C19cBENetworkInterfaceiPv);

INCLUDE_ASM("be/beintnetwork", setSyncData__19cBENetworkInterfaceiPv);

INCLUDE_ASM("be/beintnetwork", copyProfile__19cBENetworkInterfaceii);
#ifdef SKIP_ASM
void cBENetworkInterface::copyProfile(int source, int destination)
{
    cBEProfileLib* from = &cBELibrary::profileLib[source][0];
    cBEProfileLib* to = &cBELibrary::profileLib[destination][0];
    to->copy(from);
}
#endif

INCLUDE_ASM("be/beintnetwork", preInitBE__19cBENetworkInterface);

INCLUDE_ASM("be/beintnetwork", postInitBE__19cBENetworkInterface);

INCLUDE_ASM("be/beintnetwork", func_0014EB08);

