#include "common.h"

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfValidateHeader);
#ifdef SKIP_ASM
int _DirtyElfValidateHeader(const unsigned int* header)
{
    return *header == 0x464C457F; // "\x7FELF"
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfGetSectionByNum);
#ifdef SKIP_ASM
char* _DirtyElfGetSectionByNum(char** elf, int index)
{
    return *elf + *(int*)(*elf + 0x20) + index * 0x28;
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfGetSectionByName);

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfGetSectionOffset);

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfRelocateSection);

INCLUDE_ASM("dirtysock/dirtyelf", DirtyElfParse);

INCLUDE_ASM("dirtysock/dirtyelf", DirtyElfRelocate);

INCLUDE_ASM("dirtysock/dirtyelf", DirtyElfGetSymbolAddrByIndex);

INCLUDE_ASM("dirtysock/dirtyelf", DirtyElfGetSymbolAddrByName);

INCLUDE_ASM("dirtysock/dirtyelf", func_003FD810);
