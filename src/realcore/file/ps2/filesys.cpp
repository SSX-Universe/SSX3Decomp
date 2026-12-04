#include "common.h"
#include "filesys.h"

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_initadr);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_overhead);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_restore);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DCF10);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DCF40);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_priorityop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_cancelop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_waitop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_completeop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_exists);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_open);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_read);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_write);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_size);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DD878);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigreadcallback);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigopencallback);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_addbig);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_delbigclosecallback);
#ifdef SKIP_ASM
void iFILE_delbigclosecallback(int op, int result, void* userdata)
{
    FILESYS_completeop(op);
    iFILESYS_ExecCommand((struct FILEOPERATION_def*)userdata);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_delbig);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DDE50);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DDE78);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DDF80);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_ExecCommand);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);

INCLUDE_ASM("realcore/file/ps2/filesys", func_003DE4C8__Fv);
#ifdef SKIP_ASM
void func_003DE4C8() {}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_bypassqueuefileinfo);
