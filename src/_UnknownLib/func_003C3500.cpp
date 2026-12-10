#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C3500", func_003C3500);
#ifdef SKIP_ASM
extern int D_0044DD48[]; // the reverb memory each mode takes (names unknown)

// Maps a reverb setting (0, 5, 10, 20, 30, 40, 50, 100, 110 or 120) to a mode number, then sets the SPU memory
// limit from that mode's size and fills in the reverb settings.
extern "C" void func_003C3500(unsigned int setting)
{
    if (setting < 2) {
        setting = 0;
    } else if (setting == 5) {
        setting = 1;
    } else if (setting == 10) {
        setting = 2;
    } else if (setting == 20) {
        setting = 3;
    } else if (setting == 30) {
        setting = 4;
    } else if (setting == 40) {
        setting = 5;
    } else if (setting == 50) {
        setting = 6;
    } else if (setting == 100) {
        setting = 9;
    } else if (setting == 110) {
        setting = 8;
    } else if (setting == 120) {
        setting = 7;
    }
    D_0050AD00.Unknown1A9E = (0x200000 - D_0044DD48[setting]) >> 6;
    D_0050AD00.Unknown0CB0->Unknown010 = setting;
    D_0050AD00.Unknown0CB0->Unknown011 = sndgs.fxbus2[0].Unknown04.Byte;
    D_0050AD00.Unknown0CB0->Unknown012 = sndgs.fxbus2[0].Unknown08;
}
#endif
