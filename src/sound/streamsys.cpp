#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("sound/streamsys", cStreamInstance_cStreamInstance);

INCLUDE_ASM("sound/streamsys", func_002A9C00);

INCLUDE_ASM("sound/streamsys", func_002A9DD8);

INCLUDE_ASM("sound/streamsys", func_002A9DF0);

INCLUDE_ASM("sound/streamsys", func_002A9E78);

INCLUDE_ASM("sound/streamsys", Set3DPosition__15cStreamInstanceii);
#ifdef SKIP_ASM
void cStreamInstance::Set3DPosition(int azimuth, int elevation)
{
    SNDSYS_entercritical();
    SNDSTRM_setazimuth(mHandle, azimuth, elevation);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", SetBaseVolume__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::SetBaseVolume(int Vol)
{
    mBaseVol = Vol;
}
#endif

INCLUDE_ASM("sound/streamsys", SetPitch__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::SetPitch(int pitch)
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(mHandle, pitch);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", func_002A9F80);

INCLUDE_ASM("sound/streamsys", func_002AA020);

INCLUDE_ASM("sound/streamsys", func_002AA068);

INCLUDE_ASM("sound/streamsys", func_002AA0C0);

INCLUDE_ASM("sound/streamsys", func_002AA108);

INCLUDE_ASM("sound/streamsys", func_002AA150);

INCLUDE_ASM("sound/streamsys", func_002AA188);

INCLUDE_ASM("sound/streamsys", func_002AA1B8);

INCLUDE_ASM("sound/streamsys", func_002AA1E8);

INCLUDE_ASM("sound/streamsys", func_002AA210);

INCLUDE_ASM("sound/streamsys", func_002AA240);

INCLUDE_ASM("sound/streamsys", func_002AA260);

INCLUDE_ASM("sound/streamsys", func_002AA2B0);

INCLUDE_ASM("sound/streamsys", func_002AA2E8);

INCLUDE_ASM("sound/streamsys", func_002AA320);

INCLUDE_ASM("sound/streamsys", func_002AA398);

INCLUDE_ASM("sound/streamsys", Purge__15cStreamInstance);
#ifdef SKIP_ASM
void cStreamInstance::Purge()
{
    SNDSTRM_purge(mHandle);
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA428);

INCLUDE_ASM("sound/streamsys", func_002AA448);

INCLUDE_ASM("sound/streamsys", __10cStreamSysiii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cStreamSys::cStreamSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode)
{
    mNumStreams = numStreams;
    mStreamInstance = new ("StreamArray", 0, 0) cStreamInstance*[numStreams];
    for (int i = 0; i < mNumStreams; i++) {
        mStreamInstance[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", _$_10cStreamSys);

