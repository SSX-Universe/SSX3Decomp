#include "common.h"
#include "sharedlogin.h"
#include "tagfile.h"

typedef struct SLoginDynamicDataT {
    char unk000[0x44];
    char tagFile[0x88];         // 0x44: the open TagFile
    void* work;                 // 0xCC: the caller's account record (SLoginLoadStart)
    int stateCurrent;           // 0xD0
    int unkD4;
    int actionCurrent;          // 0xD8
    int unkDC;
    int unkE0;
    int unkE4;
    int unkE8;
    int stepCurrent;            // 0xEC
    int unkF0[3];
    int (*stepComplete)(void);  // 0xFC: called when the TagFile step completes
    int unk100;
    int statePrevious;          // 0x104
    int unk108;
    int actionPrevious;         // 0x10C
    char unk110[0x30];
    void* context;              // 0x140: passed to TibExtMemAlloc/TibExtMemFree
    char* buffer;               // 0x144
    int error;                  // 0x148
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
int _SLoginStepCurrentShutdown(void);
int _SLoginStepTagFileReadWriteAccountNameProcessFailCB(int unused);
int _SLoginStepTagFileReadWriteAccountPasswordProcessFailCB(int unused);
int _SLoginStepTagFileOpenProcessCompleteCB(void);
int _SLoginStateCurrentStartup(int state);

// The account name as SharedLogin stores it.
typedef struct SLoginNameT {
    char name[0x11];
} SLoginNameT;

extern char _SLoginFileName[]; // "slogin"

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
#ifdef SKIP_ASM
int _SLoginStateStart(int state)
{
    int result = 0;

    if (_SLoginDynamicData->stateCurrent == 4) {
        _SLoginStateCurrentStartup(state);
    } else {
        result = 0x16;
    }
    return result;
}
#endif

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
#ifdef SKIP_ASM
void _SLoginActionTagFileCloseDeleteProcessCompleteCB(int* next)
{
    _SLoginActionCurrentShutdown();
    *next = 2;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileCloseErrorOccurredProcessCompleteCB);
#ifdef SKIP_ASM
int _SLoginActionTagFileCloseErrorOccurredProcessCompleteCB(int* next, int* error)
{
    *error = _SLoginDynamicData->error;
    _SLoginDynamicData->error = 0;
    return _SLoginActionCurrentShutdown();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionControlProcessStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileCreateStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileCreateStartCB(void)
{
    _SLoginDynamicData->stepComplete = _SLoginStepTagFileCreateProcessCompleteCB;
    _SLoginDynamicData->unk100 = 0;
    return SLoginConvertTagFileError(TagFileCreateStart(_SLoginFileName, -1, 0));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileOpenStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileOpenStartCB(void)
{
    _SLoginDynamicData->stepComplete = _SLoginStepTagFileOpenProcessCompleteCB;
    _SLoginDynamicData->unk100 = 0;
    return SLoginConvertTagFileError(TagFileOpenStart(_SLoginFileName, -1, 0));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileDeleteStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileDeleteStartCB(void)
{
    _SLoginDynamicData->stepComplete = 0;
    _SLoginDynamicData->unk100 = 0;
    return SLoginConvertTagFileError(TagFileDeleteStart(_SLoginFileName, -1, 0));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountNameStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountPasswordStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountNameStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountPasswordStartCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileCloseStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileCloseStartCB(void)
{
    _SLoginDynamicData->stepComplete = 0;
    _SLoginDynamicData->unk100 = 0;
    return SLoginConvertTagFileError(TagFileCloseStart((TagFileT*)_SLoginDynamicData->tagFile));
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
#ifdef SKIP_ASM
int _SLoginStepTagFileCreateProcessCompleteCB(void)
{
    return SLoginConvertTagFileError(TagFileGetStorageMediaInfo((TagFileT*)_SLoginDynamicData->tagFile));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileOpenProcessCompleteCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileOpenProcessCompleteCB(void)
{
    return _SLoginStepTagFileCreateProcessCompleteCB();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountNameProcessCompleteCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileReadAccountNameProcessCompleteCB(void)
{
    *(SLoginNameT*)_SLoginDynamicData->work = *(SLoginNameT*)_SLoginDynamicData->buffer;
    return _SLoginStepTagFileReadWriteAccountNameProcessFailCB(0);
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountPasswordProcessCompleteCB);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountNameProcessCompleteCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileWriteAccountNameProcessCompleteCB(void)
{
    return _SLoginStepTagFileReadWriteAccountNameProcessFailCB(0);
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountPasswordProcessCompleteCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileWriteAccountPasswordProcessCompleteCB(void)
{
    return _SLoginStepTagFileReadWriteAccountPasswordProcessFailCB(0);
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadWriteAccountNameProcessFailCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileReadWriteAccountNameProcessFailCB(int unused)
{
    return SLoginConvertTagFileError(
        TagFileFree(_SLoginDynamicData->buffer, _SLoginDynamicData->context, 0x11, 0));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadWriteAccountPasswordProcessFailCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileReadWriteAccountPasswordProcessFailCB(int unused)
{
    return SLoginConvertTagFileError(
        TagFileFree(_SLoginDynamicData->buffer, _SLoginDynamicData->context, 0x11, 0));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStateCurrentStartup);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStateCurrentShutdown);
#ifdef SKIP_ASM
int _SLoginStateCurrentShutdown(void)
{
    _SLoginDynamicData->stateCurrent = 4;
    _SLoginDynamicData->unkD4 = 0;
    _SLoginDynamicData->unkE8 = 0;
    return _SLoginActionCurrentShutdown();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionCurrentStartup);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionCurrentShutdown);
#ifdef SKIP_ASM
int _SLoginActionCurrentShutdown(void)
{
    _SLoginDynamicData->actionCurrent = 10;
    _SLoginDynamicData->unkDC = 0;
    _SLoginDynamicData->unkE0 = 0;
    _SLoginDynamicData->unkE4 = 0;
    return _SLoginStepCurrentShutdown();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepCurrentStartup);

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepCurrentShutdown);
#ifdef SKIP_ASM
int _SLoginStepCurrentShutdown(void)
{
    unsigned int i;

    _SLoginDynamicData->stepCurrent = 5;
    for (i = 0; i < 3; i++) {
        _SLoginDynamicData->unkF0[i] = 0;
    }
    _SLoginDynamicData->stepComplete = 0;
    _SLoginDynamicData->unk100 = 0;
    return 0;
}
#endif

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
#ifdef SKIP_ASM
int SLoginLoadStart(void* work)
{
    int result = 0;

    if (work == 0) {
        result = 7;
    } else {
        _SLoginDynamicData->work = work;
    }
    if (result == 0) {
        result = _SLoginStateStart(2);
    }
    return result;
}
#endif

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
#ifdef SKIP_ASM
int SLoginFileSizeExpectedGet(unsigned int* size)
{
    TagFileCalculateDataSize(0x22, size);
    return 0;
}
#endif
