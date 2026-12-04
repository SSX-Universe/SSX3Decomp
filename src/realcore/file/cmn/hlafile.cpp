#include "common.h"

INCLUDE_ASM("realcore/file/cmn/hlafile", queueadd);

INCLUDE_ASM("realcore/file/cmn/hlafile", queuefetch__FP12REQUESTQUEUE);

INCLUDE_ASM("realcore/file/cmn/hlafile", newrequestid__FP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", locaterequest__Fi);

INCLUDE_ASM("realcore/file/cmn/hlafile", releaserequest);

INCLUDE_ASM("realcore/file/cmn/hlafile", finishrequest__FP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileclosecallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF0F0);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilesizecallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF2C0);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF3C0);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_init);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_restore);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_load);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_loadat);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF808);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_003DF8E8);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_getstatus);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_release);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_cancel);
