// The second front-end unity translation unit (the ovstate* files, fe/messagecenter, fe/hudradar...). The PSP has only
// __sti__all_in_one_fe_cpp and no July 17 name exists for a second fe unit, so this is a marked descriptive name
// (all_in_one_fe2). It holds the unit's end: deferred helpers and STL instantiations, then the static initialiser
// (named through config/static_inits.txt); the inline copies follow, then fe/all_in_one_fe2_stubs.
#include "common.h"
#include "bx/bxlist.h"
#include "confman/cfm_def.h"

INCLUDE_ASM("fe/all_in_one_fe2", func_00212680__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_00212680(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("fe/all_in_one_fe2", lexicographical_compare__H2ZPCcZPCc_X01X01X11X11_b);
#ifdef SKIP_ASM
// The SGI STL algorithm, instantiated for char ranges (its out-of-line linkonce copy; copies of it are in other units).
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

INCLUDE_ASM("fe/all_in_one_fe2", __lexicographical_compare_3way__H2ZPCcZPCc_X01X01X11X11_i);
#ifdef SKIP_ASM
// The SGI STL algorithm, instantiated for char ranges (its out-of-line linkonce copy; copies of it are in other units).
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

INCLUDE_ASM("fe/all_in_one_fe2", func_00212788__FP5tList);
#ifdef SKIP_ASM
// Empties a list: deletes every node and leaves the head node linked to itself (the STL list clear).
void func_00212788(tList* self)
{
    tListNode* node = self->Head->Next;
    while (node != self->Head) {
        tListNode* dead = node;
        node = node->Next;
        delete (void*)dead;
    }
    self->Head->Next = self->Head;
    self->Head->Prev = self->Head;
}
#endif

INCLUDE_ASM("fe/all_in_one_fe2", func_002127E8__Fii);
#ifdef SKIP_ASM
// 91.33%, same behaviour: scheduling and allocation of one 10,000-insn block; see docs/problematic_functions.md.
#include "bx/hashname.h"
#include "fe/textpictline.h"
#include "fe/radarriderinfo.h"
#include "fe/messagerecord.h"
#ifdef SKIP_ASM
#include "fe/ovstatehud.h" // the HUD layouts' type
#endif
#include "confman/cfm_sav.h"

tMessageRecord gCareerMessageRecords[256] = {
    {0, 1, 0, 3, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Mac1")},
    {1, 1, 0, 3, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Mac2")},
    {2, 1, 0, 3, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Mac3")},
    {3, 1, 0, 5, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Grif1")},
    {4, 1, 0, 5, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Grif2")},
    {5, 1, 0, 5, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Grif3")},
    {6, 2, 0, 7, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Nate1")},
    {7, 2, 0, 7, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Nate2")},
    {8, 2, 0, 7, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Nate3")},
    {9, 2, 0, 4, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Zoe1")},
    {10, 2, 0, 4, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Zoe2")},
    {11, 2, 0, 4, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Zoe3")},
    {12, 3, 0, 8, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Psy1")},
    {13, 3, 0, 8, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Psy2")},
    {14, 3, 0, 8, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Psy3")},
    {15, 3, 0, 6, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Elise1")},
    {16, 3, 0, 6, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Elise2")},
    {17, 3, 0, 6, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Elise3")},
    {18, 4, 0, 3, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Mac1")},
    {19, 4, 0, 3, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Mac2")},
    {20, 4, 0, 3, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Mac3")},
    {21, 4, 0, 5, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Grif1")},
    {22, 4, 0, 5, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Grif2")},
    {23, 4, 0, 5, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC1Grif3")},
    {24, 5, 0, 7, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Nate1")},
    {25, 5, 0, 7, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Nate2")},
    {26, 5, 0, 7, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Nate3")},
    {27, 5, 0, 4, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Zoe1")},
    {28, 5, 0, 4, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Zoe2")},
    {29, 5, 0, 4, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC2Zoe3")},
    {30, 6, 0, 8, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Psy1")},
    {31, 6, 0, 8, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Psy2")},
    {32, 6, 0, 8, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Psy3")},
    {33, 6, 0, 6, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Elise1")},
    {34, 6, 0, 6, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Elise2")},
    {35, 6, 0, 6, GetHashValue32("kT_MSGSubjectBCReminder"), GetHashValue32("kT_MSGREMBC3Elise3")},
    {36, 7, 0, 12, GetHashValue32("kT_FAQGroupProgression"), GetHashValue32("kT_FAQGroupProgression")},
    {37, 7, 0, 10, GetHashValue32("kT_FAQBEATPKGOALSQ"), GetHashValue32("kT_FAQBEATPKGOALSA")},
    {38, 7, 0, 10, GetHashValue32("kT_FAQPRIMPROGRESSQ"), GetHashValue32("kT_FAQPRIMPROGRESSA")},
    {39, 7, 0, 10, GetHashValue32("kT_FAQTROHIESQ"), GetHashValue32("kT_FAQTROHIESA")},
    {40, 7, 0, 10, GetHashValue32("kT_FAQATTRIBUTEQ"), GetHashValue32("kT_FAQATTRIBUTEA")},
    {41, 7, 0, 10, GetHashValue32("kT_FAQRIDERLVLSQ"), GetHashValue32("kT_FAQRIDERLVLSA")},
    {42, 7, 0, 10, GetHashValue32("kT_FAQCAREERHIGHQ"), GetHashValue32("kT_FAQCAREERHIGHA")},
    {43, 7, 0, 10, GetHashValue32("kT_FAQBOLTONSQ"), GetHashValue32("kT_FAQBOLTONSA")},
    {44, 7, 0, 10, GetHashValue32("kT_FAQREWARDSQ"), GetHashValue32("kT_FAQREWARDSA")},
    {45, 7, 0, 10, GetHashValue32("kT_FAQCASHQ"), GetHashValue32("kT_FAQCASHA")},
    {46, 7, 0, 10, GetHashValue32("kT_FAQBRDSELECTQ"), GetHashValue32("kT_FAQBRDSELECTA")},
    {47, 8, 0, 12, GetHashValue32("kT_FAQGroupBasics"), GetHashValue32("kT_FAQGroupBasics")},
    {48, 8, 0, 10, GetHashValue32("kT_FAQXTOJUMPQ"), GetHashValue32("kT_FAQXTOJUMPA")},
    {49, 8, 0, 10, GetHashValue32("kT_FAQPREWINDQ"), GetHashValue32("kT_FAQPREWINDA")},
    {50, 8, 0, 10, GetHashValue32("kT_FAQBOARDPRSSQ"), GetHashValue32("kT_FAQBOARDPRSSA")},
    {51, 8, 0, 10, GetHashValue32("kT_FAQRAILSLIDEQ"), GetHashValue32("kT_FAQRAILSLIDEA")},
    {52, 8, 0, 10, GetHashValue32("kT_FAQTRKADRENCASHQ"), GetHashValue32("kT_FAQTRKADRENCASHA")},
    {53, 8, 0, 10, GetHashValue32("kT_FAQTRICKSQ"), GetHashValue32("kT_FAQTRICKSA")},
    {54, 8, 0, 10, GetHashValue32("kT_FAQUBERSQ"), GetHashValue32("kT_FAQUBERSA")},
    {55, 8, 0, 10, GetHashValue32("kT_FAQHANDQ"), GetHashValue32("kT_FAQHANDA")},
    {56, 8, 0, 10, GetHashValue32("kT_FAQTRANSITIONQ"), GetHashValue32("kT_FAQTRANSITIONA")},
    {57, 8, 0, 10, GetHashValue32("kT_FAQSTALLQ"), GetHashValue32("kT_FAQSTALLA")},
    {58, 8, 0, 10, GetHashValue32("kT_FAQCOMBATQ"), GetHashValue32("kT_FAQCOMBATA")},
    {59, 8, 0, 10, GetHashValue32("kT_FAQBLOCKQ"), GetHashValue32("kT_FAQBLOCKA")},
    {60, 8, 0, 10, GetHashValue32("kT_FAQUBERGRINDSQ"), GetHashValue32("kT_FAQUBERGRINDSA")},
    {61, 8, 0, 10, GetHashValue32("kT_FAQGETTINGGATEQ"), GetHashValue32("kT_FAQGETTINGGATEA")},
    {62, 8, 0, 10, GetHashValue32("kT_FAQWIPERECOVQ"), GetHashValue32("kT_FAQWIPERECOVA")},
    {63, 8, 0, 10, GetHashValue32("kT_FAQTRICKVARQ"), GetHashValue32("kT_FAQTRICKVARA")},
    {64, 9, 0, 12, GetHashValue32("kT_FAQGroupGameModes"), GetHashValue32("kT_FAQGroupGameModes")},
    {65, 9, 0, 10, GetHashValue32("kT_FAQRACEQ"), GetHashValue32("kT_FAQRACEA")},
    {66, 9, 0, 10, GetHashValue32("kT_FAQREESTCOMPQ"), GetHashValue32("kT_FAQREESTCOMPA")},
    {67, 9, 0, 10, GetHashValue32("kT_FAQBIGCHALLQ"), GetHashValue32("kT_FAQBIGCHALLA")},
    {68, 9, 0, 10, GetHashValue32("kT_FAQRIVALCHALLQ"), GetHashValue32("kT_FAQRIVALCHALLA")},
    {69, 9, 0, 10, GetHashValue32("kT_FAQREERDEXPQ"), GetHashValue32("kT_FAQREERDEXPA")},
    {70, 9, 0, 10, GetHashValue32("kT_FAQCOLLECTQ"), GetHashValue32("kT_FAQCOLLECTA")},
    {71, 10, 0, 12, GetHashValue32("kT_FAQGroupGettingAround"), GetHashValue32("kT_FAQGroupGettingAround")},
    {72, 10, 0, 10, GetHashValue32("kT_FAQMCOMMQ"), GetHashValue32("kT_FAQMCOMMA")},
    {73, 10, 0, 10, GetHashValue32("kT_FAQMAPQ"), GetHashValue32("kT_FAQMAPA")},
    {74, 10, 0, 10, GetHashValue32("kT_FAQMIDSTATIONQ"), GetHashValue32("kT_FAQMIDSTATIONA")},
    {75, 10, 0, 10, GetHashValue32("kT_FAQSESSIONQ"), GetHashValue32("kT_FAQSESSIONA")},
    {76, 10, 0, 10, GetHashValue32("kT_FAQWHERESAVEQ"), GetHashValue32("kT_FAQWHERESAVEA")},
    {77, 11, 0, 12, GetHashValue32("kT_FAQGroupMisc"), GetHashValue32("kT_FAQGroupMisc")},
    {78, 11, 0, 10, GetHashValue32("kT_FAQOUTBNDSQ"), GetHashValue32("kT_FAQOUTBNDSA")},
    {79, 11, 0, 10, GetHashValue32("kT_FAQRADIOBQ"), GetHashValue32("kT_FAQRADIOBA")},
    {80, 11, 0, 10, GetHashValue32("kT_FAQPTICONSXQ"), GetHashValue32("kT_FAQPTICONSXA")},
    {81, 11, 0, 10, GetHashValue32("kT_FAQRIDEPROFQ"), GetHashValue32("kT_FAQRIDEPROFA")},
    {82, 11, 0, 10, GetHashValue32("kT_FAQMYRULESQ"), GetHashValue32("kT_FAQMYRULESA")},
    {83, 11, 0, 10, GetHashValue32("kT_FAQBRAGGINGQ"), GetHashValue32("kT_FAQBRAGGINGA")},
    {84, 11, 0, 10, GetHashValue32("kT_FAQCONFIGUBERQ"), GetHashValue32("kT_FAQCONFIGUBERA")},
    {85, 12, 1, 0, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENMoby1")},
    {86, 12, 1, 0, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENMoby2")},
    {87, 12, 1, 0, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENMoby3")},
    {88, 13, 1, 1, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENKaori1")},
    {89, 13, 1, 1, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENKaori2")},
    {90, 13, 1, 1, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENKaori3")},
    {91, 14, 1, 2, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENAllegra1")},
    {92, 14, 1, 2, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENAllegra2")},
    {93, 14, 1, 2, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENAllegra3")},
    {94, 15, 1, 3, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENMac1")},
    {95, 15, 1, 3, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENMac2")},
    {96, 15, 1, 3, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENMac3")},
    {97, 16, 1, 4, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENZoe1")},
    {98, 16, 1, 4, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENZoe2")},
    {99, 16, 1, 4, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENZoe3")},
    {100, 17, 1, 5, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENGriff1")},
    {101, 17, 1, 5, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENGriff2")},
    {102, 17, 1, 5, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENGriff3")},
    {103, 18, 1, 6, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENElise1")},
    {104, 18, 1, 6, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENElise2")},
    {105, 18, 1, 6, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENElise3")},
    {106, 19, 1, 7, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENNate1")},
    {107, 19, 1, 7, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENNate2")},
    {108, 19, 1, 7, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENNate3")},
    {109, 20, 1, 8, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENPsymon1")},
    {110, 20, 1, 8, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENPsymon2")},
    {111, 20, 1, 8, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENPsymon3")},
    {112, 21, 1, 9, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENViggo1")},
    {113, 21, 1, 9, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENViggo2")},
    {114, 21, 1, 9, GetHashValue32("kT_OVRCMNAggression"), GetHashValue32("kT_MSGENViggo3")},
    {115, 22, 1, 3, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS1Mac")},
    {116, 22, 1, 3, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN1Mac")},
    {117, 22, 1, 5, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS1Griff")},
    {118, 22, 1, 5, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN1Griff")},
    {119, 23, 1, 7, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS2Nate")},
    {120, 23, 1, 7, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN2Nate")},
    {121, 23, 1, 4, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS2Zoe")},
    {122, 23, 1, 4, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN2Zoe")},
    {123, 24, 1, 8, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS3Psy")},
    {124, 24, 1, 8, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN3Psy")},
    {125, 24, 1, 6, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS3Elise")},
    {126, 24, 1, 6, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN3Elise")},
    {127, 25, 1, 3, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS1Mac")},
    {128, 25, 1, 3, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN1Mac")},
    {129, 25, 1, 5, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS1Griff")},
    {130, 25, 1, 5, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN1Griff")},
    {131, 26, 1, 7, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS2Nate")},
    {132, 26, 1, 7, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN2Nate")},
    {133, 26, 1, 4, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS2Zoe")},
    {134, 26, 1, 4, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN2Zoe")},
    {135, 27, 1, 8, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS3Psy")},
    {136, 27, 1, 8, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN3Psy")},
    {137, 27, 1, 6, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCLOSS3Elise")},
    {138, 27, 1, 6, GetHashValue32("kT_CMNBackCountry"), GetHashValue32("kT_MSGBCWIN3Elise")},
    {139, 28, 1, 4, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Zoe2")},
    {140, 28, 1, 4, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Zoe1")},
    {141, 28, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Vig2")},
    {142, 28, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Vig1")},
    {143, 28, 1, 8, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Psy2")},
    {144, 28, 1, 8, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Psy1")},
    {145, 28, 1, 7, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Nate2")},
    {146, 28, 1, 7, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Nate1")},
    {147, 28, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Moby2")},
    {148, 28, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Moby1")},
    {149, 28, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Kaori2")},
    {150, 28, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Kaori1")},
    {151, 28, 1, 6, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Elise2")},
    {152, 28, 1, 6, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Elise1")},
    {153, 28, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Allegra2")},
    {154, 28, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTMAC1Allegra1")},
    {155, 29, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Allegra1")},
    {156, 29, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Allegra2")},
    {157, 29, 1, 6, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Elise1")},
    {158, 29, 1, 6, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Elise2")},
    {159, 29, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Kaori1")},
    {160, 29, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Kaori2")},
    {161, 29, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Moby1")},
    {162, 29, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Moby2")},
    {163, 29, 1, 7, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Nate1")},
    {164, 29, 1, 7, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Nate2")},
    {165, 29, 1, 8, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Psy1")},
    {166, 29, 1, 8, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Psy2")},
    {167, 29, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Vig1")},
    {168, 29, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Vig2")},
    {169, 29, 1, 4, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Zoe1")},
    {170, 29, 1, 4, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTGRF1Zoe2")},
    {171, 30, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Allegra1")},
    {172, 30, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Allegra2")},
    {173, 30, 1, 6, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Elise1")},
    {174, 30, 1, 6, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Elise2")},
    {175, 30, 1, 5, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Griff1")},
    {176, 30, 1, 5, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Griff2")},
    {177, 30, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Kaori1")},
    {178, 30, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Kaori2")},
    {179, 30, 1, 3, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Mac1")},
    {180, 30, 1, 3, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Mac2")},
    {181, 30, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Moby1")},
    {182, 30, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Moby2")},
    {183, 30, 1, 8, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Psy1")},
    {184, 30, 1, 8, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Psy2")},
    {185, 30, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Vig1")},
    {186, 30, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTNATE2Vig2")},
    {187, 31, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Allegra1")},
    {188, 31, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Allegra2")},
    {189, 31, 1, 6, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Elise1")},
    {190, 31, 1, 6, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Elise2")},
    {191, 31, 1, 5, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Griff1")},
    {192, 31, 1, 5, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Griff2")},
    {193, 31, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Kaori1")},
    {194, 31, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Kaori2")},
    {195, 31, 1, 3, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Mac1")},
    {196, 31, 1, 3, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Mac2")},
    {197, 31, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Moby1")},
    {198, 31, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Moby2")},
    {199, 31, 1, 8, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Psy1")},
    {200, 31, 1, 8, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Psy2")},
    {201, 31, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Vig1")},
    {202, 31, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTZOE2Vig2")},
    {203, 32, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Allegra1")},
    {204, 32, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Allegra2")},
    {205, 32, 1, 5, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Griff1")},
    {206, 32, 1, 5, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Griff2")},
    {207, 32, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Kaori1")},
    {208, 32, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Kaori2")},
    {209, 32, 1, 3, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Mac1")},
    {210, 32, 1, 3, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Mac2")},
    {211, 32, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Moby1")},
    {212, 32, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Moby2")},
    {213, 32, 1, 7, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Nate1")},
    {214, 32, 1, 7, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Nate2")},
    {215, 32, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Vig1")},
    {216, 32, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Vig2")},
    {217, 32, 1, 4, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Zoe1")},
    {218, 32, 1, 4, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTPSY3Zoe2")},
    {219, 33, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Allegra1")},
    {220, 33, 1, 2, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Allegra2")},
    {221, 33, 1, 5, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Griff1")},
    {222, 33, 1, 5, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Griff2")},
    {223, 33, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Kaori1")},
    {224, 33, 1, 1, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Kaori2")},
    {225, 33, 1, 3, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Mac1")},
    {226, 33, 1, 3, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Mac2")},
    {227, 33, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Moby1")},
    {228, 33, 1, 0, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Moby2")},
    {229, 33, 1, 7, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Nate1")},
    {230, 33, 1, 7, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Nate2")},
    {231, 33, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Vig1")},
    {232, 33, 1, 9, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Vig2")},
    {233, 33, 1, 4, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Zoe1")},
    {234, 33, 1, 4, GetHashValue32("kT_TITLERivalChallenge"), GetHashValue32("kT_MSGABTELISE3Zoe2")},
    {235, 34, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK1RACEREP1")},
    {236, 34, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK1RACEREP2")},
    {237, 35, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK1FREEJREP1")},
    {238, 35, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK1FREEJREP2")},
    {239, 36, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK2RACEREP1")},
    {240, 36, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK2RACEREP2")},
    {241, 37, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK2FREEJREP1")},
    {242, 37, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK2FREEJREP2")},
    {243, 38, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK3RACEREP1")},
    {244, 38, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK3RACEREP2")},
    {245, 39, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK3FREEJREP1")},
    {246, 39, 0, 11, GetHashValue32("kT_MSGSubjectPeakChallenge"), GetHashValue32("kT_MSGPK3FREEJREP2")},
    {247, 52, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_OVRHELPEarnTropPassEarn")},
    {248, 53, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_OVRHELPEarnTropPassEarn")},
    {249, 54, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_OVRHELPEarnTropPassExp")},
    {250, 55, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_OVRHELPEarnTropPassExp")},
    {251, 56, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_MSGCONQUER")},
    {252, 57, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_MSGBEATPK1")},
    {253, 58, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_MSGBEATPK2")},
    {254, 59, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_MSGBEATPK3")},
    {255, 60, 1, 11, GetHashValue32("kT_OVRCMNBeatPeak"), GetHashValue32("kT_MSGCOMPLMTN")},
};

#include "animation/animsequencer.h"
static tAnimID kAnimIDInvalid(-1, -1);
#include "worldpainter/worldpainterquery.h"

tARGB kChatSelectedLineColour(1.0f, 1.0f, 1.0f, 1.0f);
tARGB cfm_def::FE_HUD_Boost_kUberGlowColourLevel1(1.0f, 1.0f, 1.0f, 1.0f);
const tARGB kUberGlowColourLevel1 = cfm_sav::FE_HUD_Boost_kUberGlowColourLevel1;
tARGB cfm_def::FE_HUD_Boost_kUberGlowColourLevel2(1.0f, 0.0f, 1.0f, 1.0f);
const tARGB kUberGlowColourLevel2 = cfm_sav::FE_HUD_Boost_kUberGlowColourLevel2;
tARGB cfm_def::FE_HUD_Boost_kUberGlowColourLevel3(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kUberGlowColourLevel3 = cfm_sav::FE_HUD_Boost_kUberGlowColourLevel3;
tARGB cfm_def::FE_HUD_Boost_kUberGlowColourLevel4(1.0f, 0.8f, 0.45f, 1.0f);
const tARGB kUberGlowColourLevel4 = cfm_sav::FE_HUD_Boost_kUberGlowColourLevel4;
tARGB cfm_def::FE_HUD_Boost_kUberPowerGlowColour(1.0f, 1.0f, 1.0f, 1.0f);
const tARGB kUberPowerGlowColour = cfm_sav::FE_HUD_Boost_kUberPowerGlowColour;
tARGB cfm_def::FE_HUD_Boost_kBoostBarLowColour(1.0f, 0.0f, 1.0f, 0.0f);
const tARGB kBoostBarLowColour = cfm_sav::FE_HUD_Boost_kBoostBarLowColour;
tARGB cfm_def::FE_HUD_Boost_kBoostBarMidColour(1.0f, 1.0f, 1.0f, 0.0f);
const tARGB kBoostBarMidColour = cfm_sav::FE_HUD_Boost_kBoostBarMidColour;
tARGB cfm_def::FE_HUD_Boost_kBoostBarHighColour(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kBoostBarHighColour = cfm_sav::FE_HUD_Boost_kBoostBarHighColour;
tARGB cfm_def::FE_HUD_Trick_kLandTrickPointColourPeak(1.0f, 0.85f, 1.0f, 0.85f);
const tARGB kLandTrickPointColourPeak = cfm_sav::FE_HUD_Trick_kLandTrickPointColourPeak;
tARGB cfm_def::FE_HUD_Trick_kLandRepeatTrickPointColourPeak(1.0f, 1.0f, 0.061f, 0.039f);
const tARGB kLandRepeatTrickPointColourPeak = cfm_sav::FE_HUD_Trick_kLandRepeatTrickPointColourPeak;
tARGB cfm_def::FE_HUD_Trick_kTrickColourLevel1(1.0f, 1.0f, 1.0f, 0.0f);
const tARGB kTrickColourLevel1 = cfm_sav::FE_HUD_Trick_kTrickColourLevel1;
tARGB cfm_def::FE_HUD_Trick_kTrickColourLevel2(1.0f, 1.0f, 0.8f, 0.0f);
const tARGB kTrickColourLevel2 = cfm_sav::FE_HUD_Trick_kTrickColourLevel2;
tARGB cfm_def::FE_HUD_Trick_kTrickColourLevel3(1.0f, 1.0f, 0.4f, 0.0f);
const tARGB kTrickColourLevel3 = cfm_sav::FE_HUD_Trick_kTrickColourLevel3;
tARGB cfm_def::FE_HUD_Trick_kTrickColourLevel4(1.0f, 1.0f, 0.2f, 0.0f);
const tARGB kTrickColourLevel4 = cfm_sav::FE_HUD_Trick_kTrickColourLevel4;
tARGB cfm_def::FE_HUD_Trick_kTrickColourLevel5(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kTrickColourLevel5 = cfm_sav::FE_HUD_Trick_kTrickColourLevel5;
tARGB cfm_def::FE_HUD_Trick_kTrickMultAnimColour(1.0f, 0.0f, 1.0f, 0.0f);
const tARGB kTrickMultAnimColour = cfm_sav::FE_HUD_Trick_kTrickMultAnimColour;
tARGB cfm_def::FE_HUD_SlopeStyle_kSSPlayerRankBoxColour(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kSSPlayerRankBoxColour = cfm_sav::FE_HUD_SlopeStyle_kSSPlayerRankBoxColour;
tARGB cfm_def::FE_HUD_Collectibles_kGetCollectibleCountChangeColour(1.0f, 0.0f, 1.0f, 1.0f);
const tARGB kGetCollectibleCountChangeColour = cfm_sav::FE_HUD_Collectibles_kGetCollectibleCountChangeColour;
tARGB cfm_def::FE_HUD_WipeoutMeter_kWipeoutRecoverFillColour(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kWipeoutRecoverFillColour = cfm_sav::FE_HUD_WipeoutMeter_kWipeoutRecoverFillColour;
tARGB cfm_def::FE_HUD_Time_kTimeExpiryWarningColour(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kTimeExpiryWarningColour = cfm_sav::FE_HUD_Time_kTimeExpiryWarningColour;
tARGB cfm_def::FE_HUD_BigRadio_kBigRadioTextHeaderColour(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kBigRadioTextHeaderColour = cfm_sav::FE_HUD_BigRadio_kBigRadioTextHeaderColour;
tARGB cfm_def::FE_HUD_BigRadio_kBigRadioTextSongColour(1.0f, 1.0f, 1.0f, 1.0f);
const tARGB kBigRadioTextSongColour = cfm_sav::FE_HUD_BigRadio_kBigRadioTextSongColour;
tARGB cfm_def::FE_HUD_BigRadio_kBigRadioTextGeneralColour(1.0f, 1.0f, 1.0f, 1.0f);
const tARGB kBigRadioTextGeneralColour = cfm_sav::FE_HUD_BigRadio_kBigRadioTextGeneralColour;
tARGB cfm_def::FE_HUD_PtChallenge_kPtChallengeSuccessColour(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kPtChallengeSuccessColour = cfm_sav::FE_HUD_PtChallenge_kPtChallengeSuccessColour;
tARGB cfm_def::FE_HUD_Bonus_kComboIncreaseAnimColour(1.0f, 0.5f, 1.0f, 0.5f);
const tARGB kComboIncreaseAnimColour = cfm_sav::FE_HUD_Bonus_kComboIncreaseAnimColour;
tARGB cfm_def::FE_HUD_Bonus_kBonusIncreaseAnimColour(1.0f, 0.5f, 1.0f, 0.5f);
const tARGB kBonusIncreaseAnimColour = cfm_sav::FE_HUD_Bonus_kBonusIncreaseAnimColour;
tARGB cfm_def::FE_HUD_Bonus_kEarnBonusConfirmAnimColour(1.0f, 0.5f, 1.0f, 0.5f);
const tARGB kEarnBonusConfirmAnimColour = cfm_sav::FE_HUD_Bonus_kEarnBonusConfirmAnimColour;
tARGB cfm_def::FE_HUD_Mail_kMailColourNormal(1.0f, 1.0f, 1.0f, 1.0f);
const tARGB kMailColourNormal = cfm_sav::FE_HUD_Mail_kMailColourNormal;
tARGB cfm_def::FE_HUD_Mail_kMailColourHilite(1.0f, 1.0f, 1.0f, 0.0f);
const tARGB kMailColourHilite = cfm_sav::FE_HUD_Mail_kMailColourHilite;
tARGB cfm_def::FE_HUD_Net_kMessageBkgdColour(0.7f, 0.0f, 0.0f, 0.0f);
const tARGB kMessageBkgdColour = cfm_sav::FE_HUD_Net_kMessageBkgdColour;
tARGB cfm_def::FE_HUD_GeneralStatus_kRiderStatusValueMsgColour(1.0f, 1.0f, 1.0f, 1.0f);
const tARGB kRiderStatusValueMsgColour = cfm_sav::FE_HUD_GeneralStatus_kRiderStatusValueMsgColour;
tARGB cfm_def::FE_HUD_Finish_kFinishResultsMsgColour(1.0f, 1.0f, 1.0f, 1.0f);
const tARGB kFinishResultsMsgColour = cfm_sav::FE_HUD_Finish_kFinishResultsMsgColour;
tARGB cfm_def::FE_HUD_Mission_kMissionStatusCompleteColour(1.0f, 0.0f, 1.0f, 0.0f);
const tARGB kMissionStatusCompleteColour = cfm_sav::FE_HUD_Mission_kMissionStatusCompleteColour;
tARGB cfm_def::FE_HUD_Mission_kMissionStatusIncompleteColour(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kMissionStatusIncompleteColour = cfm_sav::FE_HUD_Mission_kMissionStatusIncompleteColour;
tARGB cfm_def::FE_HUD_Mission_kMissionIDColour(1.0f, 1.0f, 1.0f, 1.0f);
const tARGB kMissionIDColour = cfm_sav::FE_HUD_Mission_kMissionIDColour;
tARGB cfm_def::FE_HUD_OppPointDiff_kOppPointDiffBehindColour(1.0f, 0.0f, 1.0f, 0.0f);
const tARGB kOppPointDiffBehindColour = cfm_sav::FE_HUD_OppPointDiff_kOppPointDiffBehindColour;
tARGB cfm_def::FE_HUD_OppPointDiff_kOppPointDiffJustBehindColour(1.0f, 1.0f, 1.0f, 0.0f);
const tARGB kOppPointDiffJustBehindColour = cfm_sav::FE_HUD_OppPointDiff_kOppPointDiffJustBehindColour;
tARGB cfm_def::FE_HUD_OppPointDiff_kOppPointDiffAheadColour(1.0f, 1.0f, 0.0f, 0.0f);
const tARGB kOppPointDiffAheadColour = cfm_sav::FE_HUD_OppPointDiff_kOppPointDiffAheadColour;

unsigned int kHUDTextureNames[26] = {
    GetHashValue32("ubercharbkgd"),
    GetHashValue32("knkd"),
    GetHashValue32("timeup"),
    GetHashValue32("ptstar"),
    GetHashValue32("mail_icon"),
    GetHashValue32("collectibles_icon"),
    GetHashValue32("ckpt"),
    GetHashValue32("tmbo"),
    GetHashValue32("fini"),
    GetHashValue32("cc_bg"),
    GetHashValue32("cc_25"),
    GetHashValue32("cc_50"),
    GetHashValue32("cc_75"),
    GetHashValue32("cc_100"),
    GetHashValue32("bigc"),
    GetHashValue32("bigcCIRC"),
    GetHashValue32("Wipeout Bar Cap"),
    GetHashValue32("Wipeout Bar Mid"),
    GetHashValue32("square NML"),
    GetHashValue32("square NML"),
    GetHashValue32("chyronleft"),
    GetHashValue32("chyron"),
    GetHashValue32("chyronright"),
    GetHashValue32("stylebonus"),
    GetHashValue32("monster trick"),
    GetHashValue32("Off Limits"),
};
unsigned int kBoostGaugePieceNames[5][3] = {
    {GetHashValue32("Empty Coil Top"), GetHashValue32("Empty Coil Mid Stacker"), GetHashValue32("Empty Coil Bottom")},
    {GetHashValue32("Empty Stem BG Top"), GetHashValue32("Empty Stem BG Mid Stacker"), GetHashValue32("Empty Stem BG Bottom")},
    {GetHashValue32("White Coil Top"), GetHashValue32("White Coil Mid Stacker"), GetHashValue32("White Coil Bottom")},
    {GetHashValue32("White Stem BG Top"), GetHashValue32("White Stem BG Mid Stacker"), GetHashValue32("White Stem BG Bottom")},
    {GetHashValue32("White Stem Fill Top"), GetHashValue32("White Stem Fill Mid Stacker"), GetHashValue32("White Stem Fill Bottom")},
};

tHUDPictureDB gTextPictDB[10] = {
    {GetHashValue32("x"), GetHashValue32("x NML"), 0, t2Vector(21.0f, 20.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {GetHashValue32("square"), GetHashValue32("square NML"), 0, t2Vector(21.0f, 20.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {GetHashValue32("circle"), GetHashValue32("circle NML"), 0, t2Vector(20.0f, 20.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {GetHashValue32("tri"), GetHashValue32("triangle NML"), 0, t2Vector(21.0f, 20.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {GetHashValue32("l1"), GetHashValue32("bsl1"), 0, t2Vector(28.0f, 16.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {GetHashValue32("l2"), GetHashValue32("bsl2"), 0, t2Vector(28.0f, 16.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {GetHashValue32("r1"), GetHashValue32("bsr1"), 0, t2Vector(28.0f, 16.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {GetHashValue32("r2"), GetHashValue32("bsr2"), 0, t2Vector(28.0f, 16.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {GetHashValue32("skip"), GetHashValue32("x NML"), 0, t2Vector(21.0f, 20.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
    {0, 0, 0, t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f), t2Vector(0.0f, 0.0f)},
};

t2Vector gHelpLineFontScale(0.7f, 0.7f); // font scale of the help lines
t2Vector gSkipMessageFontScale(0.7f, 0.7f); // font scale of the skip message
tARGB kTEXTCOLOR_HIGHLIGHTED_LOCKED(1.0f, 0.65f, 0.65f, 0.65f);
tARGB kTEXTCOLOR_HIGHLIGHTED(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kTEXTCOLOR_REGULAR_LOCKED(1.0f, 0.3f, 0.3f, 0.3f);
tARGB kTEXTCOLOR_REGULAR(1.0f, 0.0f, 0.0f, 0.0f);
tARGB kMAPCOLOR_HIGHLIGHTED_LOCKED(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kMAPCOLOR_HIGHLIGHTED(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kMAPCOLOR_REGULAR_LOCKED(1.0f, 0.0f, 0.0f, 0.0f);
tARGB kMAPCOLOR_REGULAR(1.0f, 0.0f, 0.0f, 0.0f);
tARGB D_004C8B68(1.0f, 1.0f, 1.0f, 1.0f);
tARGB D_004C8B78 = cfm_sav::Unknown0;
tARGB D_004C8B88(1.0f, 0.8f, 1.0f, 0.8f);
tARGB D_004C8B98 = cfm_sav::Unknown1;
tARGB D_004C8BA8(1.0f, 1.0f, 0.0f, 0.0f);
tARGB D_004C8BB8 = cfm_sav::Unknown2;

tRadarRiderInfo gRadarRiderInfo[6];
tHUDIcon gRadarIcons[11] = {
    {GetHashValue32("radarline"), 8.0f, 8.0f, 0},
    {GetHashValue32("radar1P ply"), 43.0f, 23.0f, 0},
    {GetHashValue32("radar1P encpu"), 30.0f, 18.0f, 0},
    {GetHashValue32("radar1P enply"), 24.0f, 15.0f, 0},
    {GetHashValue32("offup"), 20.0f, 12.0f, 0},
    {GetHashValue32("chkstart"), 40.0f, 8.0f, 0},
    {GetHashValue32("chkpt"), 40.0f, 8.0f, 0},
    {GetHashValue32("chkstart"), 40.0f, 8.0f, 0},
    {GetHashValue32("radar2P ply"), 17.0f, 24.0f, 0},
    {GetHashValue32("radar2P encpu"), 14.0f, 19.0f, 0},
    {GetHashValue32("radar2P enply"), 14.0f, 19.0f, 0},
};
tARGB kChatSelectedColour(1.0f, 1.0f, 1.0f, 1.0f);
#endif

INCLUDE_RODATA("fe/all_in_one_fe2", D_00471E28);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00471E38);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00471E48);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00471E58);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00471E70);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00471E80);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00471E90);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00471EA8);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$17cOVState_AUTOSAVE);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472108);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004721E0);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$20cOVState_SAVEOPTIONS);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$19cOVState_SAVEREPLAY);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004725C8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004726A0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472778);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472850);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$16cOVState_PROFILE);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472AB0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472B88);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472C60);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472D38);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472E10);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472EE8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00472FC0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473098);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473170);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473248);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$12cOVState_MAP);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004733F8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004734D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004735B0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473688);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473760);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473838);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473908);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004739D8);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$13cFEStateLodge);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473B78);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473C50);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473D28);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473E00);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473ED8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00473FB0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474088);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$13cOVStateHUD1P);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474230);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474244);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$18cOVState_ViewPopup);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$22cOVState_MESSAGECENTER);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$12cPDATemplate);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$19cOVState_SAVEPROMPT);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$15cOVState_GIVEUP);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$24cOVState_QUITCOMPETITION);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$22cOVState_QUITCHALLENGE);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$25cOVState_RESTARTCHALLENGE);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$13cOVState_QUIT);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$16cOVState_RESTART);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$15cOVState_REPLAY);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$30cOVState_BASSSP_FINAL_FINISHOV);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$18cOVTemplate_Dialog);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$18cOVTemplate_Simple);

INCLUDE_RODATA("fe/all_in_one_fe2", _vt$8cOVState);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474EE0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474EF8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474F10);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474F28);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474F40);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474F58);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474F70);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474F88);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474FA0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474FB8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474FD0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00474FE8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475000);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475018);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475030);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475048);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475060);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475078);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475090);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004750A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004750C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004750D8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004750F0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475108);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475120);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475130);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475140);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475158);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475170);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475188);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004751A0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004751B8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004751D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004751E0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004751F0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475200);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475210);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475220);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475230);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475248);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475260);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475278);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475288);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475298);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004752A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004752B8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004752D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004752E8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475300);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475318);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475330);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475348);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475358);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475368);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475378);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475388);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475398);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004753A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004753C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004753D8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004753E8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004753F8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475408);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475418);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475428);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475438);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475450);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475468);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475480);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475498);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004754B0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004754C8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004754D8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004754E8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475500);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475510);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475520);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475538);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475550);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475560);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475570);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475588);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004755A0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004755B0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004755C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004755D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004755E0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475600);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475610);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475620);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475630);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475640);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475658);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475670);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475680);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475690);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004756A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004756C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004756D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004756E0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004756F0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475700);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475710);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475720);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475730);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475740);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475750);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475760);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475770);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475780);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475790);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004757A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004757C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004757D8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004757E8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004757F8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475808);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475818);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475828);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475838);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475850);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475868);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475880);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475890);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004758A0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004758B0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004758C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004758D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004758E0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004758F0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475900);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475910);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475920);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475930);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475940);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475950);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475960);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475970);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475980);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475990);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004759A0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004759B0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004759C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004759D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004759E8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475A00);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475A10);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475A28);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475A40);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475A58);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475A70);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475A88);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475A98);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475AB0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475AC0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475AD8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475AF0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475B08);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475B20);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475B38);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475B50);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475B68);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475B80);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475B98);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475BB0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475BC8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475BE0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475BF8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475C10);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475C28);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475C40);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475C58);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475C70);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475C88);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475CA0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475CB8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475CD0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475CE8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475D00);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475D18);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475D30);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475D48);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475D60);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475D78);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475D90);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475DA8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475DC0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475DD8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475DF0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475E08);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475E20);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475E38);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475E50);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475E68);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475E80);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475E98);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475EB0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475EC8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475EE0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475EF8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475F10);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475F28);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475F40);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475F58);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475F70);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475F88);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475FA0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475FB8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475FD0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00475FE8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476000);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476018);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476030);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476048);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476060);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476078);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476090);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004760A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004760C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004760D8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004760F0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476108);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476120);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476138);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476150);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476168);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476180);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476198);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004761B0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004761C8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004761E0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004761F8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476210);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476228);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476240);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476258);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476270);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476288);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004762A0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004762B8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004762D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004762E8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476300);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476318);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476330);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476348);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476360);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476378);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476390);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004763A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004763C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004763D8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004763F0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476410);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476428);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476440);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476458);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476470);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476488);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004764A0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004764B8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004764D0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004764E8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476500);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476518);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476530);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476548);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476568);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476588);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476598);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004765A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004765B8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004765C8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004765D8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004765E8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004765F8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476610);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476620);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476630);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476640);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476650);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476660);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476670);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476680);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476690);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004766A0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004766B0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004766C8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004766E0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004766F8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476718);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476730);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476740);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476758);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476770);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476788);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004767A8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004767C0);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004767D8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004767F8);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476810);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476820);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476830);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476840);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476850);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476860);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476870);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476880);

