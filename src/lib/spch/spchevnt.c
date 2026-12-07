#include "common.h"
#include "lib/spch/spchpriv.h"
#include <stdarg.h>

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEvent);
#ifdef SKIP_ASM

unsigned short* iSPCH_FindEvent(EventSpec* key) {
    UnkBankEntry* entry;
    unsigned short* result = 0;

    if (UnkBank_find(key, &entry)) {
        result = UnkBank_findRecord(entry->bank, key->id);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_InitEventQueue);
#ifdef SKIP_ASM

extern int D_004A4840;   /* gp+0x1750 */
extern unsigned short D_004A4844; /* gp+0x1754 */

void iSPCH_InitEventQueue(void) {
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        D_0044FFF8.counts[i] = 0;
        D_0044FFF8.a[i] = -1;
        D_0044FFF8.b[i] = -1;
    }
    D_0044FFF8.stolen = 0;
    for (i = 0; i < 16; i++) {
        D_0044FFF8.voices[i].active = 0;
        D_0044FFF8.voices[i].sub = 0;
        D_0044FFF8.voices[i].age = 0;
        D_0044FFF8.voices[i].sound = 0;
        D_0044FFF8.voices[i].slot = 0xFF;
        for (j = 19; j >= 0; j--) {
            D_0044FFF8.voices[i].data[j] = 0;
        }
    }
    D_004A4840 = 0;
    D_004A4844 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventSlot);
#ifdef SKIP_ASM

unsigned int SPCHEXT_gettick(void);
void iSPCH_ClearEvent(unsigned int index);

int iSPCH_FindEventSlot(unsigned int level, int slot, int flag) {
    int result = -1;
    int skip = -1;
    unsigned int now;
    int i;

    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].active == 0) {
            result = i;
            goto end;
        }
    }
    if (flag) {
        skip = D_0044FFF8.b[slot];
    }
    now = SPCHEXT_gettick();
    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].busy == 0) {
            unsigned int t = D_0044FFF8.voices[i].sound->timeout;
            if (t != 0 && t < now - D_0044FFF8.voices[i].age && skip != i) {
                iSPCH_ClearEvent(i);
                result = i;
                goto end;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].busy == 0) {
            unsigned int vs;
            unsigned int lv = D_0044FFF8.voices[i].sound->level;
            vs = D_0044FFF8.voices[i].slot;
            if (!(level < lv) && vs == slot && i != skip) {
                D_0044FFF8.voices[i].active = 0;
                result = i;
                D_0044FFF8.counts[vs]--;
                goto end;
            }
        }
    }
end:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_AddEvent);
#ifdef SKIP_ASM

extern int D_004A4840;            /* gp+0x1750 */
extern unsigned short D_004A4844; /* gp+0x1754 */
extern int D_004A4848;            /* gp+0x1758: re-entry guard */

int iSPCH_FindEventSlot(unsigned int level, int slot, int flag);

/* iSPCH_FindEventDatInfo in indexed form, as it was inlined here (spchpriv.h's pointer form keeps one induction pointer; retail has two). */
static __inline__ int UnkBank_find2(EventSpec* key, UnkBankEntry** out) {
    int found = 0;
    int i;

    for (i = 0; i < 8; i++) {
        if (D_0044FFB8[i].bank != 0 && D_0044FFB8[i].bank->b9 == key->b2 && D_0044FFB8[i].bank->b8 == key->b3) {
            *out = &D_0044FFB8[i];
            found = 1;
            break;
        }
    }
    return found;
}

/* iSPCH_FindEventChannel, inlined. */
static __inline__ int UnkBank_value(EventSpec* key, int* value) {
    UnkBankEntry* entry;
    int result = 0;

    if (UnkBank_find2(key, &entry)) {
        result = 1;
        *value = entry->value;
    }
    return result;
}

