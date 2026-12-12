#include "common.h"
#include "sharedlogin.h"
#include "tagfile.h"

#include "sharedfileio.h"

// A step of an action: one TagFile request (create, open, read, write, close or delete).
typedef struct SLoginStepT {
    unsigned int current;      // 0x00
    int (*funcs[3])();         // 0x04: start(void), process(int* status), abort(void)
    int (*complete)(void);     // 0x10: called when the TagFile request completes
    int (*fail)(int error);    // 0x14: called when it fails
} SLoginStepT; // 0x18

// An action of a state: a sequence of steps.
typedef struct SLoginActionT {
    unsigned int current;                       // 0x00
    int (*process)(int* status);                // 0x04
    void (*complete)(int* next, int* error);    // 0x08
    void (*fail)(int* next, int* error);        // 0x0C
    void (*control)(int* next, int* error);     // 0x10: runs instead of process for the control action (9)
    SLoginStepT step;                           // 0x14
} SLoginActionT; // 0x2C

// A request (create, save, load or delete): a sequence of actions.
typedef struct SLoginStateT {
    unsigned int current;        // 0x00
    int (*process)(int* status); // 0x04
    SLoginActionT action;        // 0x08
} SLoginStateT; // 0x34

// The account as SharedLogin stores it: a name and a password.
typedef struct SLoginAccountT {
    char name[0x11];     // 0x00
    char password[0x11]; // 0x11
} SLoginAccountT;

// What SLoginInit takes.
typedef struct SLoginConfigT {
    const SFIOGameCallbacksT* callbacks; // 0x0
    void* context;                       // 0x4
} SLoginConfigT;

