#include "common.h"
#include "sharedfileio.h"
#include <string.h>

// The state machine's handlers (all but the last table's are defined in this file and llsharedfileio).
int _SFIOProcessNoAction(int error);
int llSFIOProcessCreate(int error, int* state, unsigned int* size);
int llSFIOProcessDelete(int error, int* state, unsigned int* size);
int _SFIOProcessOpen(int error, int* state, unsigned int* size);
int _SFIOProcessClose(int error, int* state, unsigned int* size);
int _SFIOProcessSeekReadWrite(int error, int* state, unsigned int* size);
int _SFIOProcessRecover(int error, int* state, unsigned int* size);
int _SFIOValidateNoAction(int error);
int _SFIOValidateMount(int error);
int _SFIOValidateFind(int error);
int _SFIOValidateGetFreeSpace(int error);
int _SFIOValidateGetFreeEntry(int error);
int _SFIOValidateCreate(int error);
int _SFIOValidateOpen(int error);
int _SFIOValidateSeekReadWrite(int error);
int _SFIOValidateFlush(int error);
int _SFIOValidateClose(int error);
int _SFIOValidateDestroy(int error);
int _SFIOValidateDelete(int error);
int _SFIOValidateSetAttr(int error);
int _SFIOValidateUnMount(int error);

typedef int (*SFIOPROCESSFUNC)(int error, int* state, unsigned int* size);
typedef int (*SFIOVALIDATEFUNC)(int error, int state, unsigned int size);

// The process handler of each SFIOStateT state.
SFIOPROCESSFUNC _SFIOProcessFuncs[14] = {
    (SFIOPROCESSFUNC)_SFIOProcessNoAction, (SFIOPROCESSFUNC)llSFIOProcessCreate, (SFIOPROCESSFUNC)llSFIOProcessDelete,
    (SFIOPROCESSFUNC)_SFIOProcessOpen, (SFIOPROCESSFUNC)llSFIOProcessCreate, (SFIOPROCESSFUNC)llSFIOProcessDelete,
    (SFIOPROCESSFUNC)_SFIOProcessOpen, (SFIOPROCESSFUNC)_SFIOProcessClose, (SFIOPROCESSFUNC)_SFIOProcessSeekReadWrite,
    (SFIOPROCESSFUNC)_SFIOProcessSeekReadWrite, (SFIOPROCESSFUNC)_SFIOProcessSeekReadWrite, (SFIOPROCESSFUNC)_SFIOProcessRecover,
    (SFIOPROCESSFUNC)_SFIOProcessRecover, (SFIOPROCESSFUNC)_SFIOProcessRecover,
};
// The validate handler of each SFIOStateT action.
SFIOVALIDATEFUNC _SFIOValidateFuncs[16] = {
    (SFIOVALIDATEFUNC)_SFIOValidateNoAction, (SFIOVALIDATEFUNC)_SFIOValidateMount, (SFIOVALIDATEFUNC)_SFIOValidateFind,
    (SFIOVALIDATEFUNC)_SFIOValidateGetFreeSpace, (SFIOVALIDATEFUNC)_SFIOValidateGetFreeEntry, (SFIOVALIDATEFUNC)_SFIOValidateCreate,
    (SFIOVALIDATEFUNC)_SFIOValidateOpen, (SFIOVALIDATEFUNC)_SFIOValidateSeekReadWrite, (SFIOVALIDATEFUNC)_SFIOValidateFlush,
    (SFIOVALIDATEFUNC)_SFIOValidateClose, (SFIOVALIDATEFUNC)_SFIOValidateOpen, (SFIOVALIDATEFUNC)_SFIOValidateSeekReadWrite,
    (SFIOVALIDATEFUNC)_SFIOValidateFlush, (SFIOVALIDATEFUNC)_SFIOValidateClose, (SFIOVALIDATEFUNC)_SFIOValidateOpen,
    (SFIOVALIDATEFUNC)_SFIOValidateSeekReadWrite,
};
// Another table of validate handlers, after it; nothing refers to it.
SFIOVALIDATEFUNC D_004514E0[14] = {
    (SFIOVALIDATEFUNC)_SFIOValidateFlush, (SFIOVALIDATEFUNC)_SFIOValidateClose, (SFIOVALIDATEFUNC)_SFIOValidateDestroy,
    (SFIOVALIDATEFUNC)_SFIOValidateDelete, (SFIOVALIDATEFUNC)_SFIOValidateDelete, (SFIOVALIDATEFUNC)_SFIOValidateDelete,
    (SFIOVALIDATEFUNC)_SFIOValidateOpen, (SFIOVALIDATEFUNC)_SFIOValidateSetAttr, (SFIOVALIDATEFUNC)_SFIOValidateFlush,
    (SFIOVALIDATEFUNC)_SFIOValidateClose, (SFIOVALIDATEFUNC)_SFIOValidateUnMount, (SFIOVALIDATEFUNC)_SFIOValidateSeekReadWrite,
    (SFIOVALIDATEFUNC)_SFIOValidateSeekReadWrite, (SFIOVALIDATEFUNC)_SFIOValidateSeekReadWrite,
};

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetFirstDevice);
#ifdef SKIP_ASM
int SFIOGetFirstDevice(unsigned short devices)
{
    int device;

    for (device = 0; device < 8; device++) {
        if (devices & (unsigned short)(1 << device)) {
            break;
        }
    }
    return device;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetLastDevice);
