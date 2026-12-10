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

INCLUDE_ASM("_Unknown/func_001E12F0", initMessageCategories__Fv);
#ifdef SKIP_ASM
// 97.90%: only the store order within the runs differs; see docs/problematic_functions.md.
// Sets each message category's record count and, from those, its first record.
void initMessageCategories()
{
    // One count variable, reassigned for each run (retail reloads it into v1 per run, 6 twice).
    int n;
    kCareerMessageCategories[0].Count = 0;
    n = 6;
    kCareerMessageCategories[1].Count = n;
    kCareerMessageCategories[2].Count = n;
    kCareerMessageCategories[3].Count = n;
    kCareerMessageCategories[4].Count = n;
    kCareerMessageCategories[5].Count = n;
    kCareerMessageCategories[6].Count = n;
    n = 11;
    kCareerMessageCategories[7].Count = n;
    n = 17;
    kCareerMessageCategories[8].Count = n;
    n = 7;
    kCareerMessageCategories[9].Count = n;
    n = 6;
    kCareerMessageCategories[10].Count = n;
    n = 8;
    kCareerMessageCategories[11].Count = n;
    n = 3;
    kCareerMessageCategories[12].Count = n;
    kCareerMessageCategories[13].Count = n;
    kCareerMessageCategories[14].Count = n;
    kCareerMessageCategories[15].Count = n;
    kCareerMessageCategories[16].Count = n;
    kCareerMessageCategories[17].Count = n;
    kCareerMessageCategories[18].Count = n;
    kCareerMessageCategories[19].Count = n;
    kCareerMessageCategories[20].Count = n;
    kCareerMessageCategories[21].Count = n;
    n = 4;
    kCareerMessageCategories[22].Count = n;
    kCareerMessageCategories[23].Count = n;
    kCareerMessageCategories[24].Count = n;
    kCareerMessageCategories[25].Count = n;
    kCareerMessageCategories[26].Count = n;
    kCareerMessageCategories[27].Count = n;
    n = 16;
    kCareerMessageCategories[28].Count = n;
    kCareerMessageCategories[29].Count = n;
    kCareerMessageCategories[30].Count = n;
    kCareerMessageCategories[31].Count = n;
    kCareerMessageCategories[32].Count = n;
    kCareerMessageCategories[33].Count = n;
    n = 2;
    kCareerMessageCategories[34].Count = n;
    kCareerMessageCategories[35].Count = n;
    kCareerMessageCategories[36].Count = n;
    kCareerMessageCategories[37].Count = n;
    kCareerMessageCategories[38].Count = n;
    kCareerMessageCategories[39].Count = n;
    kCareerMessageCategories[40].Count = 0;
    kCareerMessageCategories[41].Count = 0;
    kCareerMessageCategories[42].Count = 0;
    kCareerMessageCategories[43].Count = 0;
    kCareerMessageCategories[44].Count = 0;
    kCareerMessageCategories[45].Count = 0;
    kCareerMessageCategories[46].Count = 0;
    kCareerMessageCategories[47].Count = 0;
    kCareerMessageCategories[48].Count = 0;
    kCareerMessageCategories[49].Count = 0;
    kCareerMessageCategories[50].Count = 0;
    kCareerMessageCategories[51].Count = 0;
    n = 1;
    kCareerMessageCategories[52].Count = n;
    kCareerMessageCategories[53].Count = n;
    kCareerMessageCategories[54].Count = n;
    kCareerMessageCategories[55].Count = n;
    kCareerMessageCategories[56].Count = n;
    kCareerMessageCategories[57].Count = n;
    kCareerMessageCategories[58].Count = n;
    kCareerMessageCategories[59].Count = n;
    kCareerMessageCategories[60].Count = n;
    kCareerMessageCategories[0].FirstItem = 0;
    for (int i = 1; i < 61; i++) {
        kCareerMessageCategories[i].FirstItem = kCareerMessageCategories[i - 1].FirstItem + kCareerMessageCategories[i - 1].Count;
    }
}
#endif
