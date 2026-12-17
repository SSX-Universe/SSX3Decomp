#ifndef UTIL_BXPS2MEMCARD_H
#define UTIL_BXPS2MEMCARD_H

#pragma interface

#include "main/memcard.h"
#include "libmc.h"

// cPS2MemCard's libmc globals; no source names.
extern int gMcInfoType;
extern int gMcInfoFree;
extern int gLastMcSyncResult; // the result of the last sceMcSync
extern int gMcInfoFormat;

// A device's slot in cPS2MemCard. Size 0x14; no source name.
struct tMemCardDevice {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int FreeSpace; // GetFreeSpace returns it; GetFreeSpace gives the current device's; descriptive name
    /* 0x08 */ int Result;    // the last libmc result for the device
    /* 0x0C */ int Formatted;
    /* 0x10 */ int Changed;   // CardChanged tests it for CardChanged
};

// A save file's entry in cPS2MemCard. Size 0x78; no source name.
struct tMemCardFile {
    /* 0x00 */ int Broken; // set by SetBrokenFile
    /* 0x04 */ int Unknown04; // a non-zero value also counts as broken
    /* 0x08 */ int Disabled;
    /* 0x0C */ char Name[0x40];
    /* 0x4C */ char Title[0x22]; // from icon.sys; GetTitleString shows it from its seventh character
    /* 0x6E */ unsigned char Resv2; // libmc name: the modification time is a sceMcStDateTime from here (its reserved byte first)
    /* 0x6F */ unsigned char Second;
    /* 0x70 */ unsigned char Minute;
    /* 0x71 */ unsigned char Hour;
    /* 0x72 */ unsigned char Day;
    /* 0x73 */ unsigned char Month;
    /* 0x74 */ unsigned short Year;
    /* 0x76 */ char Unknown76[0x2];
};

// libmc's file time (Sony's names).
struct sceMcStDateTime {
    /* 0x0 */ unsigned char Resv2;
    /* 0x1 */ unsigned char Sec;
    /* 0x2 */ unsigned char Min;
    /* 0x3 */ unsigned char Hour;
    /* 0x4 */ unsigned char Day;
    /* 0x5 */ unsigned char Month;
    /* 0x6 */ unsigned short Year;
};

// A libmc directory entry (Sony's names; EntryName is unsigned char in libmc.h, char here for the string calls).
// Size 0x40.
struct sceMcTblGetDir {
    /* 0x00 */ sceMcStDateTime _Create;
    /* 0x08 */ sceMcStDateTime _Modify;
    /* 0x10 */ unsigned int FileSizeByte;
    /* 0x14 */ unsigned short AttrFile;
    /* 0x16 */ unsigned short Reserve1;
    /* 0x18 */ unsigned int Reserve2;
    /* 0x1C */ unsigned int PdaAplNo;
    /* 0x20 */ char EntryName[0x20];
};

