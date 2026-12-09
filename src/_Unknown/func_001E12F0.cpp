#include "common.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
#include "bx/bxutil.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E12F0", func_001E12F0__Fv);
#ifdef SKIP_ASM
// 97.90%: only the store order within the runs differs; see docs/problematic_functions.md.
// Sets each message category's record count and, from those, its first record.
void func_001E12F0()
{
    // One count variable, reassigned for each run (retail reloads it into v1 per run, 6 twice).
    int n;
    D_00441630[0].Count = 0;
    n = 6;
    D_00441630[1].Count = n;
    D_00441630[2].Count = n;
    D_00441630[3].Count = n;
    D_00441630[4].Count = n;
    D_00441630[5].Count = n;
    D_00441630[6].Count = n;
    n = 11;
    D_00441630[7].Count = n;
    n = 17;
    D_00441630[8].Count = n;
    n = 7;
    D_00441630[9].Count = n;
    n = 6;
    D_00441630[10].Count = n;
    n = 8;
    D_00441630[11].Count = n;
    n = 3;
    D_00441630[12].Count = n;
    D_00441630[13].Count = n;
    D_00441630[14].Count = n;
    D_00441630[15].Count = n;
    D_00441630[16].Count = n;
    D_00441630[17].Count = n;
    D_00441630[18].Count = n;
    D_00441630[19].Count = n;
    D_00441630[20].Count = n;
    D_00441630[21].Count = n;
    n = 4;
    D_00441630[22].Count = n;
    D_00441630[23].Count = n;
    D_00441630[24].Count = n;
    D_00441630[25].Count = n;
    D_00441630[26].Count = n;
    D_00441630[27].Count = n;
    n = 16;
    D_00441630[28].Count = n;
    D_00441630[29].Count = n;
    D_00441630[30].Count = n;
    D_00441630[31].Count = n;
    D_00441630[32].Count = n;
    D_00441630[33].Count = n;
    n = 2;
    D_00441630[34].Count = n;
    D_00441630[35].Count = n;
    D_00441630[36].Count = n;
    D_00441630[37].Count = n;
    D_00441630[38].Count = n;
    D_00441630[39].Count = n;
    D_00441630[40].Count = 0;
    D_00441630[41].Count = 0;
    D_00441630[42].Count = 0;
    D_00441630[43].Count = 0;
    D_00441630[44].Count = 0;
    D_00441630[45].Count = 0;
    D_00441630[46].Count = 0;
    D_00441630[47].Count = 0;
    D_00441630[48].Count = 0;
    D_00441630[49].Count = 0;
    D_00441630[50].Count = 0;
    D_00441630[51].Count = 0;
    n = 1;
    D_00441630[52].Count = n;
    D_00441630[53].Count = n;
    D_00441630[54].Count = n;
    D_00441630[55].Count = n;
    D_00441630[56].Count = n;
    D_00441630[57].Count = n;
    D_00441630[58].Count = n;
    D_00441630[59].Count = n;
    D_00441630[60].Count = n;
    D_00441630[0].FirstItem = 0;
    for (int i = 1; i < 61; i++) {
        D_00441630[i].FirstItem = D_00441630[i - 1].FirstItem + D_00441630[i - 1].Count;
    }
}
#endif
