#include "common.h"
#include "sound/crowdsys.h"
#include "sound/bankmanager.h"
#include "bx/bxutil.h"
#include "filesys.h"

INCLUDE_ASM("sound/crowdsys", __21tUnknownCrowdFileList);
#ifdef SKIP_ASM
tUnknownCrowdFileList::tUnknownCrowdFileList()
{
    mNumFiles = 0;
    for (int i = 4; i >= 0; i--)
        mFiles[i] = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", _$_21tUnknownCrowdFileList);
#ifdef SKIP_ASM
tUnknownCrowdFileList::~tUnknownCrowdFileList()
{
    func_002A4CF8();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4C28__21tUnknownCrowdFileListPCci);
#ifdef SKIP_ASM
bool tUnknownCrowdFileList::func_002A4C28(const char* name, int memFlags)
{
    // One condition with a comma: separate early returns lay out the two return paths differently.
    if (mNumFiles >= 5 || (mFiles[mNumFiles] = static_cast<char*>(FILE_loadz(name, memFlags)), !mFiles[mNumFiles]))
        return false;
    mNumFiles++;
    return true;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4CA0__21tUnknownCrowdFileList);
#ifdef SKIP_ASM
char* tUnknownCrowdFileList::func_002A4CA0()
{
    if (mNumFiles == 0)
        return 0;
    return mFiles[BXrand() % mNumFiles];
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4CF8__21tUnknownCrowdFileList);
#ifdef SKIP_ASM
void tUnknownCrowdFileList::func_002A4CF8()
{
    for (int i = 0; i < mNumFiles; i++) {
        delete[] mFiles[i];
        mFiles[i] = 0;
    }
    mNumFiles = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4D68);

INCLUDE_ASM("sound/crowdsys", _$_21tUnknownCrowdInstance);
#ifdef SKIP_ASM
tUnknownCrowdInstance::~tUnknownCrowdInstance()
{
    func_002A6848();
    func_002A6430(0.0f);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4E88__21tUnknownCrowdInstance);

INCLUDE_ASM("sound/crowdsys", func_002A5CD8__21tUnknownCrowdInstanceii);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A5CD8(int slot, int value)
{
    if (slot >= 0 && mSlots[slot].mActive)
        mSlots[slot].Unknown4 = value;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A5D08);

INCLUDE_ASM("sound/crowdsys", func_002A62F0__21tUnknownCrowdInstanceif);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A62F0(int slot, float fadeTime)
{
    if (slot >= 0 && mSlots[slot].mActive) {
        tUnknownCrowdSound* sound = mSlots[slot].mSound;
        mNumActive--;
        mSlots[slot].mActive = 0;
        mSlots[slot].mSound = 0;
        if (--sound->mRefCount == 0) {
            if (sound->mHandle >= 0)
                D_004A36F8->mBankManager->BANKMONITOR_StopHandle(sound->mHandle, fadeTime, MONITOR_BANK);
            sound->mHandle = -1;
            sound->Unknown0 = -1;
            Unknown18C = 0;
            Unknown170--;
        }
        if (mNumActive == 0) {
            if (Unknown188 > 0.25f)
                Unknown188 = 0.25f;
            if (mHandle >= 0) {
                if (fadeTime == 0.0f)
                    D_004A36F8->mBankManager->BANKMONITOR_StopHandle(mHandle, fadeTime, MONITOR_MIDI);
                mHandle = -1;
                if (mState == 2)
                    mState = 1;
            }
            Unknown178 = 0;
            Unknown000 = -1;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6430__21tUnknownCrowdInstancef);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A6430(float fadeTime)
{
    for (int i = 0; i < 15; i++) {
        if (mSlots[i].mActive)
            func_002A62F0(i, fadeTime);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A64A0__21tUnknownCrowdInstancei);

INCLUDE_ASM("sound/crowdsys", func_002A6648__21tUnknownCrowdInstancei);

INCLUDE_ASM("sound/crowdsys", func_002A67F0__21tUnknownCrowdInstance);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A67F0()
{
    if (mState == 0)
        mState = 1;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6808__21tUnknownCrowdInstance);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A6808()
{
    if (mState == 2)
        func_002A6848();
    mState = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6848__21tUnknownCrowdInstance);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A6848()
{
    if (Unknown188 > 0.25f)
        Unknown188 = 0.25f;
    mState = 0;
    if (mHandle >= 0) {
        D_004A36F8->mBankManager->BANKMONITOR_StopHandle(mHandle, 0.0f, MONITOR_MIDI);
        mHandle = -1;
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A68B0);

INCLUDE_ASM("sound/crowdsys", func_002A69A0);

INCLUDE_ASM("sound/crowdsys", func_002A6B50);

INCLUDE_ASM("sound/crowdsys", func_002A6D18__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::func_002A6D18()
{
    for (int i = 0; i < mNumInstances; i++)
        mInstances[i].func_002A4E88();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6D78);

INCLUDE_ASM("sound/crowdsys", func_002A6F38__9cSSXAudio);

INCLUDE_ASM("sound/crowdsys", func_002A7040);

INCLUDE_ASM("sound/crowdsys", func_002A72C0__9cCrowdSysiPiT2);
#ifdef SKIP_ASM
void cCrowdSys::func_002A72C0(int handle, int* instance, int* slot)
{
    *instance = handle & 0xFF;
    *slot = handle >> 8;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A72D8__9cSSXAudioif);

INCLUDE_ASM("sound/crowdsys", func_002A7340__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7340(int handle, int value)
{
    if (handle >= 0 && mInstances) {
        int instance;
        int slot;
        func_002A72C0(handle, &instance, &slot);
        mInstances[instance].func_002A5CD8(slot, value);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A73A8__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A73A8(int intensity, int instance)
{
    if (mInstances)
        mInstances[instance].func_002A64A0(intensity);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A73D8__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A73D8(int intensity, int instance)
{
    if (mInstances)
        mInstances[instance].func_002A6648(intensity);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7408__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7408(int instance)
{
    if (mInstances)
        mInstances[instance].func_002A67F0();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7438__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7438(int instance)
{
    if (mInstances)
        mInstances[instance].func_002A6808();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7468);

INCLUDE_ASM("sound/crowdsys", func_002A7678);

INCLUDE_ASM("sound/crowdsys", func_002A7718__FP9cSSXAudio);

INCLUDE_RODATA("sound/crowdsys", D_00483108);

INCLUDE_RODATA("sound/crowdsys", D_00483118);

INCLUDE_RODATA("sound/crowdsys", D_00483128);

INCLUDE_RODATA("sound/crowdsys", D_00483138);

INCLUDE_RODATA("sound/crowdsys", D_00483148);

INCLUDE_RODATA("sound/crowdsys", D_00483158);

INCLUDE_RODATA("sound/crowdsys", D_00483168);

INCLUDE_RODATA("sound/crowdsys", D_00483178);

INCLUDE_RODATA("sound/crowdsys", D_00483188);

INCLUDE_RODATA("sound/crowdsys", D_00483198);

INCLUDE_RODATA("sound/crowdsys", D_004831A8);

INCLUDE_RODATA("sound/crowdsys", D_004831B8);

INCLUDE_RODATA("sound/crowdsys", D_004831C8);

INCLUDE_RODATA("sound/crowdsys", D_004831D8);

INCLUDE_RODATA("sound/crowdsys", D_004831E8);

INCLUDE_RODATA("sound/crowdsys", D_004831F8);

INCLUDE_RODATA("sound/crowdsys", D_00483208);

INCLUDE_RODATA("sound/crowdsys", D_00483218);

INCLUDE_RODATA("sound/crowdsys", D_00483228);

INCLUDE_RODATA("sound/crowdsys", D_00483238);

INCLUDE_RODATA("sound/crowdsys", D_00483250);

INCLUDE_RODATA("sound/crowdsys", D_00483288);

INCLUDE_RODATA("sound/crowdsys", D_004832B0);

INCLUDE_RODATA("sound/crowdsys", D_004832C0);

INCLUDE_RODATA("sound/crowdsys", D_004832D8);

INCLUDE_RODATA("sound/crowdsys", D_004832E8);

INCLUDE_RODATA("sound/crowdsys", D_004832F8);

INCLUDE_RODATA("sound/crowdsys", D_00483308);

INCLUDE_RODATA("sound/crowdsys", D_00483318);

INCLUDE_RODATA("sound/crowdsys", D_00483330);

INCLUDE_RODATA("sound/crowdsys", D_00483348);

INCLUDE_RODATA("sound/crowdsys", D_00483360);

INCLUDE_RODATA("sound/crowdsys", D_00483378);

INCLUDE_RODATA("sound/crowdsys", D_00483390);

INCLUDE_RODATA("sound/crowdsys", D_004833A8);

INCLUDE_RODATA("sound/crowdsys", D_004833B8);

INCLUDE_RODATA("sound/crowdsys", D_004833E0);

INCLUDE_RODATA("sound/crowdsys", D_004833F0);

INCLUDE_RODATA("sound/crowdsys", D_00483408);

INCLUDE_RODATA("sound/crowdsys", D_00483420);

INCLUDE_RODATA("sound/crowdsys", D_00483430);

INCLUDE_RODATA("sound/crowdsys", D_00483448);

INCLUDE_RODATA("sound/crowdsys", D_00483458);

INCLUDE_RODATA("sound/crowdsys", D_00483470);

INCLUDE_RODATA("sound/crowdsys", D_00483480);

INCLUDE_RODATA("sound/crowdsys", D_00483490);

INCLUDE_RODATA("sound/crowdsys", D_004834A0);

INCLUDE_RODATA("sound/crowdsys", D_004834B0);

INCLUDE_RODATA("sound/crowdsys", D_004834C0);

INCLUDE_RODATA("sound/crowdsys", D_004834D0);

INCLUDE_RODATA("sound/crowdsys", D_004834E0);

INCLUDE_RODATA("sound/crowdsys", D_004834F0);

INCLUDE_RODATA("sound/crowdsys", D_00483500);

INCLUDE_RODATA("sound/crowdsys", D_00483510);

INCLUDE_RODATA("sound/crowdsys", D_00483520);

INCLUDE_RODATA("sound/crowdsys", D_00483530);

INCLUDE_RODATA("sound/crowdsys", D_00483540);

INCLUDE_RODATA("sound/crowdsys", D_00483550);

INCLUDE_RODATA("sound/crowdsys", D_00483560);

INCLUDE_RODATA("sound/crowdsys", D_00483588);

INCLUDE_RODATA("sound/crowdsys", D_004835A0);

INCLUDE_RODATA("sound/crowdsys", D_004835C0);

INCLUDE_RODATA("sound/crowdsys", jtbl_004835E0);

INCLUDE_RODATA("sound/crowdsys", _vt$16cPS2SoundManager);

INCLUDE_RODATA("sound/crowdsys", D_00483648);

INCLUDE_RODATA("sound/crowdsys", D_00483688);

INCLUDE_RODATA("sound/crowdsys", D_004836B8);

INCLUDE_RODATA("sound/crowdsys", D_004836D8);

INCLUDE_RODATA("sound/crowdsys", D_00483708);

INCLUDE_RODATA("sound/crowdsys", D_00483728);

INCLUDE_RODATA("sound/crowdsys", D_00483760);

INCLUDE_RODATA("sound/crowdsys", D_004837A0);

INCLUDE_RODATA("sound/crowdsys", D_004837D8);

INCLUDE_RODATA("sound/crowdsys", D_004837F8);

INCLUDE_RODATA("sound/crowdsys", D_00483818);

INCLUDE_RODATA("sound/crowdsys", D_00483838);