typedef struct SLoginDynamicDataT {
    SFIOGameCallbacksT callbacks; // 0x00: passed to TagFileInit
    char tagFile[0x64];           // 0x44: the open TagFile
    SLoginAccountT account;       // 0xA8: the account to write
    void* work;                   // 0xCC: the caller's account record (SLoginLoadStart)
    SLoginStateT state;           // 0xD0
    SLoginStateT previous;        // 0x104: the last state, action and step started
    int devices[2];               // 0x138: passed to TagFileInit (0, -1)
    void* context;                // 0x140: passed to TibExtMemAlloc/TibExtMemFree
    char* buffer;                 // 0x144
    int error;                    // 0x148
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
int _SLoginStateCurrentStartup(unsigned int state);
int _SLoginStateCurrentShutdown(void);
int _SLoginActionCurrentStartup(int action, unsigned char save);
int _SLoginStepCurrentStartup(void);
int _SLoginStateProcessCB(int* status);
int _SLoginActionTagFileProcessCB(int* status);
void _SLoginActionTagFileProcessFailCB(int* next, int* error);
void _SLoginActionTagFileProcessCompleteCB(int* next, int* error);
int _SLoginActionTagFileCloseDeleteProcessFailCB(void);
void _SLoginActionTagFileCloseDeleteProcessCompleteCB(int* next);
int _SLoginActionTagFileCloseErrorOccurredProcessCompleteCB(int* next, int* error);
void _SLoginActionControlProcessStartCB(int* next, int* error);
int _SLoginStepTagFileCreateStartCB(void);
int _SLoginStepTagFileOpenStartCB(void);
int _SLoginStepTagFileDeleteStartCB(void);
int _SLoginStepTagFileCloseStartCB(void);
int _SLoginStepTagFileWriteAccountNameStartCB(void);
int _SLoginStepTagFileWriteAccountPasswordStartCB(void);
int _SLoginStepTagFileReadAccountNameStartCB(void);
int _SLoginStepTagFileReadAccountPasswordStartCB(void);
int _SLoginStepTagFileProcessCB(int* status);
int _SLoginStepTagFileAbortCB(void);
int _SLoginStepTagFileReadAccountNameProcessCompleteCB(void);
int _SLoginStepTagFileReadAccountPasswordProcessCompleteCB(void);
int _SLoginStepTagFileWriteAccountNameProcessCompleteCB(void);
int _SLoginStepTagFileWriteAccountPasswordProcessCompleteCB(void);
char* _SLoginStrnzcpy(char* dest, const char* src, int size);
int _SLoginValidateIconData(const void* icon);
int LLSLoginSystemDataSetup(const void* icon);

// The checksum library's interface (ChecksumCRC32QueryType), as far as SharedLogin uses it.
typedef struct SLoginChecksumResultT {
    int unk0;
    const unsigned int* value; // 0x4
} SLoginChecksumResultT;

typedef struct SLoginChecksumT {
    char unk0[0xC];
    int (*init)(void);                                // 0xC
    int (*update)(const void* data, unsigned int size); // 0x10
    int (*final)(SLoginChecksumResultT** result);     // 0x14
} SLoginChecksumT;

const void* ChecksumCRC32QueryType(void);
const void* CryptXORQueryType(void);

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
#ifdef SKIP_ASM
int _SLoginDynamicDataStartup(const void* config)
{
    const SLoginConfigT* cfg = (const SLoginConfigT*)config;

    _SLoginDynamicData = (SLoginDynamicDataT*)TibExtMemAlloc(cfg->context, sizeof(SLoginDynamicDataT), 4);
    memset(_SLoginDynamicData, 0, sizeof(SLoginDynamicDataT));
    _SLoginDynamicData->context = cfg->context;
    _SLoginDynamicData->callbacks = *cfg->callbacks;
    _SLoginDynamicData->state.current = 4;
    _SLoginDynamicData->previous.current = 4;
    _SLoginDynamicData->state.action.current = 10;
    _SLoginDynamicData->state.action.step.current = 5;
    _SLoginDynamicData->error = 0;
    _SLoginDynamicData->devices[0] = 0;
    _SLoginDynamicData->devices[1] = -1;
    return 0;
}
#endif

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
#ifdef SKIP_ASM
int _SLoginTagFileStartup(void)
{
    char key[0x1A] = "Copyright Electronic Arts";
    TagFileInitT init;

    init.maxTags = 2;
    init.devices = _SLoginDynamicData->devices;
    init.callbacks = &_SLoginDynamicData->callbacks;
    init.cryptKey = key;
    init.cryptKeySize = 0x1A;
    init.crypt = CryptXORQueryType();
    init.context = _SLoginDynamicData->context;
    return SLoginConvertTagFileError(TagFileInit(&init));
}
#endif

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

    if (_SLoginDynamicData->state.current == 4) {
        _SLoginStateCurrentStartup(state);
    } else {
        result = 0x16;
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStateProcessCB);
#ifdef SKIP_ASM
int _SLoginStateProcessCB(int* status)
{
    int result = 0;

    *status = 0;
    if (status == 0) {
        result = 7;
    }
    if (_SLoginDynamicData->state.current >= 4) {
        result = 0xF;
    }
    if (result == 0) {
        if (_SLoginDynamicData->state.action.current < 9) {
            result = _SLoginDynamicData->state.action.process(status);
        } else {
            _SLoginDynamicData->state.action.control(status, &result);
        }
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileProcessCB);
#ifdef SKIP_ASM
int _SLoginActionTagFileProcessCB(int* status)
{
    int result = 0;

    *status = 0;
    if (status == 0) {
        result = 7;
    }
    if (_SLoginDynamicData->state.action.current >= 9) {
        if (_SLoginDynamicData->state.action.current == 10) {
            result = 0xC;
        } else {
            result = 0xD;
        }
    }
    if (result == 0) {
        switch (_SLoginDynamicData->state.action.step.current) {
        case 4:
            _SLoginDynamicData->previous.action.step = _SLoginDynamicData->state.action.step;
            _SLoginDynamicData->state.action.step.current = 0;
            *status = 1;
            break;
        case 0:
            result = _SLoginDynamicData->state.action.step.funcs[0]();
            if (result == 0) {
                _SLoginDynamicData->previous.action.step = _SLoginDynamicData->state.action.step;
                _SLoginDynamicData->state.action.step.current = 1;
                *status = 1;
            } else {
                int abortStatus;

                _SLoginDynamicData->previous.action.step = _SLoginDynamicData->state.action.step;
                _SLoginDynamicData->state.action.step.current = 2;
                _SLoginDynamicData->state.action.process(&abortStatus);
                _SLoginStepCurrentShutdown();
            }
            break;
        case 1: {
            int stepStatus;

            result = _SLoginDynamicData->state.action.step.funcs[1](&stepStatus);
            if (result == 0) {
                *status = 1;
                if (stepStatus == 2) {
                    *status = stepStatus;
                    _SLoginStepCurrentShutdown();
                }
            } else {
                int abortStatus;

                _SLoginDynamicData->previous.action.step = _SLoginDynamicData->state.action.step;
                _SLoginDynamicData->state.action.step.current = 2;
                _SLoginDynamicData->state.action.process(&abortStatus);
                _SLoginStepCurrentShutdown();
            }
            break;
        }
        case 2:
            result = _SLoginDynamicData->state.action.step.funcs[2]();
            break;
        case 5:
            result = 0x10;
            break;
        default:
            result = 0x11;
            break;
        }
    }
    if (result == 0) {
        if (*status == 2) {
            _SLoginDynamicData->state.action.complete(status, &result);
        }
    } else {
        _SLoginDynamicData->state.action.fail(status, &result);
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileProcessFailCB);
#ifdef SKIP_ASM
void _SLoginActionTagFileProcessFailCB(int* next, int* error)
{
    *next = 1;
    _SLoginDynamicData->error = *error;
    *error = 0;
    _SLoginActionCurrentStartup(7, 0);
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileCloseDeleteProcessFailCB);
#ifdef SKIP_ASM
int _SLoginActionTagFileCloseDeleteProcessFailCB(void)
{
    return _SLoginActionCurrentShutdown();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionTagFileProcessCompleteCB);
#ifdef SKIP_ASM
void _SLoginActionTagFileProcessCompleteCB(int* next, int* error)
{
    *next = 1;
    switch (_SLoginDynamicData->state.action.current) {
    case 0:
        _SLoginActionCurrentStartup(1, 1);
        break;
    case 1:
        switch (_SLoginDynamicData->state.current) {
        case 0:
        case 1:
            _SLoginActionCurrentStartup(2, 1);
            break;
        case 2:
            _SLoginActionCurrentStartup(4, 1);
            break;
        default:
            *error = 0xC;
            *next = 0;
            break;
        }
        break;
    case 2:
        _SLoginActionCurrentStartup(3, 1);
        break;
    case 4:
        _SLoginActionCurrentStartup(5, 1);
        break;
    case 3:
    case 5:
        _SLoginActionCurrentStartup(6, 1);
        break;
    default:
        *error = 0xC;
        *next = 0;
        break;
    }
}
#endif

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
#ifdef SKIP_ASM
void _SLoginActionControlProcessStartCB(int* next, int* error)
{
    if (_SLoginDynamicData->state.action.current == 9) {
        *next = 1;
        switch (_SLoginDynamicData->state.current) {
        case 0:
            _SLoginActionCurrentStartup(0, 1);
            break;
        case 1:
        case 2:
            _SLoginActionCurrentStartup(1, 1);
            break;
        case 3:
            _SLoginActionCurrentStartup(8, 1);
            break;
        default:
            *error = 0xC;
            *next = 0;
            break;
        }
    } else {
        *error = 0xC;
        *next = 0;
    }
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileCreateStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileCreateStartCB(void)
{
    _SLoginDynamicData->state.action.step.complete = _SLoginStepTagFileCreateProcessCompleteCB;
    _SLoginDynamicData->state.action.step.fail = 0;
    return SLoginConvertTagFileError(TagFileCreateStart(_SLoginFileName, -1, 0));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileOpenStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileOpenStartCB(void)
{
    _SLoginDynamicData->state.action.step.complete = _SLoginStepTagFileOpenProcessCompleteCB;
    _SLoginDynamicData->state.action.step.fail = 0;
    return SLoginConvertTagFileError(TagFileOpenStart(_SLoginFileName, -1, 0));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileDeleteStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileDeleteStartCB(void)
{
    _SLoginDynamicData->state.action.step.complete = 0;
    _SLoginDynamicData->state.action.step.fail = 0;
    return SLoginConvertTagFileError(TagFileDeleteStart(_SLoginFileName, -1, 0));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountNameStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileWriteAccountNameStartCB(void)
{
    int result;

    _SLoginDynamicData->state.action.step.complete = _SLoginStepTagFileWriteAccountNameProcessCompleteCB;
    _SLoginDynamicData->state.action.step.fail = _SLoginStepTagFileReadWriteAccountNameProcessFailCB;
    result = SLoginConvertTagFileError(
        TagFileAlloc(&_SLoginDynamicData->buffer, _SLoginDynamicData->context, 0x11, 0));
    if (result == 0) {
        *(SLoginNameT*)_SLoginDynamicData->buffer = *(SLoginNameT*)_SLoginDynamicData->account.name;
        result = SLoginConvertTagFileError(TagFileWriteStart((TagFileT*)_SLoginDynamicData->tagFile, 0x41434354 /* ACCT */, 0,
                                                             _SLoginDynamicData->buffer, 0x11));
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileWriteAccountPasswordStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileWriteAccountPasswordStartCB(void)
{
    int result;

    _SLoginDynamicData->state.action.step.complete = _SLoginStepTagFileWriteAccountPasswordProcessCompleteCB;
    _SLoginDynamicData->state.action.step.fail = _SLoginStepTagFileReadWriteAccountPasswordProcessFailCB;
    result = SLoginConvertTagFileError(
        TagFileAlloc(&_SLoginDynamicData->buffer, _SLoginDynamicData->context, 0x11, 0));
    if (result == 0) {
        *(SLoginNameT*)_SLoginDynamicData->buffer = *(SLoginNameT*)_SLoginDynamicData->account.password;
        result = SLoginConvertTagFileError(TagFileWriteStart((TagFileT*)_SLoginDynamicData->tagFile, 0x50415353 /* PASS */, 0,
                                                             _SLoginDynamicData->buffer, 0x11));
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountNameStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileReadAccountNameStartCB(void)
{
    int result;

    _SLoginDynamicData->state.action.step.complete = _SLoginStepTagFileReadAccountNameProcessCompleteCB;
    _SLoginDynamicData->state.action.step.fail = _SLoginStepTagFileReadWriteAccountNameProcessFailCB;
    result = SLoginConvertTagFileError(
        TagFileAlloc(&_SLoginDynamicData->buffer, _SLoginDynamicData->context, 0x11, 0));
    if (result == 0) {
        result = SLoginConvertTagFileError(TagFileReadStart((TagFileT*)_SLoginDynamicData->tagFile, 0x41434354 /* ACCT */, 0,
                                                            _SLoginDynamicData->buffer, 0x11));
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileReadAccountPasswordStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileReadAccountPasswordStartCB(void)
{
    int result;

    _SLoginDynamicData->state.action.step.complete = _SLoginStepTagFileReadAccountPasswordProcessCompleteCB;
    _SLoginDynamicData->state.action.step.fail = _SLoginStepTagFileReadWriteAccountPasswordProcessFailCB;
    result = SLoginConvertTagFileError(
        TagFileAlloc(&_SLoginDynamicData->buffer, _SLoginDynamicData->context, 0x11, 0));
    if (result == 0) {
        result = SLoginConvertTagFileError(TagFileReadStart((TagFileT*)_SLoginDynamicData->tagFile, 0x50415353 /* PASS */, 0,
                                                            _SLoginDynamicData->buffer, 0x11));
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileCloseStartCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileCloseStartCB(void)
{
    _SLoginDynamicData->state.action.step.complete = 0;
    _SLoginDynamicData->state.action.step.fail = 0;
    return SLoginConvertTagFileError(TagFileCloseStart((TagFileT*)_SLoginDynamicData->tagFile));
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepTagFileProcessCB);
#ifdef SKIP_ASM
int _SLoginStepTagFileProcessCB(int* status)
{
    int result = 0;
    int state = 0;
    unsigned int size;
    unsigned int current;

    if (status == 0) {
        result = 7;
    }
    if (result == 0) {
        result = SLoginConvertTagFileError(TagFileProcess(&state, &size));
    }
    if (result == 0) {
        *status = 0;
        current = state;
        switch (current) {
        case 0:
            result = 0x17;
            break;
        case 1:
            *status = current;
            break;
        case 2:
            if (_SLoginDynamicData->state.action.step.complete != 0) {
                result = _SLoginDynamicData->state.action.step.complete();
                _SLoginDynamicData->state.action.step.complete = 0;
            }
            if (result == 0) {
                *status = current;
            }
            break;
        default:
            result = 0x12;
            break;
        }
    } else if (_SLoginDynamicData->state.action.step.fail != 0) {
        result = _SLoginDynamicData->state.action.step.fail(result);
        _SLoginDynamicData->state.action.step.fail = 0;
    }
    return result;
}
#endif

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
#ifdef SKIP_ASM
int _SLoginStepTagFileReadAccountPasswordProcessCompleteCB(void)
{
    *(SLoginNameT*)((SLoginAccountT*)_SLoginDynamicData->work)->password = *(SLoginNameT*)_SLoginDynamicData->buffer;
    return _SLoginStepTagFileReadWriteAccountPasswordProcessFailCB(0);
}
#endif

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
#ifdef SKIP_ASM
int _SLoginStateCurrentStartup(unsigned int state)
{
    int result = 0;
    unsigned int i;

    _SLoginDynamicData->state.current = state;
    _SLoginDynamicData->previous.current = state;
    if (state < 4) {
        _SLoginDynamicData->state.process = _SLoginStateProcessCB;
    } else {
        result = 0xF;
    }
    _SLoginDynamicData->state.action.current = 9;
    _SLoginDynamicData->state.action.step.current = 4;
    _SLoginDynamicData->state.action.control = _SLoginActionControlProcessStartCB;
    _SLoginDynamicData->state.action.complete = 0;
    _SLoginDynamicData->state.action.fail = 0;
    _SLoginDynamicData->state.action.process = 0;
    for (i = 0; i < 3; i++) {
    }
    _SLoginDynamicData->state.action.step.funcs[0] = 0;
    _SLoginDynamicData->state.action.step.funcs[1] = 0;
    _SLoginDynamicData->state.action.step.funcs[2] = 0;
    _SLoginDynamicData->state.action.step.complete = 0;
    _SLoginDynamicData->state.action.step.fail = 0;
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStateCurrentShutdown);
#ifdef SKIP_ASM
int _SLoginStateCurrentShutdown(void)
{
    _SLoginDynamicData->state.current = 4;
    _SLoginDynamicData->state.process = 0;
    _SLoginDynamicData->state.action.control = 0;
    return _SLoginActionCurrentShutdown();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionCurrentStartup);
#ifdef SKIP_ASM
int _SLoginActionCurrentStartup(int action, unsigned char save)
{
    int result = 0;

    _SLoginDynamicData->state.action.current = action;
    if (save) {
        _SLoginDynamicData->previous.action = _SLoginDynamicData->state.action;
    }
    if (_SLoginDynamicData->state.action.current < 9) {
        _SLoginDynamicData->state.action.process = _SLoginActionTagFileProcessCB;
    } else {
        result = 0xD;
    }
    if (result == 0) {
        switch (_SLoginDynamicData->state.action.current) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            _SLoginDynamicData->state.action.complete = _SLoginActionTagFileProcessCompleteCB;
            break;
        case 6:
        case 8:
            _SLoginDynamicData->state.action.complete = (void (*)(int*, int*))_SLoginActionTagFileCloseDeleteProcessCompleteCB;
            break;
        case 7:
            _SLoginDynamicData->state.action.complete = (void (*)(int*, int*))_SLoginActionTagFileCloseErrorOccurredProcessCompleteCB;
            break;
        default:
            result = 0xD;
            break;
        }
    }
    if (result == 0) {
        switch (_SLoginDynamicData->state.action.current) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            _SLoginDynamicData->state.action.fail = _SLoginActionTagFileProcessFailCB;
            break;
        case 6:
        case 8:
            _SLoginDynamicData->state.action.fail = (void (*)(int*, int*))_SLoginActionTagFileCloseDeleteProcessFailCB;
            break;
        case 7:
            _SLoginDynamicData->state.action.fail = (void (*)(int*, int*))_SLoginActionTagFileCloseErrorOccurredProcessCompleteCB;
            break;
        }
    }
    return _SLoginStepCurrentStartup();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginActionCurrentShutdown);
#ifdef SKIP_ASM
int _SLoginActionCurrentShutdown(void)
{
    _SLoginDynamicData->state.action.current = 10;
    _SLoginDynamicData->state.action.process = 0;
    _SLoginDynamicData->state.action.complete = 0;
    _SLoginDynamicData->state.action.fail = 0;
    return _SLoginStepCurrentShutdown();
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepCurrentStartup);
#ifdef SKIP_ASM
int _SLoginStepCurrentStartup(void)
{
    int result;
    unsigned int i;

    i = result = 0;

    _SLoginDynamicData->state.action.step.current = 4;
    _SLoginDynamicData->previous.action.step = _SLoginDynamicData->state.action.step;
    for (i = 0; i < 3; i++) {
    }
    switch (_SLoginDynamicData->state.action.current) {
    case 0:
        _SLoginDynamicData->state.action.step.funcs[0] = _SLoginStepTagFileCreateStartCB;
        break;
    case 1:
        _SLoginDynamicData->state.action.step.funcs[0] = _SLoginStepTagFileOpenStartCB;
        break;
    case 2:
        _SLoginDynamicData->state.action.step.funcs[0] = _SLoginStepTagFileWriteAccountNameStartCB;
        break;
    case 3:
        _SLoginDynamicData->state.action.step.funcs[0] = _SLoginStepTagFileWriteAccountPasswordStartCB;
        break;
    case 4:
        _SLoginDynamicData->state.action.step.funcs[0] = _SLoginStepTagFileReadAccountNameStartCB;
        break;
    case 5:
        _SLoginDynamicData->state.action.step.funcs[0] = _SLoginStepTagFileReadAccountPasswordStartCB;
        break;
    case 6:
    case 7:
        _SLoginDynamicData->state.action.step.funcs[0] = _SLoginStepTagFileCloseStartCB;
        break;
    case 8:
        _SLoginDynamicData->state.action.step.funcs[0] = _SLoginStepTagFileDeleteStartCB;
        break;
    default:
        result = 0xD;
        break;
    }
    if (result == 0) {
        if (_SLoginDynamicData->state.action.current < 9) {
            _SLoginDynamicData->state.action.step.funcs[1] = _SLoginStepTagFileProcessCB;
        } else {
            result = 0xD;
        }
    }
    if (result == 0) {
        if (_SLoginDynamicData->state.action.current < 9) {
            _SLoginDynamicData->state.action.step.funcs[2] = _SLoginStepTagFileAbortCB;
        } else {
            result = 0xD;
        }
    }
    _SLoginDynamicData->state.action.step.complete = 0;
    _SLoginDynamicData->state.action.step.fail = 0;
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginStepCurrentShutdown);
#ifdef SKIP_ASM
int _SLoginStepCurrentShutdown(void)
{
    unsigned int i;

    _SLoginDynamicData->state.action.step.current = 5;
    for (i = 0; i < 3; i++) {
        _SLoginDynamicData->state.action.step.funcs[i] = 0;
    }
    _SLoginDynamicData->state.action.step.complete = 0;
    _SLoginDynamicData->state.action.step.fail = 0;
    return 0;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", _SLoginValidateIconData);
#ifdef SKIP_ASM
int _SLoginValidateIconData(const void* icon)
{
    int result = 0;
    int error;
    const SLoginChecksumT* checksum = (const SLoginChecksumT*)ChecksumCRC32QueryType();
    SLoginChecksumResultT* sum;

    error = checksum->init();
    if (error == 0) {
        error = checksum->update(icon, 0x296E);
    }
    if (error == 0) {
        error = checksum->final(&sum);
    }
    if (error == 0) {
        if (*sum->value != 0x0836C71D) {
            result = 0x15;
        }
    }
    if (error != 0) {
        result = 0x18;
    }
    return result;
}
#endif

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
#ifdef SKIP_ASM
int SLoginCreateStart(const void* icon, void* account)
{
    int result = 0;

    if (icon == 0 && account == 0) {
        result = 7;
    } else {
        _SLoginStrnzcpy(_SLoginDynamicData->account.name, ((SLoginAccountT*)account)->name, 0x11);
        _SLoginStrnzcpy(_SLoginDynamicData->account.password, ((SLoginAccountT*)account)->password, 0x11);
    }
    if (result == 0) {
        result = _SLoginValidateIconData(icon);
    }
    if (result == 0) {
        result = LLSLoginSystemDataSetup(icon);
    }
    if (result == 0) {
        result = _SLoginStateStart(0);
    }
    return result;
}
#endif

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
#ifdef SKIP_ASM
int SLoginSaveStart(void* account)
{
    int result = 0;

    if (account == 0) {
        result = 7;
    } else {
        _SLoginStrnzcpy(_SLoginDynamicData->account.name, ((SLoginAccountT*)account)->name, 0x11);
        _SLoginStrnzcpy(_SLoginDynamicData->account.password, ((SLoginAccountT*)account)->password, 0x11);
    }
    if (result == 0) {
        result = _SLoginStateStart(1);
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginDeleteStart);
#ifdef SKIP_ASM
int SLoginDeleteStart(void)
{
    return _SLoginStateStart(3);
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginProcess);
#ifdef SKIP_ASM
int SLoginProcess(int* status)
{
    int result = 0;
    int next;

    if (status == 0) {
        result = 7;
    } else {
        *status = 0;
        if (_SLoginDynamicData->state.current != 4) {
            result = _SLoginDynamicData->state.process(status);
            if (result == 0) {
                next = *status;
                if (next == 2) {
                    _SLoginStateCurrentShutdown();
                    *status = next;
                }
            } else {
                _SLoginStateCurrentShutdown();
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginConvertTagFileError);
#ifdef SKIP_ASM
int SLoginConvertTagFileError(int error)
{
    switch (error) {
    case 0:
        return 0;
    case 104:
        return 1;
    case 103:
        return 2;
    case 114:
        return 3;
    case 108:
        return 4;
    case 3:
    case 7:
    case 110:
        return 5;
    case 9:
        return 6;
    case 1:
        return 0x13;
    case 2:
        return 0x14;
    case 4:
        return 7;
    case 6:
    case 107:
        return 0xB;
    default:
        return 0x18;
    }
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginStatePreviousGet);
#ifdef SKIP_ASM
int SLoginStatePreviousGet(int* state)
{
    *state = _SLoginDynamicData->previous.current;
    return 0;
}
#endif

INCLUDE_ASM("sharedlogin/sharedlogin", SLoginActionPreviousGet);
#ifdef SKIP_ASM
int SLoginActionPreviousGet(int* action)
{
    *action = _SLoginDynamicData->previous.action.current;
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

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
char _SLoginStaticStarted = 0;
SLoginDynamicDataT* _SLoginDynamicData = 0;
char _SLoginFileName[] = "slogin";
#endif