int iSPCH_AddEvent(int* data) {
    EventSpec key;
    VoxEvent* rec;
    int slot;
    int linked;
    int v;
    int i;
    unsigned int now;
    int ok = 0;
    int prev = -1;
    int last = -1;

    if (D_004A4848 == 0) {
        D_004A4848 = 1;
        key = *(EventSpec*)data;
        rec = iSPCH_FindEvent(&key);
        if (rec != 0) {
            VoxEvent* src;
            if (!UnkBank_value(&key, &slot)) {
                goto end;
            }
            linked = (rec->flags >> 5) & 1;
            if (linked) {
                unsigned int bb = D_0044FFF8.b[slot];
                unsigned int aa = D_0044FFF8.a[slot];
                int good = aa < 16;
                if (bb >= 16) {
                    good = 0;
                }
                if (!good) {
                    goto end;
                }
                last = bb;
                prev = aa;
                src = D_0044FFF8.voices[last].sound;
            } else {
                if (rec->priority < iSPCH_Rand(100, -1)) {
                    goto end;
                }
                src = rec;
            }
            v = iSPCH_FindEventSlot(src->level, slot, linked);
            if (v < 0) {
                if (linked) {
                    iSPCH_ClearEvent(last);
                }
                goto end;
            }
            now = SPCHEXT_gettick();
            if (now == D_004A4840) {
                D_004A4844++;
            } else {
                D_004A4844 = 0;
            }
            D_004A4840 = now;
            D_0044FFF8.voices[v].sound = rec;
            D_0044FFF8.voices[v].slot = slot;
            D_0044FFF8.voices[v].sub = D_004A4844;
            D_0044FFF8.voices[v].age = now;
            D_0044FFF8.voices[v].next = -1;
            D_0044FFF8.voices[v].busy = linked;
            if (linked) {
                D_0044FFF8.voices[prev].next = v;
            }
            for (i = 0; i < 20; i++) {
                D_0044FFF8.voices[v].data[i] = data[i];
            }
            if (!linked) {
                D_0044FFF8.counts[slot]++;
            }
            D_0044FFF8.voices[v].active = 1;
            D_0044FFF8.a[slot] = v;
            if (!linked) {
                D_0044FFF8.b[slot] = v;
            }
            ok = 1;
        }
    }
end:
    D_004A4848 = 0;
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_AddEventV);
#ifdef SKIP_ASM


void SPCH_AddEventV(int first, int count, ...) {
    int args[20];
    int* p;
    va_list ap;

    args[0] = first;
    va_start(ap, count);
    if (count > 0) {
        p = &args[1];
        do {
            count--;
            *p++ = va_arg(ap, int);
        } while (count != 0);
    }
    va_end(ap);
    iSPCH_AddEvent(args);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ChooseEventSearch);
#ifdef SKIP_ASM

extern int D_004506A0[];

typedef struct {
    int first;            /* 0x0 */
    unsigned short* rest; /* 0x4 */
} UnkVoiceArg;

typedef struct {
    char pad0[0x16];
    unsigned short level; /* 0x16 */
} UnkBankLevel;


int iSPCH_ChooseEventSearch(UnkVoiceArg* arg, int slot) {
    unsigned int now;
    int i;
    int best = -1;
    unsigned int bestAge = 0xFFFFFFFF;
    int bestLevel = 0;
    unsigned int bestSub = 0;

    now = SPCHEXT_gettick() + D_004A483C;
    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].active != 0 && D_0044FFF8.voices[i].slot == slot && D_0044FFF8.voices[i].busy == 0) {
            VoxEvent* s = D_0044FFF8.voices[i].sound;
            int timedOut = 0;
            int locked = 0;
            int listed = 1;
            unsigned int age;

            if (arg != 0) {
                int found = 0;
                unsigned int id = *(unsigned short*)s;
                int j;
                for (j = 0; j < arg->first; j++) {
                    if (arg->rest[j] == id) {
                        found = 1;
                        break;
                    }
                }
                listed = found;
            }
            age = now - D_0044FFF8.voices[i].age;
            if (s->timeout != 0 && s->timeout < age) {
                timedOut = 1;
            }
            if (D_004506A0[slot] == 1 && (s->flags & 1)) {
                EventSpec key;
                UnkBankEntry* entry;
                int r = 0;
                key = *(EventSpec*)D_0044FFF8.voices[i].data;
                if (UnkBank_find2(&key, &entry)) {
                    if (s->level < ((UnkBankLevel*)entry->bank)->level) {
                        r = 1;
                    }
                }
                locked = r;
            }
            if (timedOut) {
                iSPCH_ClearEvent(i);
            } else if (listed && !locked) {
                if (bestLevel < s->level) {
                    best = i;
                    bestAge = age;
                    bestLevel = s->level;
                    bestSub = D_0044FFF8.voices[best].sub;
                } else if (s->level == bestLevel) {
                    if (age < bestAge || (age == bestAge && bestSub < D_0044FFF8.voices[i].sub)) {
                        best = i;
                        bestAge = age;
                        bestSub = D_0044FFF8.voices[best].sub;
                    }
                }
            }
        }
    }
    return best;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ChooseEvent);