// The PS2 memory card device. Only the members used by decompiled code are declared.
class cPS2MemCard : public cMemCard {
public:
    cPS2MemCard();
    virtual ~cPS2MemCard();
    virtual void Init(); // slot 2; the constructor calls it
    virtual void Update();
    virtual int GetDevice();
    virtual void CheckDevice(int device);
    virtual void GetDir(const char* dir);
    virtual void GetDir(const unsigned short* dir);
    virtual void Format();
    virtual bool DidFormatFail();
    virtual void DeleteFileSlot(int slot);
    virtual bool IsBusy();
    virtual void CleanUp();
    virtual int GetNumFiles();
    virtual void GetTitleString(int slot, unsigned short* title);
    virtual void GetFileDate(int slot, unsigned short* date);
    virtual void GetFileTime(int slot, unsigned short* time);
    virtual int GetLastSavedFile();
    virtual int GetDataSize();
    virtual void SetDataSize(int size);
    virtual int GetFreeSpace(); // descriptive name
    virtual int GetTotalSpace();
    virtual int SpaceRequired(int size);
    virtual int SpaceRequired();
    virtual int GetBlockSize();
    virtual int GetFreeDirEntries();
    virtual void StartFileSlotRead(int slot, char* data, int size); // descriptive name
    virtual void ReadData(char* data, int size);
    virtual int IsReadWaiting();
    virtual void SetReadClose();
    virtual void SetReadFailed();
    virtual void CreateFileSlot(const char* name);
    virtual void CreateFileSlot(const unsigned short* name);
    virtual void StartFileSlotWrite(const char* name, char* data, int size);
    virtual void StartFileSlotWrite(const unsigned short* name, char* data, int size);
    virtual void StartFileSlotWrite(int slot, char* data, int size);
    virtual void SetFileSlotInfo(const char* name, int unknown);
    virtual void SetBrokenFile(int slot);
    virtual void WriteData(char* data, int size);
    virtual int IsWriteWaiting();
    virtual void SetWriteClose();
    virtual void SetWriteFailed();
    virtual void SetTitleString(const unsigned short* title);
    virtual void SetTitleString(int);
    virtual void ClearCardChanged();
    virtual bool IsInvalid(int device);
    virtual bool IsInvalid();
    virtual bool IsDamaged(int device);
    virtual bool IsDamaged();
    virtual bool IsAvailable(int device);
    virtual bool IsAvailable();
    virtual bool IsUsable(int device); // descriptive name
    virtual bool IsFormatted();
    virtual bool IsFormatted(int device);
    virtual bool IsEncodingCorrect(int device);
    virtual bool IsEncodingCorrect();
    virtual bool IsWrongDevice();
    virtual bool IsWrongDevice(int device);
    virtual bool IsRemovable(int device);
    virtual bool IsRemovable();
    virtual bool CardChanged(); // descriptive name
    virtual void GetStatus(unsigned short* text); // descriptive name
    virtual bool IsFileSlotBroken(int slot);
    virtual bool IsFileSlotDisabled(int slot);
    virtual bool HasFileName(int slot);
    virtual int GetMaxFiles();
    virtual int GetMaxDevices();
    virtual void GetDeviceName(int device, unsigned short* name, int size);
    virtual void GetDeviceNameRaw(int device, unsigned short* name, int size);
    virtual bool HasCustomDeviceName();
    virtual bool DidErrorOccur();
    virtual bool FileExistsError();
    virtual int func_002D39B0() { return Unknown003C; } // unnamed

    void StartGetSaveDir(); // descriptive name
    virtual void RequestDeleteSlot(int slot); // descriptive name; slot 77
    void StartDeleteLookup(); // descriptive name
    void StartFormat(); // descriptive name
    int StartGetInfo(); // descriptive name
    void StartDeleteIcon(); // descriptive name
    void ClearDeviceInfo(); // descriptive name
    void ClearDirEntry(); // descriptive name
    void SetBadFile(int slot); // descriptive name
    bool IsSystemError(int result); // descriptive name
    void SelectDevice(int device); // descriptive name
    void StartGetDir(); // descriptive name
    void StartOpen(); // descriptive name
    void StartClose(); // descriptive name
    void StartSeek(); // descriptive name
    void StartFlush(); // descriptive name
    void StartRead(); // descriptive name
    void StartWrite(); // descriptive name
    void StartMakeDir(); // descriptive name
    void StartDelete(); // descriptive name
    void RequestGetDir(const char* dir); // descriptive name
    void GetDirEntryName(int index, char* name); // descriptive name
    void OpenFile(const char* path, int mode); // descriptive name
    void CloseFile(); // descriptive name
    void SeekFile(int unknown1, int unknown2); // descriptive name
    void FlushFile(); // descriptive name
    void ReadFile(char* data, int size); // descriptive name
    void WriteFile(char* data, int size); // descriptive name
    void MakeDir(const char* path, int size); // descriptive name
    void DeleteFile(const char* path); // descriptive name
    void DisableFullSlots(); // descriptive name
    void StartFileSlotRead(const char* name, char* data, int size); // starts reading the named file
    void SetState(int state); // runs the card state machine from this state
    int GetResult(int device); // the device's error result, or -10
    int GetLastError(); // the current device's error result
    int GetState(); // July 17 name
    void UnMount(); // July 17 name; empty
    int GetUnknown0054(); // descriptive name: the last inline in the header, returns NumDirFound
    int GetLastSyncResult(); // descriptive name: returns gLastMcSyncResult, the last sceMcSync result
    void ClearFiles(); // clears the file list
    int GetFreeSpace(int device); // descriptive name
    bool CardChanged(int device); // the device's Changed flag
    void GetStatus(int device, unsigned short* text); // the status line for a device
    void GetFileSlotName(int slot, char* name); // copies a slot's file name

