#include "common.h"
#include "bx/memman.h"
#include "network/gamecomm.h"
#include "online/voipman.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "dirtysock.h"
#include "bx/bxlist.h"

INCLUDE_ASM("online/voipman", createVoipMan__Fv);
#ifdef SKIP_ASM
void createVoipMan()
{
    VoipMan = new ("cVoipMan", 0x20000000, 0) cVoipMan;
}
#endif

INCLUDE_ASM("online/voipman", destroyVoipMan__Fv);
#ifdef SKIP_ASM
void destroyVoipMan()
{
    if (VoipMan) {
        delete VoipMan;
        VoipMan = 0;
    }
}
#endif

INCLUDE_ASM("online/voipman", __8cVoipMan);
#ifdef SKIP_ASM
cVoipMan::cVoipMan()
{
    Unknown0 = 0;
    Unknown4 = 0;
}
#endif

INCLUDE_ASM("online/voipman", _$_8cVoipMan);
#ifdef SKIP_ASM
cVoipMan::~cVoipMan()
{
    voipStop(this);
}
#endif

INCLUDE_RODATA("online/voipman", D_004810A0);


INCLUDE_ASM("online/voipman", voipStart__FPvUi);
#ifdef SKIP_ASM
// Connects voice chat to a peer once (DevvyDont's cVoipMan_connect, structure only): connects to the address on
// ports 6000/6000, marks it connected, applies the voice level (85 as the second value), then turns the voice off
// when the level is below 10, or on when bit 18 of the first option word is set.
void voipStart(void* voip, unsigned int address)
{
    int* words = static_cast<int*>(voip);
    if (words[0] == 0) {
        IopRpcVoipStart(address, 6000, 6000);
        int level = gVoipLevel;
        words[0] = 1;
        IopRpcVoipSetLevel(level, 85);
        if (gVoipLevel < 10) {
            voipStopSession(voip);
        } else {
            cBE::getBE()->getInterface(kInt_Option);
            if ((*reinterpret_cast<int*>(&cBEOptionInterface::mOption) >> 18) & 1) {
                voipStartSession(voip);
            }
        }
    }
}
#endif

INCLUDE_ASM("online/voipman", voipStop__FPv);
#ifdef SKIP_ASM
// The object starts with a flag that is set while there is something to shut down.
void voipStop(void* object)
{
    int* active = static_cast<int*>(object);
    if (*active) {
        IopRpcVoipStop();
        *active = 0;
    }
}
#endif

INCLUDE_ASM("online/voipman", voipStartSession__FPv);
#ifdef SKIP_ASM
// Starts the VoIP session (IopRpcVoipStartSession) when connected, not yet started and the level is at least 10.
void voipStartSession(void* voip)
{
    cVoipMan* self = static_cast<cVoipMan*>(voip);
    if (self->Unknown0 != 0 && self->Unknown4 == 0 && gVoipLevel >= 10) {
        IopRpcVoipStartSession();
        self->Unknown4 = 1;
    }
}
#endif

INCLUDE_ASM("online/voipman", voipStopSession__FPv);
#ifdef SKIP_ASM
// Turns the voice off when a session exists and the voice is on (+0x4), and clears the voice-on word.
void voipStopSession(void* voip)
{
    int* words = static_cast<int*>(voip);
    if (words[0] != 0 && words[1] != 0) {
        IopRpcVoipStopSession();
        words[1] = 0;
    }
}
#endif

void voipStartSession(void*);
void voipStopSession(void*);

INCLUDE_ASM("online/voipman", func_00266ED0__FPv);
#ifdef SKIP_ASM
// Picks between two helpers on the word at +4 of its argument (unnamed; no caller found in C).
void func_00266ED0(void* obj)
{
    if (static_cast<int*>(obj)[1] != 0)
        voipStopSession(obj);
    else
        voipStartSession(obj);
}
#endif


INCLUDE_ASM("online/voipman", voipIsActive__FPv);
#ifdef SKIP_ASM
// Whether the VoIP session is up (IopRpcVoipIsActive), 0 without one (unnamed; unmangled so it is not one of the voipman.h functions).
int voipIsActive(void* voip)
{
    if (*static_cast<int*>(voip) != 0)
        return IopRpcVoipIsActive();
    return 0;
}
#endif

INCLUDE_ASM("online/voipman", voipGetStatus__FPv);
#ifdef SKIP_ASM
int voipGetStatus(void* voip)
{
    return IopRpcGetStatus();
}
#endif


INCLUDE_ASM("online/voipman", voipSetLevel__FPvii);
#ifdef SKIP_ASM
void voipSetLevel(void* voip, int level, int unknown)
{
    if (*static_cast<int*>(voip) != 0)
        IopRpcVoipSetLevel(level, unknown);
#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
class cVoipMan* VoipMan = 0;
#endif
    gVoipLevel = level;
}
#endif


INCLUDE_ASM("online/voipman", voipGetLevel__FPvPiT1);
#ifdef SKIP_ASM
void voipGetLevel(void* voip, int* level, int* unknown)
{
    if (*static_cast<int*>(voip) != 0)
        IopRpcVoipGetLevel(level, unknown);
}
#endif

INCLUDE_ASM("online/voipman", func_00266FC0__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_00266FC0(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("online/voipman", func_00267000);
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

INCLUDE_ASM("online/voipman", func_00267068);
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

INCLUDE_ASM("online/voipman", func_002670C8__FP5tList);
#ifdef SKIP_ASM
// Empties a list: deletes every node and leaves the head node linked to itself (the STL list clear).
void func_002670C8(tList* self)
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

INCLUDE_RODATA("online/voipman", _vt$12cGameConnMan);

INCLUDE_RODATA("online/voipman", _vt$8cConnMan);

INCLUDE_RODATA("online/voipman", D_004810C8);

INCLUDE_RODATA("online/voipman", _vt$11cChallenger);

INCLUDE_RODATA("online/voipman", _vt$Q26online14tUserInfoEvent);

INCLUDE_RODATA("online/voipman", _vt$18tSetupSettingEvent);

INCLUDE_RODATA("online/voipman", _vt$14tSetupRowEvent);

INCLUDE_RODATA("online/voipman", D_00481170);

INCLUDE_RODATA("online/voipman", D_00481190);

INCLUDE_RODATA("online/voipman", D_004811B0);

INCLUDE_RODATA("online/voipman", D_004811D0);

INCLUDE_RODATA("online/voipman", D_004811F0);

INCLUDE_RODATA("online/voipman", D_00481210);

INCLUDE_RODATA("online/voipman", D_00481230);

INCLUDE_RODATA("online/voipman", D_00481250);

INCLUDE_RODATA("online/voipman", D_00481270);

INCLUDE_RODATA("online/voipman", D_00481290);

INCLUDE_RODATA("online/voipman", D_004812B0);

INCLUDE_RODATA("online/voipman", _vt$13cDSockChannel);

INCLUDE_RODATA("online/voipman", _vt$12cCommChannel);

INCLUDE_RODATA("online/voipman", D_00481370);

INCLUDE_RODATA("online/voipman", D_00481380);

INCLUDE_RODATA("online/voipman", D_00481390);

INCLUDE_RODATA("online/voipman", D_004813A0);

INCLUDE_RODATA("online/voipman", D_004813B0);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int gVoipLevel = 75;
#endif
