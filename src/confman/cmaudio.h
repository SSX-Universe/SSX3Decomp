#ifndef CMAUDIO_H
#define CMAUDIO_H

// Tuning constants (confman, namespace cfm_sav), named from the SSX 3 GameCube build's confman headers; the
// PS2 values are the same. Only the constants the decompiled code uses are listed. They fold into each
// unit's .lit4 like plain literals.
namespace cfm_sav {
    const float Audio_Music_kMinFlightTime = 3.99949861f;
    const float Audio_SFX_kTrackBankFadeTime = 5.029984f;
    const float Audio_Speech_kBigAirMinFlightTime = 4.00025606f;
    const float Audio_Speech_kCharSpeechRadius = 29.99771309f;
    const float Audio_Speech_kDJDuckMusicLevel = 0.64999938f;
    const float Audio_Speech_kDJDuckMusicTime = 0.99990249f;
}

#endif
