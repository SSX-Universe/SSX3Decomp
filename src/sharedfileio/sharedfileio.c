#include "common.h"
#include "sharedfileio.h"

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

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetNumDevices);
#ifdef SKIP_ASM
// 77.9%: scheduling only, see docs/problematic_functions.md
int SFIOGetNumDevices(unsigned short devices)
{
    int count;
    int device;

    for (device = count = 0; device < 8; device++) {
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
// 83.9%: scheduling only, see docs/problematic_functions.md
int SFIORecoverFlushStart(int device, int* started)
{
    int (*flush)(int);

    *started = 1;
    _SFIOState->state = 11;
    _SFIOState->action = 0x18;
    flush = _SFIOCallbacks->flush;
    flush(_SFIOState->file.handle);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIORecoverCloseStart);
#ifdef SKIP_ASM
// 83.9%: scheduling only, see docs/problematic_functions.md
int SFIORecoverCloseStart(int device, int* started)
{
    int (*close)(int);

    *started = 1;
    _SFIOState->state = 12;
    _SFIOState->action = 0x19;
    close = _SFIOCallbacks->close;
    close(_SFIOState->file.handle);
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIORecoverUnMountStart);
#ifdef SKIP_ASM
// 91.6%: scheduling only, see docs/problematic_functions.md
int SFIORecoverUnMountStart(int device, int* started)
{
    int (*unMount)(int);

    *started = 1;
    _SFIOState->action = 0x1A;
    _SFIOState->state = 13;
    unMount = _SFIOCallbacks->unMount;
    unMount(device);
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
// 73.1%: scheduling only, see docs/problematic_functions.md
int _SFIOValidateMount(int error)
{
    if (_SFIOState->action != 1) {
        return 0x12;
    }
    if (error == 0 || error == 3 || error == 0x11) {
        return error;
    }
    return 0x10;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateFind);
#ifdef SKIP_ASM
// 79.1%: scheduling only, see docs/problematic_functions.md
int _SFIOValidateFind(int error)
{
    if (_SFIOState->action != 2) {
        return 0x12;
    }
    if (error == 0 || error == 4 || error == 3 || error == 9 || error == 0x11) {
        return error;
    }
    return 0x10;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateSeekReadWrite);
#ifdef SKIP_ASM
// 88.9%: scheduling only, see docs/problematic_functions.md
int _SFIOValidateSeekReadWrite(int error)
{
    if (_SFIOState->action != 0x1B && _SFIOState->action != 0x1D && _SFIOState->action != 0x1C && _SFIOState->action != 7 && _SFIOState->action != 0xB && _SFIOState->action != 0x18) {
        return 0x12;
    }
    if (error == 0 || error == 3 || error == 4 || error == 9 || error == 0xE || error == 0xD || error == 0x11 || error == 0xA) {
        return error;
    }
    return 0x10;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateFlush);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateClose);
#ifdef SKIP_ASM
// 84.3%: scheduling only, see docs/problematic_functions.md
int _SFIOValidateClose(int error)
{
    if (_SFIOState->action != 0x19 && _SFIOState->action != 9 && _SFIOState->action != 0xD && _SFIOState->action != 0x11) {
        return 0x12;
    }
    if (error == 0 || error == 3 || error == 4 || error == 9 || error == 0x11) {
        return error;
    }
    return 0x10;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateUnMount);
#ifdef SKIP_ASM
// 76.5%: scheduling only, see docs/problematic_functions.md
int _SFIOValidateUnMount(int error)
{
    if (_SFIOState->action != 0x1A) {
        return 0x12;
    }
    if (error == 0 || error == 3 || error == 9 || error == 0x11) {
        return error;
    }
    return 0x10;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateCreate);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateOpen);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateDelete);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateDestroy);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateGetFreeSpace);
#ifdef SKIP_ASM
// 84.9%: scheduling only, see docs/problematic_functions.md
int _SFIOValidateGetFreeSpace(int error)
{
    int result = 0x12;

    if (_SFIOState->action == 3) {
        result = 0x10;
        if (error == 0 || error == 3 || error == 0x11) {
            result = error;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateGetFreeEntry);
#ifdef SKIP_ASM
// 73.1%: scheduling only, see docs/problematic_functions.md
int _SFIOValidateGetFreeEntry(int error)
{
    if (_SFIOState->action != 4) {
        return 0x12;
    }
    if (error == 0 || error == 3 || error == 0x11) {
        return error;
    }
    return 0x10;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateSetAttr);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessNoAction);
#ifdef SKIP_ASM
int _SFIOProcessNoAction(int error)
{
    return error;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessOpen);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessSeekReadWrite);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessClose);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessRecover);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOIsInitialized);
#ifdef SKIP_ASM
int SFIOIsInitialized(void)
{
    return _SFIOCallbacks != 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOInit);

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

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOCreateStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOOpenStart);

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
// 79.0%: the two seek branches are laid out the other way round, see docs/problematic_functions.md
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
    if (whence != 0) {
        _SFIOState->unk70 = offset;
        _SFIOCallbacks->seek(_SFIOState->file.handle, offset, whence);
    } else {
        // seek from the start: skip the reserved header
        _SFIOState->unk70 = offset + SFIOGetReservedSize();
        _SFIOCallbacks->seek(_SFIOState->file.handle, offset + SFIOGetReservedSize(), 0);
    }
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOReadStart);
#ifdef SKIP_ASM
// 98.5%: one register differs, see docs/problematic_functions.md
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
// 98.5%: one register differs, see docs/problematic_functions.md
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

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetDeviceInformation);
#ifdef SKIP_ASM
int SFIOGetDeviceInformation(const void* device, char* info)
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

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOShiftJISToString);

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