#ifdef SKIP_ASM


typedef struct {
    char pad0[6];
    unsigned char b6;      /* 0x6 */
    unsigned char lo : 4;  /* 0x7 */
    signed char hi : 4;
    char pad8[2];
    unsigned char bA;      /* 0xA: 0x10 = has data, 0x8 = skip a block */
} UnkRecordHead;

int iSPCH_ChooseEventSearch(UnkVoiceArg* arg, int index);

int iSPCH_ChooseEvent(int index) {
    UnkVoiceArg arg;
    int ok = 0;
    int r;

    arg.first = 0;
    arg.rest = 0;
    if (D_00450660[index].id != 0xFFFF) {
        UnkRecordHead* h = (UnkRecordHead*)iSPCH_FindEvent((EventSpec*)&D_00450660[index]);
        if (h != 0) {
            int found = 0;
            if ((h->bA >> 4) & 1) {
                unsigned char* p = (unsigned char*)h + (((h->b6 * 2 + 3) & 0xFFFFFFFC) + 0xC) + ((h->lo * 3 + 3) & ~3) +
                                   ((h->hi * 3 + 3) & ~3);
                found = 1;
                if ((h->bA >> 3) & 1) {
                    p += (h->b6 * 2 + 7) & 0xFFFFFFFC;
                }
                arg.first = p[0];
                arg.rest = (unsigned short*)(p + 2);
            }
            ok = found;
        }
    }
    if (ok) {
        r = iSPCH_ChooseEventSearch(&arg, index);
    } else {
        r = iSPCH_ChooseEventSearch(0, index);
    }
    if (ok && r < 0) {
        r = iSPCH_ChooseEventSearch(0, index);
    }
    return r;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_ClearEventQueue);
#ifdef SKIP_ASM

void iSPCH_InitInGame(void);

void SPCH_ClearEventQueue(void) {
    int i;

    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].active) {
            D_0044FFF8.voices[i].active = 0;
            D_0044FFF8.counts[D_0044FFF8.voices[i].slot]--;
        }
    }
    for (i = 0; i < 8; i++) {
        D_0044FFF8.b[i] = -1;
        D_0044FFF8.a[i] = -1;
        if (D_0044FFF8.counts[i] != 0) {
            D_0044FFF8.counts[i] = 0;
        }
    }
    iSPCH_InitInGame();
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ClearEvent);
#ifdef SKIP_ASM

