// The main code's unity translation unit (PSP __sti__all_in_one_main_cpp): the PS2 built the main/*.cpp files as one unit,
// too. This file holds what GCC emits at the end of it after the files' own functions: the deferred helpers and template
// instances (the debug-print stub, two STL compare copies, a list clear) and the unit's static initialiser (its symbol is
// named through config/static_inits.txt). The deferred inline copies follow in the inline/ units from 0x243838, then
// the initialiser's $I/$D stubs (main/all_in_one_main_stubs).
#include "common.h"
#include "bx/bxlist.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterlayer.h"

#ifdef SKIP_ASM
// This unit's own file static (as in online/lobbyman and animation/gameanimmap): a region type with every bit
// set (layer 0xFF, id 0xFFFFFF), a descriptive placeholder name (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);
#endif

#include "worldpainter/worldpainterquery.h"
#include "main/ssxapp.h"
#include "bx/bxutil.h"

INCLUDE_ASM("main/all_in_one_main", func_00242D50__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_00242D50(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("main/all_in_one_main", func_00242D90);
#ifdef SKIP_ASM
// Another linkonce copy of the STL instance lexicographical_compare__H2ZPCcZPCc_X01X01X11X11_b (named at 0x002126C0); config/copy_names.txt
// gives the compiled symbol this copy's retail name.
template <class InputIterator1, class InputIterator2>
bool lexicographical_compare(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, InputIterator2 last2)
{
    for (; first1 != last1 && first2 != last2; ++first1, ++first2) {
        if (*first1 < *first2) {
            return true;
        }
        if (*first2 < *first1) {
            return false;
        }
    }
    return first1 == last1 && first2 != last2;
}

template bool lexicographical_compare(const char* first1, const char* last1, const char* first2, const char* last2);
#endif

INCLUDE_ASM("main/all_in_one_main", func_00242DF8);
#ifdef SKIP_ASM
// Another linkonce copy of the STL instance __lexicographical_compare_3way__H2ZPCcZPCc_X01X01X11X11_i (named at 0x00212728); config/copy_names.txt
// gives the compiled symbol this copy's retail name.
template <class InputIterator1, class InputIterator2>
int __lexicographical_compare_3way(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2,
                                   InputIterator2 last2)
{
    while (first1 != last1 && first2 != last2) {
        if (*first1 < *first2)
            return -1;
        if (*first2 < *first1)
            return 1;
        first1++;
        first2++;
    }
    if (first2 == last2)
        return first1 != last1;
    return -1;
}

template int __lexicographical_compare_3way(const char* first1, const char* last1, const char* first2,
                                            const char* last2);
#endif

INCLUDE_ASM("main/all_in_one_main", func_00242E58__FP5tList);
#ifdef SKIP_ASM
// Unnamed (devvy: stlList_clear): frees every node after the sentinel, then links the sentinel to itself.
void func_00242E58(tList* list)
{
    tListNode* node = list->Head->Next;
    while (node != list->Head) {
        tListNode* next = node->Next;
        operator delete(node);
        node = next;
    }
    list->Head->Next = list->Head;
    list->Head->Prev = list->Head;
}
#endif


INCLUDE_ASM("main/all_in_one_main", func_00242EB8);
#ifdef SKIP_ASM
// The static initialiser/destroyer of the unit that defines the application object and the game-mode random
// number generator (PSP: __sti__all_in_one_main_cpp builds both, as ssxApp and GMrandom). GCC builds it from
// cfm_sav.h's colours, the region type above, worldpainterquery.h's statics and the two objects below; its
// symbol gets this name through config/static_inits.txt (scripts/rename_static_init.py).
cSSXApp ssxApp;
cRandom GMrandom;
#endif

INCLUDE_RODATA("main/all_in_one_main", _vt$19cFELoadStateInLodge);

INCLUDE_RODATA("main/all_in_one_main", _vt$12cFELoadState);

INCLUDE_RODATA("main/all_in_one_main", _vt$16cFELoadHintState);

INCLUDE_RODATA("main/all_in_one_main", _vt$21cGameLoadStateConquer);

INCLUDE_RODATA("main/all_in_one_main", _vt$22cGameLoadStateOutLodge);

INCLUDE_RODATA("main/all_in_one_main", _vt$14cGameLoadState);

#ifdef VERSION_US // vtable of the progressive-scan front-end state, which PAL removed
INCLUDE_RODATA("main/all_in_one_main", _vt$19cFEStateProgressive);
#endif

INCLUDE_RODATA("main/all_in_one_main", _vt$16cSSXStatsObjNode);

INCLUDE_RODATA("main/all_in_one_main", _vt$23cAIVisualEffectsObjNode);

INCLUDE_RODATA("main/all_in_one_main", _vt$17cMCOverlayManager);

INCLUDE_RODATA("main/all_in_one_main", _vt$15cGMPointHandler);

INCLUDE_RODATA("main/all_in_one_main", _vt$20cGMRivalPointHandler);

INCLUDE_RODATA("main/all_in_one_main", _vt$19cGMRivalTimeHandler);

INCLUDE_RODATA("main/all_in_one_main", _vt$14cGMTimeHandler);

INCLUDE_RODATA("main/all_in_one_main", _vt$18cGMFreerideHandler);

INCLUDE_RODATA("main/all_in_one_main", D_0047CE68);

INCLUDE_RODATA("main/all_in_one_main", D_0047CED0);

INCLUDE_RODATA("main/all_in_one_main", _vt$14cGMRaceHandler);

INCLUDE_RODATA("main/all_in_one_main", _vt$19cGMFreestyleHandler);

INCLUDE_RODATA("main/all_in_one_main", D_0047D008);

INCLUDE_RODATA("main/all_in_one_main", _vt$21cVisualEffectsObjNode);

INCLUDE_RODATA("main/all_in_one_main", D_0047D0E8);

INCLUDE_RODATA("main/all_in_one_main", _vt$5cGame);

INCLUDE_RODATA("main/all_in_one_main", _vt$19cGFReplayStartState);

INCLUDE_RODATA("main/all_in_one_main", _vt$14cGFPodiumState);

INCLUDE_RODATA("main/all_in_one_main", _vt$17cGFPostEventState);

INCLUDE_RODATA("main/all_in_one_main", _vt$16cGFPreEventState);

INCLUDE_RODATA("main/all_in_one_main", _vt$19cGFSectionLoadState);

INCLUDE_RODATA("main/all_in_one_main", _vt$18cGFUserSelectState);

INCLUDE_RODATA("main/all_in_one_main", _vt$23cGFSessionTeleportState);

INCLUDE_RODATA("main/all_in_one_main", _vt$16cGFNextHeatState);

INCLUDE_RODATA("main/all_in_one_main", _vt$18cGFTrackStartState);

INCLUDE_RODATA("main/all_in_one_main", _vt$14cGFRidingState);

INCLUDE_RODATA("main/all_in_one_main", _vt$12cGFGateState);

INCLUDE_RODATA("main/all_in_one_main", _vt$18cGFEventStartState);

INCLUDE_RODATA("main/all_in_one_main", _vt$21cGFTransportWaitState);

INCLUDE_RODATA("main/all_in_one_main", _vt$18cGFFinishlineState);

INCLUDE_RODATA("main/all_in_one_main", _vt$15cGFEndWaitState);

INCLUDE_RODATA("main/all_in_one_main", _vt$11cGFEndState);

INCLUDE_RODATA("main/all_in_one_main", _vt$10cGameState);

INCLUDE_RODATA("main/all_in_one_main", _vt$13cFELoadScreen);

INCLUDE_RODATA("main/all_in_one_main", _vt$15cGameLoadScreen);

INCLUDE_RODATA("main/all_in_one_main", _vt$12cStartScreen);

