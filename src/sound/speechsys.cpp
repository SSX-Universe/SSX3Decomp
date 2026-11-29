#include "common.h"
#include "sound/speechsys.h"
#include "sound/ssxaudio.h"
#include "realmem.h"

INCLUDE_ASM("sound/speechsys", __11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::cSpeechBank()
{
    mOwnsData = 0;
    mBank = -1;
    mData = 0;
    mName[0] = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", _$_11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::~cSpeechBank()
{
    func_003D6CA0(mBank);
    if (mOwnsData)
        MEM_free(mData);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002AF960__FPCciPv);

INCLUDE_ASM("sound/speechsys", func_002AFA58__11cSpeechBanki);
#ifdef SKIP_ASM
bool cSpeechBank::func_002AFA58(int bank)
{
    return bank == mBank;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002AFA68);

INCLUDE_ASM("sound/speechsys", func_002AFB38);

INCLUDE_ASM("sound/speechsys", func_002AFC88__15cSpeechInstancei);

INCLUDE_ASM("sound/speechsys", func_002AFD10__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002AFD10(int value)
{
    if (func_003D7EC8(value))
        Unknown900 = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002AFD40);

INCLUDE_ASM("sound/speechsys", func_002B0088__15cSpeechInstanceiii);

INCLUDE_ASM("sound/speechsys", func_002B0290__15cSpeechInstance);

INCLUDE_ASM("sound/speechsys", func_002B0320__15cSpeechInstance);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B0320()
{
    D_004A37B4->mStreamSys->func_002AAE40(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0348__15cSpeechInstancePCciPv);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B0348(const char* name, int unknown, void* data)
{
    mBanks[mNumBanks] = func_002AF960(name, unknown, data);
    if (mBanks[mNumBanks]) {
        mNumBanks++;
        D_004A37B8++;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B03B8);

INCLUDE_ASM("sound/speechsys", func_002B04D8);

INCLUDE_ASM("sound/speechsys", func_002B07C0__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::func_002B07C0()
{
    return D_004A37B4->mStreamSys->func_002AB028(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B07E8__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B07E8(int value)
{
    Unknown8C4 = value;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B07F0__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B07F0(int value)
{
    Unknown8C8 = value;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B07F8);

INCLUDE_ASM("sound/speechsys", func_002B0AE8);

INCLUDE_ASM("sound/speechsys", func_002B0C78__17tUnknownSpeechSys);
#ifdef SKIP_ASM
void tUnknownSpeechSys::func_002B0C78()
{
    for (int i = 0; i < 2; i++) {
        if (mChannels[i])
            mChannels[i]->func_002AFC88(i);
    }
    func_002B1720();
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0CE0);

INCLUDE_ASM("sound/speechsys", func_002B0DA0);

INCLUDE_ASM("sound/speechsys", func_002B0E28__17tUnknownSpeechSysi);
#ifdef SKIP_ASM
int tUnknownSpeechSys::func_002B0E28(int index)
{
    if (mChannels[index])
        return mChannels[index]->func_002B0290();
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0E60);

INCLUDE_ASM("sound/speechsys", func_002B0F10__17tUnknownSpeechSysii);
#ifdef SKIP_ASM
void tUnknownSpeechSys::func_002B0F10(int index, int unknown)
{
    if (mChannels[index])
        mChannels[index]->func_002B0088(index, unknown, 0);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0F48);

INCLUDE_ASM("sound/speechsys", func_002B0FE8__17tUnknownSpeechSysii);
#ifdef SKIP_ASM
void tUnknownSpeechSys::func_002B0FE8(int index, int value)
{
    if (mChannels[index])
        mChannels[index]->func_002B07E8(value);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1020__17tUnknownSpeechSysii);
#ifdef SKIP_ASM
void tUnknownSpeechSys::func_002B1020(int index, int value)
{
    if (mChannels[index])
        mChannels[index]->func_002B07F0(value);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1058);

INCLUDE_ASM("sound/speechsys", func_002B1128);

INCLUDE_ASM("sound/speechsys", func_002B11B0__FPvi);
#ifdef SKIP_ASM
void func_002B11B0(void* speech, int index)
{
    tUnknownSpeechSys* sys = static_cast<tUnknownSpeechSys*>(speech);
    if (sys->mChannels[index])
        sys->mChannels[index]->func_002B0320();
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B11E8__17tUnknownSpeechSysi);
#ifdef SKIP_ASM
int tUnknownSpeechSys::func_002B11E8(int index)
{
    if (mChannels[index])
        return mChannels[index]->func_002B07C0();
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1220__17tUnknownSpeechSysi);
#ifdef SKIP_ASM
int tUnknownSpeechSys::func_002B1220(int index)
{
    if (mChannels[index])
        return mChannels[index]->mStream;
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1248__17tUnknownSpeechSysP16cMonitorInstance);
#ifdef SKIP_ASM
int tUnknownSpeechSys::func_002B1248(cMonitorInstance* instance)
{
    return mStreamSys->func_002AB1A0(instance);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1268);

INCLUDE_ASM("sound/speechsys", func_002B1348);

INCLUDE_ASM("sound/speechsys", func_002B1428__17tUnknownSpeechSys);
#ifdef SKIP_ASM
void tUnknownSpeechSys::func_002B1428()
{
    for (int i = 9; i >= 0; i--)
        mEntries[i].mActive = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1458__17tUnknownSpeechSysiiiifib);
#ifdef SKIP_ASM
// 59.66%: same logic; retail walks the entries with a pointer into mTimer and keeps the base in another
// register (docs/problematic_functions.md).
int tUnknownSpeechSys::func_002B1458(int channel, int id, int unknown3, int unknown4, float unknown5, int unknown6,
                                     bool refresh)
{
    int freeIndex = -1;
    for (int i = 0; i < 10; i++) {
        tUnknownSpeechEntry& entry = mEntries[i];
        if (entry.mActive) {
            if (entry.mChannel == channel && entry.Unknown0C == id) {
                if (refresh) {
                    entry.mTimer = 180;
                    return 1;
                }
                return 0;
            }
        } else if (freeIndex == -1) {
            freeIndex = i;
        }
    }
    if (freeIndex == -1) {
        return 0;
    }
    tUnknownSpeechEntry& entry = mEntries[freeIndex];
    entry.mActive = 1;
    entry.mTimer = 180;
    entry.mChannel = channel;
    entry.Unknown0C = id;
    entry.Unknown10 = unknown3;
    entry.Unknown14 = unknown4;
    entry.Unknown18 = unknown5;
    entry.Unknown1C = unknown6;
    return 1;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1520);

INCLUDE_ASM("sound/speechsys", func_002B16A0__17tUnknownSpeechSysii);
#ifdef SKIP_ASM
void tUnknownSpeechSys::func_002B16A0(int channel, int value)
{
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive && mEntries[i].mChannel == channel && mEntries[i].Unknown0C == value) {
            Unknown00C = 0;
            Unknown010 = -1;
            mChannels[channel]->Unknown8F4 = 0;
            mChannels[channel]->Unknown8CC = 0;
            mChannels[channel]->Unknown8D0 = 0;
            mEntries[i].mActive = 0;
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1720__17tUnknownSpeechSys);
#ifdef SKIP_ASM
void tUnknownSpeechSys::func_002B1720()
{
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive && --mEntries[i].mTimer <= 0)
            mEntries[i].mActive = 0;
    }
}
#endif