    // Descriptive names (no PSP or prototype names) except UnMount's.
    /* 0x0004 */ int State;
    /* 0x0008 */ int TitleLineFeed; // the icon.sys LineFeed (the title's line break), when above 0
    /* 0x000C */ int Device; // the current device
    /* 0x0010 */ int InfoDevice; // the device CheckDevice asked about; the info result goes to its Devices entry
    /* 0x0014 */ int MaxFiles;
    /* 0x0018 */ int mFileDescriptor; // the open file (libmc), -1 for none
    /* 0x001C */ int DeleteSlot;
    /* 0x0020 */ int TransferSize;
    /* 0x0024 */ int SaveDataSize;
    /* 0x0028 */ int FileSlot; // the Files entry being worked on
    /* 0x002C */ char* TransferData;
    /* 0x0030 */ void* LoadBuffer; // the data of mIconFileHandle's file; the destructor frees it (MEM_free)
    /* 0x0034 */ int LoadSize;
    /* 0x0038 */ int mIconFileHandle; // an ASYNCFILE load, -1 for none
    /* 0x003C */ int Unknown003C;
    /* 0x0040 */ int InfoPending; // non-zero while a card info request is running
    /* 0x0044 */ int ReadFailed;
    /* 0x0048 */ int WriteFailed;
    /* 0x004C */ int Unknown004C;
    /* 0x0050 */ int mNumDirTable; // the DirEntries to look through
    /* 0x0054 */ int NumDirFound; // the entries the last directory read found (libmc sync result)
    /* 0x0058 */ char TitleString[0x21];
    /* 0x0079 */ char IconPath[0x40]; // the path of the icon file being read or written
    /* 0x00B9 */ char FileName[0x40];
    /* 0x00F9 */ char FilePath[0x40];
    /* 0x0139 */ char DirName[0x40];
    /* 0x0179 */ char Unknown0179[0x3];
    /* 0x017C */ tMemCardDevice Devices[2];
    /* 0x01A4 */ tMemCardFile Files[6];
    /* 0x0474 */ char Unknown0474[0xC];
    /* 0x0480 */ char Unknown0480[0x10]; // a libmc directory entry, filled by sceMcGetDir
    /* 0x0490 */ int FileSize;           // its FileSizeByte
    /* 0x0494 */ char Unknown0494[0x2C];
    /* 0x04C0 */ sceMcTblGetDir DirEntries[0x40];
    /* 0x14C0 */ char mSourceIconPath[0x20];
    /* 0x14E0 */ int OpenMode; // the libmc open mode
    /* 0x14E4 */ int SeekOffset;
    /* 0x14E8 */ int SeekOrigin;
    /* 0x14EC */ char Unknown14EC[0x14]; // size 0x1500 (CreateInstance allocates that much)
};

// Inline bodies (their out-of-line copies are in inline/bxps2memcard_2D37D8).
inline int cPS2MemCard::GetDevice()
{
    return Device;
}

inline bool cPS2MemCard::IsInvalid()
{
    return IsInvalid(Device);
}

inline bool cPS2MemCard::IsAvailable()
{
    return IsAvailable(Device);
}

inline bool cPS2MemCard::IsUsable(int device)
{
    bool usable = false;
    if (!IsInvalid(device) && !IsDamaged(device) && IsFormatted(device)) {
        usable = IsAvailable(device) != 0;
    }
    return usable;
}

inline bool cPS2MemCard::IsFormatted()
{
    return IsFormatted(Device);
}

inline bool cPS2MemCard::IsWrongDevice()
{
    return false;
}

inline bool cPS2MemCard::IsWrongDevice(int device)
{
    return false;
}

inline bool cPS2MemCard::CardChanged()
{
    return CardChanged(Device); // descriptive name
}

inline void cPS2MemCard::GetStatus(unsigned short* text)
{
    GetStatus(Device, text); // descriptive name
}

inline int cPS2MemCard::GetMaxFiles()
{
    return MaxFiles;
}

inline int cPS2MemCard::GetMaxDevices()
{
    return 2;
}

inline void cPS2MemCard::GetDeviceNameRaw(int device, unsigned short* name, int size)
{
    GetDeviceName(device, name, size);
}

inline bool cPS2MemCard::HasCustomDeviceName()
{
    return false;
}

inline int cPS2MemCard::GetLastError()
{
    return GetResult(Device); // descriptive name
}

inline int cPS2MemCard::GetState()
{
    return State;
}

inline void cPS2MemCard::UnMount()
{
}

inline int cPS2MemCard::GetUnknown0054()
{
    return NumDirFound;
}

inline int cPS2MemCard::GetLastSyncResult()
{
    return gLastMcSyncResult;
}

#endif /* UTIL_BXPS2MEMCARD_H */