#ifdef SKIP_ASM
int SFIOGetLastDevice(unsigned short devices)
{
    int device;

    for (device = 7; device >= 0; device--) {
        if (devices & (unsigned short)(1 << device)) {
            break;
        }
    }
    return device;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetNextDevice);
#ifdef SKIP_ASM
// direction 0 finds the next device after the current one, 1 the one before; -1 when there is none.
int SFIOGetNextDevice(unsigned short devices, int direction)
{
    short device = *(short*)&_SFIOState->file.device;
    int result;

    if (direction == 0) {
        device++;
        while (device < 8 && !((devices >> device) & 1)) {
            device++;
        }
        if (device >= 8) {
            result = -1;
        } else {
            result = device;
        }
    } else if (direction == 1) {
        device--;
        while (device >= 0 && !((devices >> device) & 1)) {
            device--;
        }
        result = device;
        if (result <= -1) {
            result = -1;
        }
    } else {
        return 18;
    }
    return result;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetNumDevices);
#ifdef SKIP_ASM
// Counts the devices set in the mask.
int SFIOGetNumDevices(unsigned short devices)
{
    int count = 0;
    int device = 0;

    for (device = 0; device < 8; device++) {
        if (devices & (unsigned short)(1 << device)) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOSetLastError);
#ifdef SKIP_ASM
void SFIOSetLastError(int error)
{
    if ((unsigned int)(_SFIOState->state - 11) >= 3) {
        _SFIOState->lastError = error;
    }
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetLastError);
#ifdef SKIP_ASM
int SFIOGetLastError(void)
{
    return _SFIOState->lastError;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIORecoverFlushStart);
#ifdef SKIP_ASM
int SFIORecoverFlushStart(const SFIOFileT* file, int* started)
{
    *started = 1;
    _SFIOState->state = 11;
    _SFIOState->action = 0x18;
    _SFIOCallbacks->flush(_SFIOState->file.handle);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIORecoverCloseStart);
#ifdef SKIP_ASM
int SFIORecoverCloseStart(const SFIOFileT* file, int* started)
{
    *started = 1;
    _SFIOState->state = 12;
    _SFIOState->action = 0x19;
    _SFIOCallbacks->close(_SFIOState->file.handle);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIORecoverUnMountStart);
#ifdef SKIP_ASM
int SFIORecoverUnMountStart(int device, int* started)
{
    *started = 1;
    _SFIOState->state = 13;
    _SFIOState->action = 0x1A;
    _SFIOCallbacks->unMount(device);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateNoAction);
#ifdef SKIP_ASM
int _SFIOValidateNoAction(int error)
{
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateMount);
#ifdef SKIP_ASM
int _SFIOValidateMount(int error)
{
    if (_SFIOState->action != 1) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateFind);
#ifdef SKIP_ASM
int _SFIOValidateFind(int error)
{
    if (_SFIOState->action != 2) {
        return 0x12;
    }
    if (error != 0 && error != 4 && error != 3 && error != 9 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateSeekReadWrite);
#ifdef SKIP_ASM
int _SFIOValidateSeekReadWrite(int error)
{
    if (_SFIOState->action != 0x1B && _SFIOState->action != 0x1D && _SFIOState->action != 0x1C && _SFIOState->action != 7 && _SFIOState->action != 0xB && _SFIOState->action != 0x18) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 4 && error != 9 && error != 0xE && error != 0xD && error != 0x11 && error != 0xA) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateFlush);
#ifdef SKIP_ASM
int _SFIOValidateFlush(int error)
{
    if (_SFIOState->action != 0x18 && _SFIOState->action != 8 && _SFIOState->action != 0xC && _SFIOState->action != 0x10) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 4 && error != 9 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateClose);
#ifdef SKIP_ASM
int _SFIOValidateClose(int error)
{
    if (_SFIOState->action != 0x19 && _SFIOState->action != 9 && _SFIOState->action != 0xD && _SFIOState->action != 0x11) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 4 && error != 9 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateUnMount);
#ifdef SKIP_ASM
int _SFIOValidateUnMount(int error)
{
    if (_SFIOState->action != 0x1A) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 9 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateCreate);
#ifdef SKIP_ASM
int _SFIOValidateCreate(int error)
{
    if (_SFIOState->action != 5) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 9 && error != 0xe && error != 8 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateOpen);
#ifdef SKIP_ASM
int _SFIOValidateOpen(int error)
{
    if (_SFIOState->action != 0x16 && _SFIOState->action != 6 && _SFIOState->action != 0xE && _SFIOState->action != 0xA) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 4 && error != 9 && error != 0xd && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateDelete);
#ifdef SKIP_ASM
int _SFIOValidateDelete(int error)
{
    if (_SFIOState->action != 0x13 && _SFIOState->action != 0x14 && _SFIOState->action != 0x15) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 4 && error != 9 && error != 0xd && error != 6 && error != 5 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateDestroy);
#ifdef SKIP_ASM
int _SFIOValidateDestroy(int error)
{
    if (_SFIOState->action != 0x12) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 4 && error != 9 && error != 0xd && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateGetFreeSpace);
#ifdef SKIP_ASM
int _SFIOValidateGetFreeSpace(int error)
{
    if (_SFIOState->action != 3) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateGetFreeEntry);
#ifdef SKIP_ASM
int _SFIOValidateGetFreeEntry(int error)
{
    if (_SFIOState->action != 4) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateSetAttr);
#ifdef SKIP_ASM
int _SFIOValidateSetAttr(int error)
{
    if (_SFIOState->action != 0x17) {
        return 0x12;
    }
    if (error != 0 && error != 3 && error != 4 && error != 9 && error != 0x11) {
        return 0x10;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessNoAction);
#ifdef SKIP_ASM
int _SFIOProcessNoAction(int error)
{
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessOpen);
#ifdef SKIP_ASM
int _SFIOProcessOpen(int error, int* state, unsigned int* size)
{
    char search[0x50];
    int current;
    int device;

    if (state == 0) {
        return 18;
    }
    if (size == 0) {
        return 18;
    }
    current = _SFIOState->state;
    if (current != 3 && current != 6) {
        return 18;
    }
    *state = 1;
    switch ((unsigned int)_SFIOState->action) {
    case 1: // mount
        if (error == 0) {
            llSFIOMakeSearchName(search, &_SFIOCallbacks->systemData, _SFIOState->file.name);
            _SFIOState->action = 2;
            _SFIOCallbacks->find(search, _SFIOState->file.device);
            return 0;
        }
        if (error != 3) {
            *state = 2;
            return error;
        }
        if (_SFIOState->state == 3) {
            // no card: try the next device
            device = SFIOGetNextDevice(_SFIOCallbacks->devices, _SFIOState->unk6C);
            _SFIOState->file.device = device;
            if (device != -1) {
                _SFIOState->action = 1;
                _SFIOCallbacks->mount(device);
                return 0;
            }
        }
        *state = 2;
        return error;
    case 2: // find
        if (error != 0) {
            SFIOSetLastError(error);
            return SFIORecoverUnMountStart(_SFIOState->file.device, state);
        }
        if (*size == 1) {
            llSFIOMakeNames(_SFIOState->file.dir, _SFIOState->file.path, &_SFIOCallbacks->systemData,
                            _SFIOState->file.name);
            _SFIOState->action = 22;
            _SFIOCallbacks->open(_SFIOState->file.dir, _SFIOState->file.path, _SFIOState->file.device, 3);
            return 0;
        }
        if (*size == 0) {
            // not found: unmount and report it
            SFIOSetLastError(4);
            _SFIOState->action = 26;
            _SFIOCallbacks->unMount(_SFIOState->file.device);
            return 0;
        }
        *state = 2;
        return 10;
    case 22: // open
        if (error == 0) {
            if ((int)*size >= 0) {
                _SFIOState->file.handle = *size;
                *state = 2;
                return 0;
            }
            _SFIOState->file.handle = *size;
            *state = 2;
            return 10;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 26: // unmount
        if (error == 0) {
            if (_SFIOState->state == 4 || _SFIOState->state == 6) {
                *state = 2;
                return SFIOGetLastError();
            }
            if (SFIOGetLastError() == 0) {
                *state = 2;
            } else {
                // the open failed: try the next device
                device = SFIOGetNextDevice(_SFIOCallbacks->devices, _SFIOState->unk6C);
                _SFIOState->file.device = device;
                if (device == -1) {
                    *state = 2;
                    return SFIOGetLastError();
                }
                _SFIOState->action = 1;
                _SFIOCallbacks->mount(device);
                return 0;
            }
        } else {
            *state = 2;
            return error;
        }
        break;
    default:
        *state = 2;
        return 18;
    }
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessSeekReadWrite);
#ifdef SKIP_ASM
int _SFIOProcessSeekReadWrite(int error, int* state, unsigned int* size)
{
    int current;

    if (state == 0) {
        return 18;
    }
    if (size == 0) {
        return 18;
    }
    current = _SFIOState->state;
    if (current != 8 && current != 10 && current != 9) {
        return 18;
    }
    *state = 1;
    switch ((unsigned int)_SFIOState->action) {
    case 27: // seek
        if (error == 0) {
            *state = 2;
            return 0;
        }
        SFIOSetLastError(error);
        return SFIORecoverFlushStart(&_SFIOState->file, state);
    case 28: // write
    case 29: // read
        if (error == 0) {
            if (_SFIOState->unk70 == *size) {
                *state = 2;
                return 0;
            }
            *state = 2;
            return 10;
        }
        SFIOSetLastError(error);
        return SFIORecoverFlushStart(&_SFIOState->file, state);
    default:
        *state = 2;
        return 18;
    }
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessClose);
#ifdef SKIP_ASM
int _SFIOProcessClose(int error, int* state, unsigned int* size)
{
    if (state == 0) {
        return 18;
    }
    if (size == 0) {
        return 18;
    }
    if (_SFIOState->state != 7) {
        return 18;
    }
    *state = 1;
    switch ((unsigned int)_SFIOState->action) {
    case 24: // flush
        if (error == 0) {
            _SFIOState->action = 25;
            _SFIOCallbacks->close(_SFIOState->file.handle);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverCloseStart(&_SFIOState->file, state);
    case 25: // close
        if (error == 0) {
            _SFIOState->action = 26;
            _SFIOCallbacks->unMount(_SFIOState->file.device);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 26: // unmount
        if (error == 0) {
            *state = 2;
            return 0;
        }
        *state = 2;
        return error;
    default:
        *state = 2;
        return 18;
    }
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessRecover);
#ifdef SKIP_ASM
int _SFIOProcessRecover(int error, int* state, unsigned int* size)
{
    if (state == 0 || size == 0 || (unsigned int)(_SFIOState->state - 11) >= 3) {
        return 18;
    }
    *state = 1;
    switch ((unsigned int)_SFIOState->action) {
    case 24: // flush
        _SFIOState->action = 25;
        _SFIOCallbacks->close(_SFIOState->file.handle);
        break;
    case 25: // close
        _SFIOState->action = 26;
        _SFIOCallbacks->unMount(_SFIOState->file.device);
        break;
    case 26: // unmount
        *state = 2;
        return SFIOGetLastError();
    default:
        *state = 2;
        return 18;
    }
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOIsInitialized);
#ifdef SKIP_ASM
int SFIOIsInitialized(void)
{
    return _SFIOCallbacks != 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOInit);
#ifdef SKIP_ASM
int SFIOInit(const int* devices, const SFIOGameCallbacksT* callbacks, void* context)
{
    unsigned char count = 0;
    signed char i;
    const int* list;

    if (SFIOIsInitialized()) {
        return 1;
    }
    if (devices == 0) {
        return 12;
    }
    if (devices[0] != -1 && callbacks != 0
        && callbacks->find != 0
        && callbacks->freeSpace != 0
        && callbacks->freeEntry != 0
        && callbacks->mount != 0
        && callbacks->unMount != 0
        && callbacks->open != 0
        && callbacks->close != 0
        && callbacks->create != 0
        && callbacks->remove != 0
        && callbacks->destroy != 0
        && callbacks->read != 0
        && callbacks->write != 0
        && callbacks->seek != 0
        && callbacks->flush != 0
        && callbacks->setAttr != 0
        && callbacks->process != 0 && callbacks->getFile != 0) {
        if (_SFIOCallbacks != 0 || _SFIOState != 0) {
            return 1;
        }
        _SFIOCallbacks = (SFIOCallbacksT*)TibExtMemAlloc(context, sizeof(SFIOCallbacksT), 4);
        if (_SFIOCallbacks == 0
            || (_SFIOState = (SFIOStateT*)TibExtMemAlloc(context, sizeof(SFIOStateT), 4)) == 0) {
            return 7;
        }
    } else {
        return 12;
    }
    _SFIOCallbacks->context = context;
    _SFIOCallbacks->devices = 0;
    list = devices;
    while (*list != -1) {
        if ((*list < 0 || *list >= 8) && *list != 9) {
            return 9;
        }
        if (count == 8) {
            return 12;
        }
        if (*list == 9) {
            for (i = 0; i < 8; i++) {
                _SFIOCallbacks->devices |= 1 << i;
            }
        } else {
            _SFIOCallbacks->devices |= 1 << (unsigned short)*list;
        }
        list++;
        count++;
    }
    _SFIOCallbacks->find = callbacks->find;
    _SFIOCallbacks->freeSpace = callbacks->freeSpace;
    _SFIOCallbacks->freeEntry = callbacks->freeEntry;
    _SFIOCallbacks->mount = callbacks->mount;
    _SFIOCallbacks->unMount = callbacks->unMount;
    _SFIOCallbacks->open = callbacks->open;
    _SFIOCallbacks->close = callbacks->close;
    _SFIOCallbacks->create = callbacks->create;
    _SFIOCallbacks->remove = callbacks->remove;
    _SFIOCallbacks->destroy = callbacks->destroy;
    _SFIOCallbacks->read = callbacks->read;
    _SFIOCallbacks->write = callbacks->write;
    _SFIOCallbacks->seek = callbacks->seek;
    _SFIOCallbacks->flush = callbacks->flush;
    _SFIOCallbacks->setAttr = callbacks->setAttr;
    _SFIOCallbacks->process = callbacks->process;
    _SFIOCallbacks->getFile = callbacks->getFile;
    _SFIOCallbacks->processFuncs = _SFIOProcessFuncs;
    _SFIOCallbacks->validateFuncs = _SFIOValidateFuncs;
    _SFIOState->state = 0;
    _SFIOState->action = 0;
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOShutdown);
#ifdef SKIP_ASM
int SFIOShutdown(void)
{
    if (!SFIOIsInitialized() || _SFIOCallbacks == 0 || _SFIOState == 0) {
        return 2;
    }
    _SFIOCallbacks->find = 0;
    _SFIOCallbacks->freeSpace = 0;
    _SFIOCallbacks->freeEntry = 0;
    _SFIOCallbacks->mount = 0;
    _SFIOCallbacks->unMount = 0;
    _SFIOCallbacks->open = 0;
    _SFIOCallbacks->close = 0;
    _SFIOCallbacks->create = 0;
    _SFIOCallbacks->remove = 0;
    _SFIOCallbacks->destroy = 0;
    _SFIOCallbacks->read = 0;
    _SFIOCallbacks->write = 0;
    _SFIOCallbacks->seek = 0;
    _SFIOCallbacks->flush = 0;
    _SFIOCallbacks->setAttr = 0;
    _SFIOCallbacks->process = 0;
    _SFIOCallbacks->getFile = 0;
    _SFIOState->state = 0;
    _SFIOState->action = 0;
    TibExtMemFree(_SFIOCallbacks->context, (char*)_SFIOState, sizeof(SFIOStateT), 4);
    _SFIOState = 0;
    TibExtMemFree(_SFIOCallbacks->context, (char*)_SFIOCallbacks, sizeof(SFIOCallbacksT), 4);
    _SFIOCallbacks = 0;
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetStorageMediaInfo);
#ifdef SKIP_ASM
int SFIOGetStorageMediaInfo(SFIOFileT* info)
{
    if (info == 0) {
        return 12;
    }
    *info = _SFIOState->file;
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIODeleteStart);
#ifdef SKIP_ASM
int SFIODeleteStart(const char* name, int device, int selection)
{
    if (!SFIOIsInitialized()) {
        return 2;
    }
    if (name == 0) {
        return 12;
    }
    if ((unsigned int)(device + 1) >= 9) {
        return 9;
    }
    if (device != -1 && !(_SFIOCallbacks->devices & (unsigned short)(1 << device))) {
        return 11;
    }
    if (_SFIOState->state != 0) {
        return 13;
    }
    memset(&_SFIOState->file, 0, sizeof(SFIOFileT));
    if (device == -1) {
        if (SFIOGetNumDevices(_SFIOCallbacks->devices) == 1) {
            _SFIOState->file.device = SFIOGetFirstDevice(_SFIOCallbacks->devices);
            _SFIOState->state = 5;
        } else {
            if (selection == 0) {
                _SFIOState->file.device = SFIOGetFirstDevice(_SFIOCallbacks->devices);
                _SFIOState->state = 2;
            } else if (selection == 1) {
                _SFIOState->file.device = SFIOGetLastDevice(_SFIOCallbacks->devices);
                _SFIOState->state = 2;
            } else {
                return 12;
            }
        }
    } else {
        _SFIOState->file.device = device;
        _SFIOState->state = 5;
    }
    SFIOSetLastError(0);
    strcpy(_SFIOState->file.name, name);
    _SFIOState->unk6C = selection;
    llSFIOEnableSharing(1);
    _SFIOCallbacks->mount(_SFIOState->file.device);
    _SFIOState->action = 1;
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOCreateStart);
#ifdef SKIP_ASM
int SFIOCreateStart(const char* name, int device, int selection)
{
    if (!SFIOIsInitialized()) {
        return 2;
    }
    if (name == 0) {
        return 12;
    }
    if (strlen(name) >= sizeof(_SFIOState->file.name)) {
        return 12;
    }
    if ((unsigned int)(device + 1) >= 9) {
        return 9;
    }
    if (device != -1 && !(_SFIOCallbacks->devices & (unsigned short)(1 << device))) {
        return 11;
    }
    if (_SFIOState->state != 0) {
        return 13;
    }
    memset(&_SFIOState->file, 0, sizeof(SFIOFileT));
    if (device == -1) {
        if (SFIOGetNumDevices(_SFIOCallbacks->devices) == 1) {
            _SFIOState->file.device = SFIOGetFirstDevice(_SFIOCallbacks->devices);
            _SFIOState->state = 4;
        } else {
            if (selection == 0) {
                _SFIOState->file.device = SFIOGetFirstDevice(_SFIOCallbacks->devices);
                _SFIOState->state = 1;
            } else if (selection == 1) {
                _SFIOState->file.device = SFIOGetLastDevice(_SFIOCallbacks->devices);
                _SFIOState->state = 1;
            } else {
                return 12;
            }
        }
    } else {
        _SFIOState->file.device = device;
        _SFIOState->state = 4;
    }
    SFIOSetLastError(0);
    strcpy(_SFIOState->file.name, name);
    _SFIOState->unk6C = selection;
    llSFIOEnableSharing(1);
    _SFIOCallbacks->mount(_SFIOState->file.device);
    _SFIOState->action = 1;
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOOpenStart);
#ifdef SKIP_ASM
int SFIOOpenStart(const char* name, int device, int selection)
{
    if (!SFIOIsInitialized()) {
        return 2;
    }
    if (name == 0) {
        return 12;
    }
    if ((unsigned int)(device + 1) >= 9) {
        return 9;
    }
    if (device != -1 && !(_SFIOCallbacks->devices & (unsigned short)(1 << device))) {
        return 11;
    }
    if (_SFIOState->state != 0) {
        return 13;
    }
    memset(&_SFIOState->file, 0, sizeof(SFIOFileT));
    if (device == -1) {
        if (SFIOGetNumDevices(_SFIOCallbacks->devices) == 1) {
            _SFIOState->file.device = SFIOGetFirstDevice(_SFIOCallbacks->devices);
            _SFIOState->state = 6;
        } else {
            if (selection == 0) {
                _SFIOState->file.device = SFIOGetFirstDevice(_SFIOCallbacks->devices);
                _SFIOState->state = 3;
            } else if (selection == 1) {
                _SFIOState->file.device = SFIOGetLastDevice(_SFIOCallbacks->devices);
                _SFIOState->state = 3;
            } else {
                return 12;
            }
        }
    } else {
        _SFIOState->file.device = device;
        _SFIOState->state = 6;
    }
    SFIOSetLastError(0);
    strcpy(_SFIOState->file.name, name);
    _SFIOState->unk6C = selection;
    llSFIOEnableSharing(1);
    _SFIOCallbacks->mount(_SFIOState->file.device);
    _SFIOState->action = 1;
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOCloseStart);
#ifdef SKIP_ASM
int SFIOCloseStart(const SFIOFileT* file)
{
    if (!SFIOIsInitialized()) {
        return 2;
    }
    if (file == 0) {
        return 12;
    }
    if (_SFIOState->state != 0) {
        return 13;
    }
    _SFIOState->file = *file;
    _SFIOState->state = 7;
    _SFIOState->action = 24;
    _SFIOCallbacks->flush(file->handle);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOSeekStart);
#ifdef SKIP_ASM
int SFIOSeekStart(const SFIOFileT* file, int offset, int whence)
{
    if (!SFIOIsInitialized()) {
        return 2;
    }
    if (file == 0) {
        return 12;
    }
    if (_SFIOState->state != 0) {
        return 13;
    }
    _SFIOState->state = 8;
    _SFIOState->action = 27;
    SFIOSetLastError(0);
    _SFIOState->file = *file;
    if (whence == 0) {
        // seek from the start: skip the reserved header
        _SFIOState->unk70 = offset + SFIOGetReservedSize();
        _SFIOCallbacks->seek(_SFIOState->file.handle, offset + SFIOGetReservedSize(), 0);
    } else {
        _SFIOState->unk70 = offset;
        _SFIOCallbacks->seek(_SFIOState->file.handle, offset, whence);
    }
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOReadStart);
#ifdef SKIP_ASM
int SFIOReadStart(const SFIOFileT* file, void* data, unsigned int size)
{
    if (!SFIOIsInitialized()) {
        return 2;
    }
    if (file == 0) {
        return 12;
    }
    if (_SFIOState->state != 0) {
        return 13;
    }
    _SFIOState->state = 10;
    _SFIOState->action = 29;
    SFIOSetLastError(0);
    _SFIOState->file = *file;
    _SFIOState->unk70 = size;
    _SFIOCallbacks->read(file->handle, data, size);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOWriteStart);
#ifdef SKIP_ASM
int SFIOWriteStart(const SFIOFileT* file, const void* data, unsigned int size)
{
    if (!SFIOIsInitialized()) {
        return 2;
    }
    if (file == 0) {
        return 12;
    }
    if (_SFIOState->state != 0) {
        return 13;
    }
    _SFIOState->state = 9;
    _SFIOState->action = 28;
    SFIOSetLastError(0);
    _SFIOState->file = *file;
    _SFIOState->unk70 = size;
    _SFIOCallbacks->write(file->handle, data, size);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOProcess);
#ifdef SKIP_ASM
int SFIOProcess(int* state, unsigned int* size)
{
    int error;
    int done;
    int current;

    if (!SFIOIsInitialized()) {
        return 2;
    }
    if (_SFIOCallbacks->process == 0) {
        return 13;
    }
    if (state == 0) {
        return 12;
    }
    if (size == 0) {
        return 12;
    }
    error = _SFIOCallbacks->process(state, (int*)size);
    if (*state == 0 && _SFIOState->state != 0) {
        return 15;
    }
    done = *state;
    if (done != 2) {
        return error;
    }
    error = _SFIOCallbacks->validateFuncs[_SFIOState->action](error, 2, *size);
    if (error == 10) {
        _SFIOState->state = 0;
        _SFIOState->action = 0;
        return error;
    }
    if (error == 16) {
        return error;
    }
    error = _SFIOCallbacks->processFuncs[_SFIOState->state](error, state, size);
    if (*state == done) {
        current = _SFIOState->state;
        if (current == 5 || current == 2 || current == 7 || current == 11 || current == 12 || current == 13) {
            llSFIOEnableSharing(0);
        }
        _SFIOState->state = 0;
        _SFIOState->action = 0;
    }
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetDeviceInformation);
#ifdef SKIP_ASM
int SFIOGetDeviceInformation(const void* device, SFIODeviceInfoT* info)
{
    if (info == 0) {
        return 12;
    }
    if (!SFIOIsInitialized()) {
        return 2;
    }
    if ((unsigned int)device >= 8) {
        return 9;
    }
    llSFIOGetDeviceInformation((unsigned int)device, info);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOSetSystemData);
#ifdef SKIP_ASM
int SFIOSetSystemData(const SFIOSaveInfoT* data)
{
    if (data == 0) {
        return 12;
    }
    if (!SFIOIsInitialized()) {
        return 2;
    }
    _SFIOCallbacks->systemData = *data;
    SFIOCalculateSaveSize(data, &_SFIOCallbacks->saveSize, &_SFIOCallbacks->saveBlocks);
    return llSFIOValidateSystemData(data);
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOValidateFilename);
#ifdef SKIP_ASM
int SFIOValidateFilename(const char* name)
{
    return llSFIOValidateFilename(name);
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOStringToShiftJIS);
#ifdef SKIP_ASM
// Converts ASCII to full-width ShiftJIS (stored byte-swapped); ShiftJIS lead bytes 0x81-0x98 pass through.
void SFIOStringToShiftJIS(const char* string, unsigned short* sjis)
{
    // the second byte of the 0x81xx full-width form of each ASCII punctuation character
    unsigned char punctuation[33] = {
        0x40, 0x49, 0x68, 0x94, 0x90, 0x93, 0x95, 0x66, 0x69, 0x6A, 0x96, 0x7B, 0x43, 0x7C, 0x44, 0x5E, // ' ' to '/'
        0x46, 0x47, 0x71, 0x81, 0x72, 0x48, 0x97,                                                       // ':' to '@'
        0x6D, 0x8F, 0x6E, 0x4F, 0x51, 0x65,                                                             // '[' to '`'
        0x6F, 0x62, 0x70, 0x50,                                                                         // '{' to '~'
    };
    unsigned char i = 0;
    unsigned short c;

    for (c = *string++; c != 0; c = *string++) {
        if ((unsigned short)(c - 0x81) < 0x18) {
            c = (c << 8) + *string++;
        } else if (c >= 0x7B) {
            c = punctuation[c - 0x5E] + 0x8100;
        } else if (c >= 0x61) {
            c += 0x8220; // 'a' -> 0x8281
        } else if (c >= 0x5B) {
            c = punctuation[c - 0x44] + 0x8100;
        } else if (c >= 0x41) {
            c += 0x821F; // 'A' -> 0x8260
        } else if (c >= 0x3A) {
            c = punctuation[c - 0x2A] + 0x8100;
        } else if (c >= 0x30) {
            c += 0x821F; // '0' -> 0x824F
        } else {
            c = punctuation[c - 0x20] + 0x8100;
        }
        c = (c >> 8) | ((c & 0xFF) << 8);
        sjis[i++] = c;
    }
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOShiftJISToString);
#ifdef SKIP_ASM
// The reverse of SFIOStringToShiftJIS (but '{' to '~' come back as k + 0x7B, as in retail); stops at the first character it can't convert.
void SFIOShiftJISToString(const unsigned short* sjis, char* string)
{
    unsigned char punctuation[33] = {
        0x40, 0x49, 0x68, 0x94, 0x90, 0x93, 0x95, 0x66, 0x69, 0x6A, 0x96, 0x7B, 0x43, 0x7C, 0x44, 0x5E, // ' ' to '/'
        0x46, 0x47, 0x71, 0x81, 0x72, 0x48, 0x97,                                                       // ':' to '@'
        0x6D, 0x8F, 0x6E, 0x4F, 0x51, 0x65,                                                             // '[' to '`'
        0x6F, 0x62, 0x70, 0x50,                                                                         // '{' to '~'
    };
    unsigned char n = 0;
    unsigned short c;
    unsigned short k;
    signed char i;

    for (c = *sjis++; c != 0; c = *sjis++) {
        c = (c >> 8) | (((c & 0xFF) << 8) & 0xFF00);
        if ((c & 0x8100) == 0x8100) {
            c &= 0xFF;
            for (i = 0; i <= 32; i++) {
                if (punctuation[i] == c) {
                    k = i;
                    if (k >= 0x1D) {
                        string[n++] = k + 0x7B;
                    } else if (k >= 0x17) {
                        string[n++] = k + 0x5B;
                    } else if (k >= 0x10) {
                        string[n++] = k + 0x3A;
                    } else {
                        string[n++] = k + 0x20;
                    }
                    break;
                }
            }
        } else if ((c & 0x8200) == 0x8200) {
            if ((unsigned short)(c - 0x8281) < 26) {
                string[n++] = c - 0x20;
            } else if ((unsigned short)(c - 0x8260) < 26) {
                string[n++] = c - 0x1F;
            } else if ((unsigned short)(c - 0x824F) < 10) {
                string[n++] = c - 0x1F;
            }
        } else {
            break;
        }
    }
    string[n] = 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOCalculateSaveSize);
#ifdef SKIP_ASM
void SFIOCalculateSaveSize(const SFIOSaveInfoT* info, unsigned int* size, int* blocks)
{
    llSFIOCalculateSaveSize(info, size, blocks);
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetSignatureMethod);
#ifdef SKIP_ASM
void SFIOGetSignatureMethod(const void** method)
{
    llSFIOGetSignatureMethod(method);
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetReservedSize);
#ifdef SKIP_ASM
int SFIOGetReservedSize(void)
{
    return llSFIOGetReservedSize();
}
#endif
