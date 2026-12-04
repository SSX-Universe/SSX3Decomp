#include "common.h"
#include "sharedlogin.h"
#include "tagfile.h"

typedef struct SLoginDynamicDataT {
    char unk000[0x44];
    char tagFile[0xB8]; // 0x44: the open TagFile
    int unkFC;
    int unk100;
    int statePrevious;  // 0x104
    int unk108;
    int actionPrevious; // 0x10C
    char unk110[0x30];
    void* context;      // 0x140: passed to TibExtMemAlloc/TibExtMemFree
    char unk144[8];
} SLoginDynamicDataT; // 0x14C

extern char _SLoginStaticStarted;              // 0x004A4BC0 ($gp)
extern SLoginDynamicDataT* _SLoginDynamicData; // 0x004A4BC4 ($gp)

int _SLoginStaticDataStartup(void);
int _SLoginStaticDataShutdown(void);
int _SLoginDynamicDataStartup(const void* config);
int _SLoginDynamicDataShutdown(void);
int _SLoginTagFileStartup(void);
int _SLoginTagFileShutdown(void);
int _SLoginStateStart(int state);
int SLoginConvertTagFileError(int error);
int _SLoginStepTagFileCreateProcessCompleteCB(void);
int _SLoginActionCurrentShutdown(void);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStaticDataStartup);
#ifdef SKIP_ASM
int _SLoginStaticDataStartup(void)
{
    _SLoginStaticStarted = 1;
    return 0;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStaticDataShutdown);
#ifdef SKIP_ASM
int _SLoginStaticDataShutdown(void)
{
    _SLoginStaticStarted = 0;
    return 0;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginDynamicDataStartup);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginDynamicDataShutdown);
#ifdef SKIP_ASM
int _SLoginDynamicDataShutdown(void)
{
    TibExtMemFree(_SLoginDynamicData->context, (char*)_SLoginDynamicData, sizeof(SLoginDynamicDataT), 4);
    _SLoginDynamicData = 0;
    return 0;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginTagFileStartup);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginTagFileShutdown);
#ifdef SKIP_ASM
int _SLoginTagFileShutdown(void)
{
    return SLoginConvertTagFileError(TagFileShutdown());
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStateStart);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStateProcessCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileProcessCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileProcessFailCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileCloseDeleteProcessFailCB);
#ifdef SKIP_ASM
int _SLoginActionTagFileCloseDeleteProcessFailCB(void)
{
    return _SLoginActionCurrentShutdown();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileCloseDeleteProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileCloseErrorOccurredProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionControlProcessStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileCreateStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileOpenStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileDeleteStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountNameStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountPasswordStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountNameStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountPasswordStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileCloseStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileCloseStartCB(void)
{
    _SLoginDynamicData->unkFC = 0;
    _SLoginDynamicData->unk100 = 0;
    return SLoginConvertTagFileError(TagFileCloseStart(_SLoginDynamicData->tagFile));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileProcessCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileAbortCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileAbortCB(void)
{
    return 0;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileCreateProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileOpenProcessCompleteCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileOpenProcessCompleteCB(void)
{
    return _SLoginStepTagFileCreateProcessCompleteCB();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountNameProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountPasswordProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountNameProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountPasswordProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadWriteAccountNameProcessFailCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadWriteAccountPasswordProcessFailCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStateCurrentStartup);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStateCurrentShutdown);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionCurrentStartup);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionCurrentShutdown);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepCurrentStartup);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepCurrentShutdown);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginValidateIconData);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStrnzcpy);
#ifdef SKIP_ASM
char* _SLoginStrnzcpy(char* dest, const char* src, int size)
{
    char* out;

    if (src && dest && size != 0 && src != dest) {
        out = dest;
        do {
            if (--size == 0) {
                *out = '\0';
                break;
            }
        } while ((*out++ = *src++) != '\0');
    }
    return dest;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginInit);
#ifdef SKIP_ASM
int SLoginInit(const void* config)
{
    _SLoginStaticDataStartup();
    _SLoginDynamicDataStartup(config);
    return _SLoginTagFileStartup();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginShutdown);
#ifdef SKIP_ASM
int SLoginShutdown(void)
{
    _SLoginTagFileShutdown();
    _SLoginDynamicDataShutdown();
    return _SLoginStaticDataShutdown();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginCreateStart);

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginLoadStart);

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginSaveStart);

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginDeleteStart);
#ifdef SKIP_ASM
int SLoginDeleteStart(void)
{
    return _SLoginStateStart(3);
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginProcess);

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginConvertTagFileError);

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginStatePreviousGet);
#ifdef SKIP_ASM
int SLoginStatePreviousGet(int* state)
{
    *state = _SLoginDynamicData->statePrevious;
    return 0;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginActionPreviousGet);
#ifdef SKIP_ASM
int SLoginActionPreviousGet(int* action)
{
    *action = _SLoginDynamicData->actionPrevious;
    return 0;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginFileSizeExpectedGet);