INCLUDE_RODATA("fe/all_in_one_fe2", D_00476890);

INCLUDE_RODATA("fe/all_in_one_fe2", D_004768A0);

INCLUDE_RODATA("fe/all_in_one_fe2", gHUD1P);
#ifdef SKIP_ASM
// The HUD layouts (eHUDDef order): position, size, scale, colour (a, r, g, b), pivot and draw layer.
extern const cOVStateHUD1P::tHUDDef gHUD1P[kHUD_Num] = {
    { 270, 164, -1, -1, 0.6f, 0.6f, 1.0f, 1.0f, 1.0f, 1.0f, 1, 0, 12, 0 }, // kHUD_Bonus
    { 320, 180, -1, -1, 0.8f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 12, 0 }, // kHUD_EarnCollectible
    { 320, 80, -1, -1, 0.9f, 0.9f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 16, 0 }, // kHUD_EarnCombo
    { 582, 127, 32, 32, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // 3
    { 582, 392, 50, 242, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 13, 0 }, // 4
    { 582, 392, 8, 242, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 11, 0 }, // 5
    { 582, 392, 50, 242, 1.0f, 1.0f, 0.7f, 0.0f, 1.0f, 0.0f, 0, 1, 14, 0 }, // 6
    { 582, 392, 4, 242, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 1, 12, 0 }, // 7
    { 320, 120, 164, 64, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 15, 0 }, // kHUD_CountGo
    { 320, 120, 31, 50, 1.0f, 1.0f, 1.0f, 0.0f, 0.494f, 0.7f, 0, -1, 15, 0 }, // kHUD_Count1
    { 320, 120, 52, 50, 1.0f, 1.0f, 1.0f, 0.0f, 0.494f, 0.7f, 0, -1, 15, 0 }, // kHUD_Count2
    { 320, 120, 52, 50, 1.0f, 1.0f, 1.0f, 0.0f, 0.494f, 0.7f, 0, -1, 15, 0 }, // kHUD_Count3
    { 320, 190, 232, 28, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_Frag
    { 320, 65, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 16, 0 }, // 13
    { 320, 150, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 16, 0 }, // kHUD_BonusPotential
    { 320, 152, 61, 29, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 16, 0 }, // kHUD_BonusPotentialDesc
    { 320, 100, 40, 40, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_TrickLevel
    { 620, 20, -1, -1, 1.3f, 1.3f, 1.0f, 1.0f, 1.0f, 1.0f, 1, -1, 19, 0 }, // kHUD_TotalPts
    { 320, 100, -1, -1, 1.2f, 1.2f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 18, 0 }, // kHUD_PotentialPts
    { 320, 100, -1, -1, 1.2f, 1.2f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_LosePts0
    { 320, 480, -1, -1, 1.2f, 1.2f, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_LosePts1
    { 320, 100, -1, -1, 1.2f, 1.2f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_EarnPts
    { 320, 100, -1, -1, 1.2f, 1.2f, 1.0f, 1.0f, 0.8f, 0.0f, 0, 0, 11, 0 }, // kHUD_EarnRepPts
    { 20, 20, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 10, 0 }, // 23
    { 20, 20, -1, -1, 1.0f, 1.0f, 1.0f, 0.4f, 1.0f, 1.0f, -1, -1, 11, 0 }, // kHUD_Rank
    { 20, 460, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, 1, 16, 0 }, // kHUD_Speed
    { 320, 20, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 10, 0 }, // kHUD_Time
    { 320, 180, 240, 41, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_TimeExpired
    { 320, 110, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 17, 0 }, // kHUD_TrickMultiplier
    { 320, 450, 360, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 0.0f, 0, 1, 10, 0 }, // 29
    { 558, 90, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild0
    { 558, 90, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild0Bkgd
    { 574, 90, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild1
    { 574, 90, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild1Bkgd
    { 590, 90, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild2
    { 590, 90, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild2Bkgd
    { 606, 90, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild3
    { 606, 90, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild3Bkgd
    { 550, 68, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild4
    { 550, 68, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild4Bkgd
    { 566, 68, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild5
    { 566, 68, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild5Bkgd
    { 582, 68, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild6
    { 582, 68, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild6Bkgd
    { 598, 68, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild7
    { 598, 68, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild7Bkgd
    { 614, 68, 12, 18, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild8
    { 614, 68, 14, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild8Bkgd
    { 20, 100, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 10, 0 }, // kHUD_MissionMeter1
    { 20, 116, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 10, 0 }, // kHUD_MissionMeter2
    { 20, 132, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 10, 0 }, // kHUD_MissionMeter3
    { 320, 400, 400, -1, 0.8f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 1, 10, 0 }, // kHUD_MissionTrick
    { 60, 230, 80, 240, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 0, 10, 0 }, // 52
    { 320, 435, -1, -1, 0.8f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 10, 0 }, // kHUD_WipeOutRecoverMsg
    { 320, 448, 154, 12, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_WipeOutRecoverMeter
    { 320, 435, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 10, 0 }, // kHUD_WipeOutRecoverMeterHelp
    { 620, 20, -1, -1, 1.3f, 1.3f, 1.0f, 1.0f, 1.0f, 1.0f, 1, -1, 12, 0 }, // 56
    { 20, 20, 50, 64, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 12, 0 }, // 57
    { 320, 140, -1, -1, 1.1f, 1.1f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 16, 0 }, // kHUD_MissionSuccessText
    { 320, 140, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 16, 0 }, // 59
    { 20, 460, -1, -1, 0.8f, 0.8f, 0.5f, 0.0f, 0.0f, 0.0f, -1, 1, 19, 0 }, // kHUD_RadioBig
    { 40, 400, 50, 32, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // 61
    { 320, 450, 360, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 26, 0 }, // kHUD_Message
    { 320, 270, 360, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 0.0f, 0, 0, 27, 0 }, // kHUD_NetStatus
    { 320, 190, 244, 28, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_CheckpointText
    { 320, 190, 229, 28, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_TimeBonusText
    { 320, 190, 213, 41, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_Finish
    { 320, 380, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 0.0f, 0, 0, 27, 0 }, // kHUD_NetCountdownStart
    { 320, 400, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0, 0, 27, 0 }, // kHUD_NetCountdown
    { 20, 20, 146, 49, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 11, 0 }, // kHUD_MissionIndicator
    { 370, 164, -1, -1, 0.6f, 0.6f, 1.0f, 1.0f, 1.0f, 1.0f, -1, 0, 12, 0 }, // kHUD_TrickStyle
    { 320, 350, -1, -1, 0.8f, 0.8f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 0, 10, 0 }, // kHUD_EndOfRaceTitle
    { 320, 370, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 0, 10, 0 }, // kHUD_EndOfRaceTimer
    { 320, 460, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 10, 0 }, // kHUD_UberHelpText
    { 20, 65, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 12, 0 }, // kHUD_OppScorePointDiffTitle
    { 20, 78, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 12, 0 }, // kHUD_OppScorePointDiffValue
    { 320, 190, 132, 36, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_MonsterTrick
    { 620, 460, -1, -1, 1.2f, 1.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1, 1, 27, 0 }, // kHUD_NISSkipMessage
    { 320, 190, 114, 36, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_WrongWay
    { 583, 408, 24, 22, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_Switch
};
#endif

INCLUDE_RODATA("fe/all_in_one_fe2", gHUDSplitScreen);
#ifdef SKIP_ASM
extern const cOVStateHUD1P::tHUDDef gHUDSplitScreen[kHUD_Num] = {
    { 110, 164, -1, -1, 0.3f, 0.3f, 1.0f, 1.0f, 1.0f, 1.0f, 1, 0, 12, 0 }, // kHUD_Bonus
    { 160, 180, -1, -1, 0.5f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 12, 0 }, // kHUD_EarnCollectible
    { 160, 80, -1, -1, 0.8f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 16, 0 }, // kHUD_EarnCombo
    { 43, 117, 28, 28, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // 3
    { 43, 382, 46, 242, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 13, 0 }, // 4
    { 43, 382, 7, 242, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 11, 0 }, // 5
    { 43, 382, 46, 242, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0, 1, 14, 0 }, // 6
    { 43, 382, 4, 242, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 1, 12, 0 }, // 7
    { 320, 120, 137, 53, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 15, 0 }, // kHUD_CountGo
    { 320, 120, 26, 42, 1.0f, 1.0f, 1.0f, 0.0f, 0.494f, 0.7f, 0, -1, 15, 0 }, // kHUD_Count1
    { 320, 120, 44, 42, 1.0f, 1.0f, 1.0f, 0.0f, 0.494f, 0.7f, 0, -1, 15, 0 }, // kHUD_Count2
    { 320, 120, 44, 42, 1.0f, 1.0f, 1.0f, 0.0f, 0.494f, 0.7f, 0, -1, 15, 0 }, // kHUD_Count3
    { 160, 190, 90, 20, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_Frag
    { 160, 65, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 16, 0 }, // 13
    { 160, 150, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 16, 0 }, // kHUD_BonusPotential
    { 160, 152, 61, 29, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 16, 0 }, // kHUD_BonusPotentialDesc
    { 160, 100, 20, 30, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_TrickLevel
    { 20, 20, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 19, 0 }, // kHUD_TotalPts
    { 160, 100, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 18, 0 }, // kHUD_PotentialPts
    { 160, 100, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_LosePts0
    { 160, 480, -1, -1, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_LosePts1
    { 160, 100, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_EarnPts
    { 160, 100, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 0.8f, 0.0f, 0, 0, 11, 0 }, // kHUD_EarnRepPts
    { 20, 20, 53, 40, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 10, 0 }, // 23
    { 310, 20, -1, -1, 1.0f, 1.0f, 1.0f, 0.4f, 1.0f, 1.0f, 1, -1, 11, 0 }, // kHUD_Rank
    { 20, 460, -1, -1, 0.8f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, -1, 1, 16, 0 }, // kHUD_Speed
    { 320, 67, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 10, 0 }, // kHUD_Time
    { 160, 190, 240, 41, 0.5f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_TimeExpired
    { 160, 120, -1, -1, 0.6f, 0.8f, 1.0f, 0.0f, 1.0f, 0.0f, 0, -1, 17, 0 }, // kHUD_TrickMultiplier
    { 160, 450, 180, -1, 0.5f, 0.5f, 1.0f, 1.0f, 1.0f, 0.0f, 0, 1, 10, 0 }, // 29
    { 25, 82, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild0
    { 25, 82, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild0Bkgd
    { 37, 82, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild1
    { 37, 82, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild1Bkgd
    { 51, 82, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild2
    { 51, 82, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild2Bkgd
    { 65, 82, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild3
    { 65, 82, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild3Bkgd
    { 25, 62, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild4
    { 25, 62, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild4Bkgd
    { 37, 62, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild5
    { 37, 62, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild5Bkgd
    { 51, 62, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild6
    { 51, 62, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild6Bkgd
    { 65, 62, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild7
    { 65, 62, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild7Bkgd
    { 79, 62, 8, 14, 1.0f, 1.0f, 1.0f, 0.0f, 0.4f, 0.65098f, 0, 0, 12, 0 }, // kHUD_UberBuild8
    { 79, 62, 10, 16, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_UberBuild8Bkgd
    { 20, 90, -1, -1, 0.7f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 10, 0 }, // kHUD_MissionMeter1
    { 20, 116, -1, -1, 0.7f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 10, 0 }, // kHUD_MissionMeter2
    { 20, 132, -1, -1, 0.7f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 10, 0 }, // kHUD_MissionMeter3
    { 320, 400, 400, -1, 0.6f, 0.8f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 1, 10, 0 }, // kHUD_MissionTrick
    { 320, 440, 80, 320, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1, 1, 10, 0 }, // 52
    { 160, 435, -1, -1, 0.4f, 0.6f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 10, 0 }, // kHUD_WipeOutRecoverMsg
    { 160, 448, 120, 12, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_WipeOutRecoverMeter
    { 160, 435, -1, -1, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 10, 0 }, // kHUD_WipeOutRecoverMeterHelp
    { 20, 20, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 12, 0 }, // 56
    { 20, 20, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 12, 0 }, // 57
    { 320, 140, -1, -1, 1.1f, 1.1f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 16, 0 }, // kHUD_MissionSuccessText
    { 320, 140, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, -1, 16, 0 }, // 59
    { 320, 460, -1, -1, 0.8f, 0.8f, 0.5f, 0.0f, 0.0f, 0.0f, 0, 1, 19, 0 }, // kHUD_RadioBig
    { 265, 380, 50, 32, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // 61
    { 320, 450, 360, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 26, 0 }, // kHUD_Message
    { 320, 270, 360, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 0.0f, 0, 0, 27, 0 }, // kHUD_NetStatus
    { 160, 190, 244, 28, 0.5f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_CheckpointText
    { 160, 190, 229, 28, 0.5f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_TimeBonusText
    { 160, 190, 213, 41, 0.5f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_Finish
    { 320, 380, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 0.0f, 0, 0, 27, 0 }, // kHUD_NetCountdownStart
    { 320, 400, -1, -1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0, 0, 27, 0 }, // kHUD_NetCountdown
    { 20, 20, 146, 49, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 11, 0 }, // kHUD_MissionIndicator
    { 210, 164, -1, -1, 0.3f, 0.3f, 1.0f, 1.0f, 1.0f, 1.0f, -1, 0, 12, 0 }, // kHUD_TrickStyle
    { 320, 350, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 0, 10, 0 }, // kHUD_EndOfRaceTitle
    { 320, 370, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 0.0f, 0.0f, 0, 0, 10, 0 }, // kHUD_EndOfRaceTimer
    { 160, 460, -1, -1, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1, 10, 0 }, // kHUD_UberHelpText
    { 20, 65, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 12, 0 }, // kHUD_OppScorePointDiffTitle
    { 20, 78, -1, -1, 0.7f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, -1, -1, 12, 0 }, // kHUD_OppScorePointDiffValue
    { 160, 190, 66, 36, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_MonsterTrick
    { 620, 460, -1, -1, 1.2f, 1.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1, 1, 27, 0 }, // kHUD_NISSkipMessage
    { 160, 190, 57, 36, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 10, 0 }, // kHUD_WrongWay
    { 44, 398, 24, 22, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 0, 11, 0 }, // kHUD_Switch
};
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int kSimpleOverlayOptions[2] = {0, 0};
// The online pause menu's options while the user may not open the pause menu (PSP name; cOVState_PAUSE_ONLINE reads
// it through $gp).
extern const int gSystemInitiatedPauseMenu[2] = {1, 13}; // declared in fe/ovstatepause.h
#endif
