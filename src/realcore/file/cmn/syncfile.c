#include "common.h"

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_opensync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_readsync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_writesync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_closesync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_sizesync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_addbigsync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_delbigsync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_existssync);
