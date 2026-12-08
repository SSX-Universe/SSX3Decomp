// Out-of-line copies of the inlines in festatenetaccount.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/festatempcircuit_1E0820.
#include "common.h"
#include "fe/festatenetaccount.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetaccount_1E0880", __21cFEUseExistingAccount);
#ifdef SKIP_ASM
cFEUseExistingAccount::cFEUseExistingAccount() : cFEStateNet(0, 0)
{
    Unknown6D0 = 0;
    mpTextForgotPassword = 0;
}
#endif

INCLUDE_ASM("inline/festatenetaccount_1E0880", func_001DE870__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001DE870()
{
    return false;
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetaccount_1E0880", __21cFEStateSelectPersona);
#ifdef SKIP_ASM
cFEStateSelectPersona::cFEStateSelectPersona() : cFEStateNet(0, 0)
{
}
#endif

INCLUDE_ASM("inline/festatenetaccount_1E0880", _$_21cFEStateSelectPersona);
#ifdef SKIP_ASM
cFEStateSelectPersona::~cFEStateSelectPersona()
{
}
#endif

INCLUDE_ASM("inline/festatenetaccount_1E0880", func_001DE870__21cFEStateSelectPersona);
#ifdef SKIP_ASM
bool cFEStateSelectPersona::func_001DE870()
{
    return false;
}
#endif

INCLUDE_ASM("inline/festatenetaccount_1E0880", updateSkip__21cFEStateSelectPersona);
#ifdef SKIP_ASM
void cFEStateSelectPersona::updateSkip()
{
}
#endif
