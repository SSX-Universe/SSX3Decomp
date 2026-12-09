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
#ifdef SKIP_ASM
// Takes a new request line playlist (one bit per song). In radio modes 1 and 3, while a song plays in game, picks a
// new song when the current one is no longer in the list (or the music is in state 301).
void cSSXAudio::func_0028C2D0(unsigned long playlist)
{
    if (Unknown6098 != playlist) {
        Unknown6098 = playlist;
        if (Unknown608C == 1 || Unknown608C == 3) {
            GetMusicSys()->func_002B4070(playlist);
            if (cAudioInterface::isInGame() && GetMusicSys()->IsSongPlaying()) {
                int state = GetMusicSys()->func_002B49E0();
                if (state != 1 && state != 2 && state != 3) {
                    if (!GetMusicSys()->func_002B4AF0() || state == 301) {
                        func_0028D488();
                        func_0028CF98(0, 0, -1, 0);
                    }
                }
            }
        }
    } else if (Unknown608C == 1 || Unknown608C == 3) {
        if (cAudioInterface::isInGame() && GetMusicSys()->IsSongPlaying()) {
            int state = GetMusicSys()->func_002B49E0();
            if (state != 1 && state != 2 && state != 3) {
                if (!GetMusicSys()->func_002B4AF0() || state == 301) {
                    func_0028D488();
                    func_0028CF98(0, 0, -1, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C430);

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C8C0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_0028C8C0(int value)
{
    Unknown6250 = value;
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_28BF78", func_0028C8C8__9cSSXAudio);
