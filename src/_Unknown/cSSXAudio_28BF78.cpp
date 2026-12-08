#include "common.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028BF78__9cSSXAudioi);
#ifdef SKIP_ASM
// Sets the radio mode: marks the mode's played songs and picks another song when the current one no longer fits.
void cSSXAudio::func_0028BF78(int mode)
{
    if (Unknown608C == mode) {
        return;
    }
    Unknown608C = mode;
    switch (mode) {
    case 0:
        GetMusicSys()->func_002B4070(GetMusicSys()->Unknown400);
        func_00287558(static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))
                          ->getOptions()
                          .iUseDJSpeech);
        if (cAudioInterface::isInGame() && GetMusicSys()->Unknown418) {
            int song = GetMusicSys()->func_002B49E0();
            if (song >= 101 && song <= 103) {
                func_0028D488();
                func_0028CF98(0, 0, -1, 0);
            }
        }
        break;
    case 1:
    case 3:
        GetMusicSys()->func_002B4070(Unknown6098);
        func_00287558(static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))
                          ->getOptions()
                          .iUseDJSpeech);
        if (Unknown6098 && cAudioInterface::isInGame() && GetMusicSys()->Unknown418) {
            int song = GetMusicSys()->func_002B49E0();
            if (!(song >= 1 && song <= 3)) {
                if (!GetMusicSys()->func_002B4AF0() || song == 301) {
                    func_0028D488();
                    func_0028CF98(0, 0, -1, 0);
                }
            }
        }
        break;
    case 2:
        func_00287558(false);
        if (cAudioInterface::isInGame()) {
            int song = GetMusicSys()->func_002B49E0();
            if (!(song >= 101 && song <= 103)) {
                func_0028CF98(0, 0, -1, 0);
                mInBigChallenge = 0;
                mCurBigChallengeType = 0;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C2D0__9cSSXAudioUl);

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C430);

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C8C0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_0028C8C0(int value)
{
    Unknown6250 = value;
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C8C8__9cSSXAudio);
