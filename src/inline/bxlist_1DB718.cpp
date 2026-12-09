// Out-of-line copies of the inlines in bxlist.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/debugfe_1DB528.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "bxlist.h"
#endif
#include "bx/bxlist.h"
#include "fe/festatenetbase.h"

INCLUDE_ASM("inline/bxlist_1DB718", clear__t10_List_base2ZPCQ26online5EventZt11BXAllocator1ZPQ26online5Event);
#ifdef SKIP_ASM
template void _List_base<const online::Event*, BXAllocator<online::Event*> >::clear();
#endif