void iSPCH_ClearEvent(unsigned int index) {
    int slot;
    int next = -1;

    if (index < 16) {
        if (D_0044FFF8.voices[index].busy == 0) {
            slot = D_0044FFF8.voices[index].slot;
            D_0044FFF8.voices[index].active = 0;
            if (index == D_0044FFF8.b[slot]) {
                D_0044FFF8.b[slot] = -1;
            }
            if (index == D_0044FFF8.a[slot]) {
                D_0044FFF8.a[slot] = -1;
            }
            next = D_0044FFF8.voices[index].next;
            while (next != -1) {
                if ((unsigned int)next >= 16) {
                    break;
                }
                if (D_0044FFF8.voices[next].busy == 0) {
                    next = -1;
                } else if (D_0044FFF8.voices[next].active != 0) {
                    if (next == D_0044FFF8.a[slot]) {
                        D_0044FFF8.a[slot] = -1;
                    }
                    D_0044FFF8.voices[next].active = 0;
                    next = D_0044FFF8.voices[next].next;
                } else {
                    next = -1;
                }
            }
            if (D_0044FFF8.voices[index].busy == 0) {
                D_0044FFF8.counts[slot]--;
            }
            if (D_0044FFF8.counts[slot] < 0) {
                D_0044FFF8.counts[slot] = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ClearOldEvents);
#ifdef SKIP_ASM

void iSPCH_ClearOldEvents(int index) {
    unsigned int slot = D_0044FFF8.voices[index].slot;
    unsigned int age = D_0044FFF8.voices[index].age;
    unsigned int sub = D_0044FFF8.voices[index].sub;
    unsigned int vage;
    unsigned int vsub;
    int i;

    D_0044FFF8.stolen = 0;
    for (i = 0; i < 16; i++) {
        if (i == index) {
            continue;
        }
        if (!D_0044FFF8.voices[i].active || D_0044FFF8.voices[i].slot != slot || D_0044FFF8.voices[i].busy != 0) {
            continue;
        }
        vage = D_0044FFF8.voices[i].age;
        vsub = D_0044FFF8.voices[i].sub;
        if (vage < age || (vage == age && vsub < sub)) {
            if (!((D_0044FFF8.voices[i].sound->flags >> 2) & 1)) {
                iSPCH_ClearEvent(i);
            }
        } else if (D_0044FFF8.voices[i].sound->priority == 100) {
            if (D_0044FFF8.voices[i].slot == slot) {
                D_0044FFF8.stolen = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_Choose);
#ifdef SKIP_ASM

typedef struct {
    char b[4];
} UnkBytes4;

int iSPCH_ChooseEvent(int index);
void iSPCH_ClearOldEvents(int index);

int SPCH_Choose(int index) {
    int result = 0;
    int done = 0;
    int voice;
    int ok;
    int chain;
    UnkBytes4 tag;
    int (*callback)(UnkBytes4*);

    if (D_0044FFF8.counts[index] != 0) {
        do {
            voice = iSPCH_ChooseEvent(index);
            if (voice < 0) {
                goto end;
            }
            ok = 1;
            tag = *(UnkBytes4*)D_0044FFF8.voices[voice].data;
            callback = (int (*)(UnkBytes4*))D_0044FF90[3];
            if (callback != 0) {
                ok = callback(&tag);
            }
            if (ok == 1) {
                done = 1;
            } else {
                iSPCH_ClearEvent(voice);
            }
        } while (!done);
        iSPCH_ClearOldEvents(voice);
        chain = voice;
        iSPCH_InitSentenceChoice();
        do {
            result = iSPCH_ChooseSingleSentence(chain);
            chain = D_0044FFF8.voices[chain].next;
        } while (chain != -1 && result != 0);
        iSPCH_ClearEvent(voice);
    }
end:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_MakeEventSpec);
#ifdef SKIP_ASM
typedef struct {
    unsigned short c;
    unsigned char b;
    unsigned char a;
} UnkPacked;

int SPCH_MakeEventSpec(int a, int b, int c) {
    UnkPacked p;

    p.a = a;
    p.b = b;
    p.c = c;
    return *(int*)&p;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_003D8028);
#ifdef SKIP_ASM

int func_003D8028(int index) {
    return D_0044FFF8.counts[index];
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_Play);
#ifdef SKIP_ASM

int SPCH_Play(int a) {
    int result = 0;

    if (D_004A484C == 0) {
        D_004A484C = 1;
        if (iSPCH_OneChosen(a) != 0 || SPCH_Choose(a) != 0) {
            result = iSPCH_PlayChosen(a);
        }
    }
    D_004A484C = 0;
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_PlayLastEvent);
#ifdef SKIP_ASM

void SPCH_PlayLastEvent(int index) {
    unsigned int a;
    unsigned int b;
    int ok;
    int valid;

    if (D_004A484C == 0) {
        D_004A484C = 1;
        a = D_0044FFF8.a[index];
        b = D_0044FFF8.b[index];
        valid = 1;
        if (a >= 16) {
            valid = 0;
        }
        if (b >= 16) {
            valid = 0;
        }
        if (valid) {
            iSPCH_InitSentenceChoice();
            ok = iSPCH_ChooseSingleSentence(b);
            iSPCH_ClearEvent(b);
            if (ok) {
                iSPCH_PlayChosen(index);
            }
        }
    }
    D_004A484C = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_SetFilter);
#ifdef SKIP_ASM
extern int D_004506A0[];

void SPCH_SetFilter(int value, int index) {
    D_004506A0[index] = value;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_ChooseSpeech);
#ifdef SKIP_ASM
extern int SPCH_Choose(int value);

int SPCH_ChooseSpeech(void) {
    return SPCH_Choose(0);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_PlaySpeech);
#ifdef SKIP_ASM

void SPCH_PlaySpeech(void) {
    if (D_004A484C == 0) {
        D_004A484C = 1;
        if (iSPCH_OneChosen(0) != 0) {
            iSPCH_PlayChosen(0);
        } else if (SPCH_Choose(0) != 0) {
            iSPCH_PlayChosen(0);
        }
    }
    D_004A484C = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventChannel);
#ifdef SKIP_ASM

int iSPCH_FindEventChannel(EventSpec* key, int* value) {
    UnkBankEntry* entry;
    int result = 0;

    if (UnkBank_find(key, &entry)) {
        result = 1;
        *value = entry->value;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_InitEventDat);
#ifdef SKIP_ASM

void iSPCH_InitEventDat(void) {
    int i;

    for (i = 0; i < 8; i++) {
        D_0044FFB8[i].bank = 0;
        D_0044FFB8[i].value = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_GetFilterLength);
#ifdef SKIP_ASM

unsigned short iSPCH_GetFilterLength(EventSpec* key) {
    UnkBankEntry* entry;
    unsigned short result = 0;

    if (UnkBank_find(key, &entry)) {
        result = entry->bank->field14;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_GetDatID);
#ifdef SKIP_ASM

int iSPCH_GetDatID(EventSpec* key, int* out) {
    UnkBankEntry* entry;
    int result = 0;

    if (UnkBank_find(key, &entry)) {
        result = 1;
        *out = entry->bank->b9;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_GetGlobalMatchParmsArray);
#ifdef SKIP_ASM

int iSPCH_GetGlobalMatchParmsArray(EventSpec* key, void** out) {
    UnkBankEntry* entry;
    int result = 0;

    if (UnkBank_find(key, &entry)) {
        result = 1;
        /* The data after the record index table, rounded up to a word. */
        *out = (char*)entry->bank + (((entry->bank->count * 2 + 3) & 0xFFFFFFFC) + 0x18);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_SearchEventDat);
#ifdef SKIP_ASM

unsigned short* iSPCH_SearchEventDat(VoxDat* b, unsigned int id) {
    return UnkBank_findRecord(b, id);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventDatInfo);
#ifdef SKIP_ASM

int iSPCH_FindEventDatInfo(EventSpec* key, UnkBankEntry** out) {
    return UnkBank_find(key, out);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_CheckLastEventIndex);
#ifdef SKIP_ASM

int iSPCH_CheckLastEventIndex(int index) {
    int ok = (unsigned int)D_0044FFF8.a[index] < 16;

    if ((unsigned int)D_0044FFF8.b[index] >= 16) {
        ok = 0;
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_InitFollowData);
#ifdef SKIP_ASM
typedef struct Func003D8530Obj {
    /* 0x0 */ int unk0;
    /* 0x4 */ int unk4;
} Func003D8530Obj;

void iSPCH_InitFollowData(Func003D8530Obj* obj) {
    obj->unk0 = 0;
    obj->unk4 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_EventInFollowGroup);
#ifdef SKIP_ASM
typedef struct {
    int count;
    unsigned short* ids;
} UnkIdList;

int iSPCH_EventInFollowGroup(unsigned short id, UnkIdList* list) {
    int found = 0;
    int i;

    for (i = 0; i < list->count; i++) {
        if (list->ids[i] == id) {
            found = 1;
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_003D8598);
#ifdef SKIP_ASM
int func_003D8598(int a) {
    int (*cb)(int) = (int (*)(int))D_0044FF9C[0];
    int result = 1;

    if (cb != 0) {
        result = cb(a);
    }
    return result;
}
#endif
