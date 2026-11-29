#include "common.h"
#include "bx/memman.h"
#include "sound/ps2soundman.h"

INCLUDE_ASM("sound/ps2soundman", __16cPS2SoundManager);
#ifdef SKIP_ASM
cPS2SoundManager::cPS2SoundManager()
{
    Unknown004 = 0;
    Unknown008 = 0;
    Unknown30C = -1;
    Unknown310 = -1;
    Unknown318 = -1;
    Unknown31C = 0;
}
#endif

INCLUDE_ASM("sound/ps2soundman", func_002A8C50);

INCLUDE_ASM("sound/ps2soundman", func_002A8CB0);

INCLUDE_ASM("sound/ps2soundman", func_002A8D90);

INCLUDE_ASM("sound/ps2soundman", func_002A8F50);

INCLUDE_ASM("sound/ps2soundman", Construct__13cSoundManager);
#ifdef SKIP_ASM
cSoundManager* cSoundManager::Construct()
{
    return new ("PS2SoundManager", 0, 0) cPS2SoundManager;
}
#endif

INCLUDE_ASM("sound/ps2soundman", func_002A8FD8);

INCLUDE_ASM("sound/ps2soundman", func_002A9128);

INCLUDE_ASM("sound/ps2soundman", func_002A9250);

INCLUDE_ASM("sound/ps2soundman", func_002A9288);

INCLUDE_ASM("sound/ps2soundman", func_002A92B8);

INCLUDE_ASM("sound/ps2soundman", func_002A92F8);

