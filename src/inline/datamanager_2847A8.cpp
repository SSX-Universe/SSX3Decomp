// Out-of-line copies of the inlines in datamanager.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00283E60.
#include "common.h"
#include "scripter/datamanager.h"

INCLUDE_ASM("inline/datamanager_2847A8", OnAttachData__12cDataManagerPCcPviRPvT4);
#ifdef SKIP_ASM
void cDataManager::OnAttachData(const char* name, void* data, int size, void*& userData1, void*& userData2) {}
#endif

INCLUDE_ASM("inline/datamanager_2847A8", OnDetachData__12cDataManagerPviT1T1);
#ifdef SKIP_ASM
void cDataManager::OnDetachData(void* data, int size, void* userData1, void* userData2) {}
#endif

INCLUDE_ASM("inline/datamanager_2847A8", OnAttachDataBigFile__12cDataManagerPCcPviRPvT4);
#ifdef SKIP_ASM
void cDataManager::OnAttachDataBigFile(const char* name, void* data, int size, void*& userData1, void*& userData2) {}
#endif

INCLUDE_ASM("inline/datamanager_2847A8", OnDetachDataBigFile__12cDataManagerPviT1T1);
#ifdef SKIP_ASM
void cDataManager::OnDetachDataBigFile(void* data, int size, void* userData1, void* userData2) {}
#endif
