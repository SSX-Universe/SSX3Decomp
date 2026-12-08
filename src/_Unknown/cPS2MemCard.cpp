#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/cPS2MemCard", GetDevice__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetDevice()
{
    return Device;
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", IsInvalid__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsInvalid()
{
    return IsInvalid(Device);
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", IsAvailable__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsAvailable()
{
    return IsAvailable(Device);
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", IsUsable__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsUsable(int device)
{
    bool usable = false;
    if (!IsInvalid(device) && !IsDamaged(device) && IsFormatted(device)) {
        usable = IsAvailable(device) != 0;
    }
    return usable;
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", IsFormatted__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFormatted()
{
    return IsFormatted(Device);
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", IsWrongDevice__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsWrongDevice()
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", IsWrongDevice__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsWrongDevice(int device)
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", CardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::CardChanged()
{
    return func_002C53C8(Device);
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", GetStatus__11cPS2MemCardPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetStatus(unsigned short* text)
{
    func_002C53E0(Device, text);
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", GetMaxFiles__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetMaxFiles()
{
    return MaxFiles;
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", GetMaxDevices__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetMaxDevices()
{
    return 2;
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", GetDeviceNameRaw__11cPS2MemCardiPUsi);
#ifdef SKIP_ASM
void cPS2MemCard::GetDeviceNameRaw(int device, unsigned short* name, int size)
{
    GetDeviceName(device, name, size);
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", HasCustomDeviceName__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::HasCustomDeviceName()
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cPS2MemCard", func_002D39B0);

INCLUDE_ASM("_Unknown/cPS2MemCard", GetLastError__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetLastError()
{
    return func_002C51D0(Device);
}
#endif
