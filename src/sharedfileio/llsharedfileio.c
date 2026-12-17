#include "common.h"
#include "sharedfileio.h"
#include <string.h>

extern char _llSFIOWildcard[]; // "*": the search name prefix (addressed absolutely)

const void* ChecksumCRC32QueryType(void);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetDeviceInformation);
#ifdef SKIP_ASM
void llSFIOGetDeviceInformation(unsigned int device, SFIODeviceInfoT* info)
{
    switch (device) {
    case 0:
        info->uPort = 0;
        info->uSlot = 0;
        break;
    case 1:
        info->uPort = 0;
        info->uSlot = 1;
        break;
    case 2:
        info->uPort = 0;
        info->uSlot = 2;
        break;
    case 3:
        info->uPort = 0;
        info->uSlot = 3;
        break;
    case 4:
        info->uSlot = 0;
        info->uPort = 1;
        break;
    case 5:
        info->uPort = 1;
        info->uSlot = 1;
        break;
    case 6:
        info->uPort = 1;
        info->uSlot = 2;
        break;
    case 7:
        info->uPort = 1;
        info->uSlot = 3;
        break;
    }
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOMakeSearchName);
#ifdef SKIP_ASM
// Returns the end of the name it wrote.
char* llSFIOMakeSearchName(char* search, const SFIOSaveInfoT* info, const char* name)
{
    char* p = search + 1;

    memset(search, 0, 0x20);
    search[0] = _llSFIOWildcard[0];
    memcpy(p, name, strlen(name));
    return p + strlen(name);
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOMakeNames);
#ifdef SKIP_ASM
void llSFIOMakeNames(char* dir, char* path, const SFIOSaveInfoT* info, const char* name)
{
    char* p;

    memset(dir, 0, 0x20);
    memcpy(dir, "PSCD10088", 9);
    p = dir + 9;
    memcpy(p, name, strlen(name));
    p += strlen(name);
    memset(path, 0, 0x20);
    memcpy(path, "PSCD10088", 9);
    p = path + 9;
    memcpy(p, name, strlen(name));
    p += strlen(name);
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOProcessCreate);
#ifdef SKIP_ASM
// Creates a save: mount, find, check the free space and entries, create the directory, then write and close the
// system data, view.ico and icon.sys in turn. Each step's callback result comes back in error and *size.
int llSFIOProcessCreate(int error, int* state, unsigned int* size)
{
    char search[0x50];
    int current;
    int retry;
    int device;
    int handle;
    int iconHandle;

    if (state == 0) {
        return 18;
    }
    if (size == 0) {
        return 18;
    }
    current = _SFIOState->state;
    if (current != 1 && current != 4) {
        return 18;
    }
    *state = 1;
    switch (_SFIOState->action) {
    case 1: // mount
        if (error == 0) {
            llSFIOMakeSearchName(search, &_SFIOCallbacks->systemData, _SFIOState->file.name);
            _SFIOState->action = 2;
            _SFIOCallbacks->find(search, _SFIOState->file.device);
            break;
        }
        if (error != 3) {
            *state = 2;
            return error;
        }
        retry = _SFIOState->state;
        if (retry == 1) {
            // no card: try the next device
            device = SFIOGetNextDevice(_SFIOCallbacks->devices, _SFIOState->unk6C);
            _SFIOState->file.device = device;
            if (device != -1) {
                _SFIOState->action = retry;
                _SFIOCallbacks->mount(device);
                return 0;
            }
            *state = 2;
            return SFIOGetLastError();
        }
        *state = 2;
        return error;
    case 2: // find
        if (error == 0) {
            if (*size == 0) {
                _SFIOState->action = 3;
                _SFIOCallbacks->freeSpace(_SFIOState->file.device);
                break;
            }
            if (*size != 1) {
                *state = 2;
                return 10;
            }
            // already there
            SFIOSetLastError(8);
            _SFIOState->action = 26;
            _SFIOCallbacks->unMount(_SFIOState->file.device);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 3: // free space
        if (error == 0) {
            if ((int)*size < 0) {
                *state = 2;
                return 10;
            }
            if (*size >= _SFIOCallbacks->saveSize) {
                _SFIOState->action = 4;
                _SFIOCallbacks->freeEntry(_SFIOState->file.device);
                break;
            }
            SFIOSetLastError(14);
            _SFIOState->action = 26;
            _SFIOCallbacks->unMount(_SFIOState->file.device);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 4: // free entries
        if (error == 0) {
            if ((int)*size < 0) {
                *state = 2;
                return 10;
            }
            if (*size >= _SFIOCallbacks->saveBlocks) {
                llSFIOMakeNames(_SFIOState->file.dir, _SFIOState->file.path, &_SFIOCallbacks->systemData,
                                _SFIOState->file.name);
                _SFIOState->action = 5;
                _SFIOCallbacks->create(_SFIOState->file.dir, _SFIOCallbacks->saveSize, _SFIOState->file.device);
                break;
            }
            SFIOSetLastError(14);
            _SFIOState->action = 26;
            _SFIOCallbacks->unMount(_SFIOState->file.device);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 5: // create
        if (error == 0) {
            _SFIOState->action = 14;
            _SFIOCallbacks->open(_SFIOState->file.dir, _SFIOState->file.dir, _SFIOState->file.device, 0x203);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 14: // open the system data
        if (error == 0) {
            handle = *size;
            if (handle >= 0) {
                _SFIOState->action = 16;
                _SFIOState->file.handle = handle;
                _SFIOCallbacks->flush(handle);
                break;
            }
            SFIOSetLastError(error);
            return SFIORecoverFlushStart(&_SFIOState->file, state);
        }
        SFIOSetLastError(error);
        return SFIORecoverFlushStart(&_SFIOState->file, state);
    case 16: // flush
        if (error == 0) {
            _SFIOState->action = 17;
            _SFIOCallbacks->close(_SFIOState->file.handle);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverCloseStart(&_SFIOState->file, state);
    case 17: // close
        if (error == 0) {
            _SFIOState->action = 6;
            _SFIOCallbacks->open(_SFIOState->file.dir, "view.ico", _SFIOState->file.device, 0x203);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 6: // open view.ico
        if (error == 0) {
            iconHandle = *size;
            _SFIOState->action = 7;
            _SFIOState->file.handle = iconHandle;
            _SFIOCallbacks->write(iconHandle, (const void*)_SFIOCallbacks->systemData.unk000,
                                  _SFIOCallbacks->systemData.dataSize);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 7: // write view.ico
        if (error == 0) {
            _SFIOState->action = 8;
            _SFIOCallbacks->flush(_SFIOState->file.handle);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverFlushStart(&_SFIOState->file, state);
    case 8: // flush view.ico
        if (error == 0) {
            _SFIOState->action = 9;
            _SFIOCallbacks->close(_SFIOState->file.handle);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverCloseStart(&_SFIOState->file, state);
    case 9: // close view.ico
        if (error == 0) {
            _SFIOState->action = 10;
            _SFIOCallbacks->open(_SFIOState->file.dir, "icon.sys", _SFIOState->file.device, 0x203);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 10: // open icon.sys
        if (error == 0) {
            _SFIOState->file.handle = *size;
            _SFIOState->action = 11;
            _SFIOCallbacks->write(_SFIOState->file.handle, _SFIOCallbacks->systemData.unk008, 0x3C4);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 11: // write icon.sys
        if (error == 0) {
            _SFIOState->action = 12;
            _SFIOCallbacks->flush(_SFIOState->file.handle);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverFlushStart(&_SFIOState->file, state);
    case 12: // flush icon.sys
        if (error == 0) {
            _SFIOState->action = 13;
            _SFIOCallbacks->close(_SFIOState->file.handle);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverCloseStart(&_SFIOState->file, state);
    case 13: // close icon.sys
        if (error == 0) {
            _SFIOState->action = 26;
            _SFIOCallbacks->unMount(_SFIOState->file.device);
            break;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 26: // unmount
        if (error == 0) {
            if (_SFIOState->state == 4) {
                *state = 2;
                return SFIOGetLastError();
            }
            if (SFIOGetLastError() == 0) {
                *state = 2;
                return 0;
            }
            // something failed: try the next device
            device = SFIOGetNextDevice(_SFIOCallbacks->devices, _SFIOState->unk6C);
            _SFIOState->file.device = device;
            if (device != -1) {
                _SFIOState->action = 1;
                _SFIOCallbacks->mount(device);
                return 0;
            }
            *state = 2;
            return SFIOGetLastError();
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

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOProcessDelete);
#ifdef SKIP_ASM
// Deletes a save: mount, find, remove icon.sys, view.ico and the system data file, destroy the directory, unmount.
// A failed remove is remembered but the next one still runs; error 3 (no card) stops at once.
int llSFIOProcessDelete(int error, int* state, unsigned int* size)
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
    if (current != 2 && current != 5) {
        return 18;
    }
    *state = 1;
    switch (_SFIOState->action) {
    case 1: // mount
        SFIOSetLastError(0);
        if (error == 0) {
            llSFIOMakeSearchName(search, &_SFIOCallbacks->systemData, _SFIOState->file.name);
            _SFIOState->action = 2;
            _SFIOCallbacks->find(search, _SFIOState->file.device);
            break;
        }
        if (error != 3) {
            *state = 2;
            return error;
        }
        if (_SFIOState->state == 2) {
            // no card: try the next device
            device = SFIOGetNextDevice(_SFIOCallbacks->devices, _SFIOState->unk6C);
            _SFIOState->file.device = device;
            if (device != -1) {
                _SFIOState->action = 1;
                _SFIOCallbacks->mount(device);
                return 0;
            }
            *state = 2;
            return SFIOGetLastError();
        }
        *state = 2;
        return error;
    case 2: // find
        if (error == 0) {
            if (*size == 1) {
                _SFIOCallbacks->getFile(_SFIOState->file.dir);
                _SFIOState->action = 19;
                _SFIOCallbacks->remove(_SFIOState->file.dir, "icon.sys", _SFIOState->file.device);
                break;
            }
            if (*size == 0) {
                // not found
                SFIOSetLastError(4);
                return SFIORecoverUnMountStart(_SFIOState->file.device, state);
            }
            *state = 2;
            return 10;
        }
        SFIOSetLastError(error);
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 19: // remove icon.sys
        if (error == 3) {
            if (SFIOGetLastError() == 0) {
                SFIOSetLastError(3);
            }
            return SFIORecoverUnMountStart(_SFIOState->file.device, state);
        }
        if (error != 4 && SFIOGetLastError() == 0) {
            SFIOSetLastError(error);
        }
        _SFIOState->action = 20;
        _SFIOCallbacks->remove(_SFIOState->file.dir, "view.ico", _SFIOState->file.device);
        break;
    case 20: // remove view.ico
        if (error == 3) {
            if (SFIOGetLastError() == 0) {
                SFIOSetLastError(3);
            }
            return SFIORecoverUnMountStart(_SFIOState->file.device, state);
        }
        if (error != 4 && SFIOGetLastError() == 0) {
            SFIOSetLastError(error);
        }
        _SFIOState->action = 21;
        _SFIOCallbacks->remove(_SFIOState->file.dir, _SFIOState->file.dir, _SFIOState->file.device);
        break;
    case 21: // remove the system data file
        if (error == 3) {
            if (SFIOGetLastError() == 0) {
                SFIOSetLastError(3);
            }
            return SFIORecoverUnMountStart(_SFIOState->file.device, state);
        }
        if (error != 4 && SFIOGetLastError() == 0) {
            SFIOSetLastError(error);
        }
        _SFIOState->action = 18;
        _SFIOCallbacks->destroy(_SFIOState->file.dir, _SFIOState->file.device);
        break;
    case 18: // destroy the directory
        if (error == 0) {
            if (SFIOGetLastError() == 0) {
                SFIOSetLastError(0);
            }
            _SFIOState->action = 26;
            _SFIOCallbacks->unMount(_SFIOState->file.device);
            break;
        }
        if (SFIOGetLastError() == 0) {
            SFIOSetLastError(error);
        }
        return SFIORecoverUnMountStart(_SFIOState->file.device, state);
    case 26: // unmount
        if (error == 0) {
            if (_SFIOState->state == 5) {
                *state = 2;
                return SFIOGetLastError();
            }
            if (SFIOGetLastError() == 0) {
                *state = 2;
                return 0;
            }
            // something failed: try the next device
            device = SFIOGetNextDevice(_SFIOCallbacks->devices, _SFIOState->unk6C);
            _SFIOState->file.device = device;
            if (device != -1) {
                _SFIOState->action = 1;
                _SFIOCallbacks->mount(device);
                return 0;
            }
            *state = 2;
            return SFIOGetLastError();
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

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOValidateFilename);
#ifdef SKIP_ASM
int llSFIOValidateFilename(const char* name)
{
    return 1;
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOCalculateSaveSize);
#ifdef SKIP_ASM
void llSFIOCalculateSaveSize(const SFIOSaveInfoT* info, unsigned int* size, int* blocks)
{
    unsigned int icon;
    unsigned int data;

    if (info->iconSize & 0x3FF) {
        icon = ((info->iconSize >> 10) + 1) << 10;
    } else {
        icon = (info->iconSize >> 10) << 10;
    }
    if (info->dataSize & 0x3FF) {
        data = ((info->dataSize >> 10) + 1) << 10;
    } else {
        data = (info->dataSize >> 10) << 10;
    }
    *size = icon + data + 0x1400;
    *blocks = 3;
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetSignatureMethod);
#ifdef SKIP_ASM
void llSFIOGetSignatureMethod(const void** method)
{
    const void* type = ChecksumCRC32QueryType();

    if (method != 0) {
        *method = type;
    }
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOEnableSharing);
#ifdef SKIP_ASM
void llSFIOEnableSharing(int enable) {}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetReservedSize);
#ifdef SKIP_ASM
int llSFIOGetReservedSize(void)
{
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOValidateSystemData);
#ifdef SKIP_ASM
int llSFIOValidateSystemData(const SFIOSaveInfoT* data)
{
    int result = 0xC;

    if (data != 0) {
        result = 0;
    }
    return result;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
char _llSFIOWildcard[] = "*";
#endif
