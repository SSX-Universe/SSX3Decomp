#include "common.h"
#include "lib/spch/spchpriv.h"

INCLUDE_ASM("lib/spch/spchpick", iSPCH_MatchSample);
#ifdef SKIP_ASM

int iSPCH_GetGlobalMatchParmsArray(EventSpec* key, void** out);

int iSPCH_MatchSample(VoxSentence* r, VoxPhrase* pat, int* vals, unsigned char* bits) {
    int ok = 1;
    int n = pat->count;
    int i;

    if (n >= 5) {
        ok = 0;
    } else {
        for (i = 0; i < n; i++) {
            unsigned int id = bits[i];
            unsigned int bit;
            int v;
            unsigned int* mp;

            ok = 0;
            if (id < 32) {
                bit = 1 << id;
                v = pat->ids[i];
                mp = &pat->mask[i];
                if (bit & *mp) {
                    if (v == 0 || v == 0xFE) {
                        ok = 1;
                    } else if (v == 0xFF) {
                        unsigned int c = pat->idx[i];
                        if (c & 0x80) {
                            unsigned char* words;
                            c &= 0x7F;
                            words = (unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8) + ((r->b6 * 4 + 3) & 0xFFFFFFFC);
                            ok = 0;
                            if (bit & ((int*)words)[c]) ok = 1;
                        } else {
                            EventSpec key;
                            unsigned char* out;
                            key = *(EventSpec*)vals;
                            if (iSPCH_GetGlobalMatchParmsArray(&key, (void**)&out)) {
                                ok = 0;
                                if (id == out[c]) ok = 1;
                            }
                        }
                    } else {
                        ok = 0;
                        if (bit & *(vals + v)) ok = 1;
                    }
                }
            } else {
                break;
            }
            if (!ok) break;
        }
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SampleExists);
#ifdef SKIP_ASM


static __inline__ int UnkBitTest(unsigned char* map, int bit) {
    unsigned char mask = 1 << (bit % 8);
    return map[bit / 8] & mask;
}

int iSPCH_SampleExists(PhrasePickInfo* ref, VOXBANKHDR* s, int col) {
    int result = 1;
    int width = s->width;
    int row;

    if (width < col) {
        result = 0;
        goto end;
    }
    row = ref->row;
    if (row != -1) {
        int r = 0;
        if (row < s->limit) {
            int bit = width * row + col;
            int skip = 0;
            unsigned char* data = SLOT_DATA(s);
            unsigned char* p;
            int n;
            if (s->flags & 0x80) {
                skip = (width + 7) / 8 + 1;
            }
            p = data + skip;
            n = s->count;
            if (n) {
                p += n + 1;
            }
            r = UnkBitTest(p, bit);
        }
        result = r;
        if (!result) {
            goto end;
        }
    }
    if (s->flags & 0x80) {
        unsigned char* map = SLOT_DATA(s) + 1;
        result = UnkBitTest(map, col);
    }
end:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ChooseSamples);
#ifdef SKIP_ASM

int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* s, int sample);

/* The next five are inlined copies of functions whose out-of-line copies are at the end of the file
   (Unk_postMatchParm and Unk_postMatchParm2 are both iSPCH_PostMatchParmValue; the loop copy needs the
   rounded word offset to get retail's mask register). */
static __inline__ int Unk_hasMatchParmToPost(VoxPhrase* pat) {
    int i = 0;
    int result = 0;
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFE) {
            result = 1;
            break;
        }
    }
    return result;
}

static __inline__ int Unk_bankHasValidSamples(VoxPhrase* pat, VOXBANKHDR* s, int* masks) {
    int n = s->flags & 0xF;
    int result = 1;
    int i = 0;
    unsigned int* words = (unsigned int*)((unsigned char*)s + ((s->width * (n + 2) + 15) & 0x3FFC));

    for (; i < n; i++) {
        int id = pat->ids[i];
        if (id == 0 || id == 0xFF) {
            continue;
        }
        if (id != 0xFE) {
            if (!(words[i] & masks[id])) {
                result = 0;
                goto end;
            }
        }
    }
end:
    return result;
}

static __inline__ int Unk_addToValidPicks(SentencePickInfo* q, int value) {
    int result = 0;

    if (q->used < 200) {
        result = 1;
        q->buf[q->used] = value;
        q->used++;
    }
    return result;
}

static __inline__ void Unk_postMatchParm(VoxSentence* r, VoxPhrase* pat, unsigned char* bits) {
    int i = 0;
    unsigned int* words =
        (unsigned int*)((unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8) + ((r->b6 * 4 + 3) & 0xFFFFFFFC));
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFE) {
            unsigned int c = pat->idx[i];
            if (c & 0x80) {
                words[c & 0x7F] |= 1 << bits[i];
            }
        }
    }
}

static __inline__ void Unk_postMatchParm2(VoxSentence* r, VoxPhrase* pat, unsigned char* bits) {
    int i = 0;
    unsigned int* words =
        RECORD_WORDS(r);
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFE) {
            unsigned int c = pat->idx[i];
            if (c & 0x80) {
                words[c & 0x7F] |= 1 << bits[i];
            }
        }
    }
}

// 98.28%: same behaviour, see docs/problematic_functions.md.
int iSPCH_ChooseSamples(SentencePickInfo* q, VoxSentence* r, PhrasePickInfo* e, VoxPhrase* pat, int* data) {
    int count = 0;
    int width;
    int bestTime = 0;
    int best = -1;
    int stride;
    int hasPost = Unk_hasMatchParmToPost(pat);
    VOXBANKHDR* s = gVoxBanks[e->id];

    width = s->width;
    if (Unk_bankHasValidSamples(pat, s, data)) {
        unsigned char* rows = s->rows;
        unsigned char* p = rows + 2;
        int i;

        stride = (s->flags & 0xF) + 2;
        for (i = 0; i < width; i++) {
            if (iSPCH_MatchSample(r, pat, data, p) && iSPCH_SampleExists(e, s, i)) {
                int time = iSPCHBank_GetSampleTimeInQueue(s, i);

                if (time > 0) {
                    if (time > bestTime) {
                        bestTime = time;
                        best = i;
                    }
                } else {
                    count += Unk_addToValidPicks(q, i);
                    if (hasPost) {
                        Unk_postMatchParm(r, pat, p);
                    }
                }
            }
            p += stride;
        }
        if (count == 0 && best != -1) {
            count = Unk_addToValidPicks(q, best);
            if (hasPost) {
                // Passed straight in, not through p: that keeps retail's size and spill slots.
                Unk_postMatchParm2(r, pat, rows + best * stride + 2);
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_OrderSentences);
#ifdef SKIP_ASM

typedef struct {
    char pad0[6];
    unsigned char count;     /* 0x6 */
    char pad7[5];
    unsigned short index[1]; /* 0xC: count entries, word offsets of the weight bytes */
} UnkWeights;

typedef struct {
    unsigned char weight : 5; /* scaled by gWeightScale[range] */
    unsigned char range : 3;
} UnkWeight;

static __inline__ int UnkWeight_get(UnkWeight* e) {
    return e->weight * gWeightScale[e->range];
}

#define WEIGHT(e) UnkWeight_get(e)

void iSPCH_OrderSentences(UnkWeights* w, unsigned char* out) {
    int weights[100];
    int n = w->count;
    int total = 0;
    int k;
    int i;
    int r;
    int* p;
    unsigned short* idx;
    UnkWeight* e;

    if (n != 0) {
        p = weights;
        idx = w->index;
        i = n;
        do {
            e = (UnkWeight*)((char*)w + *idx * 4);
            *p = WEIGHT(e);
            p++;
            total += WEIGHT(e);
            idx++;
        } while (--i != 0);
    }
    for (k = 0; total > 0; k++) {
        r = iSPCH_Rand(total, -1);
        for (i = 0; i < n; i++) {
            r -= weights[i];
            if (r < 0) {
                break;
            }
        }
        out[k] = i;
        total -= weights[i];
        weights[i] = 0;
    }
    for (i = 0; i < n; i++) {
        e = (UnkWeight*)((char*)w + w->index[i] * 4);
        if (WEIGHT(e) == 0) {
            out[k] = i;
            k++;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_TestMatchParms);

#ifdef SKIP_ASM





// Checks a sentence's chosen samples against its shared variables (k clears the variable words); 1 when they agree.
// A phrase needing a variable nothing has bound yet waits for the next pass.
int iSPCH_TestMatchParms(SentencePickInfo* q, VoxSentence* r) {
    UnkSpan span;
    int ok = 1;
    int i;
    int k;
    int j;
    int n;
    int again;
    int cnt;
    unsigned int* words;
    VoxPhrase* p;
    int c;
    int m;
    unsigned char* list;

    words = RECORD_WORDS(r);
    for (k = 0; k < r->count; k++) {
        words[k] = 0;
    }
    for (i = 11; i >= 0; i--) {
        q->entries[i].flag = 0;
    }
    n = r->b4 >> 2;
    do {
        again = 1;
        i = 0;
        if (n != 0) {
            list = r->hdr;
            do {
            if (q->entries[i].flag == 0) {
                q->entries[i].flag = 1;
                p = (VoxPhrase*)((int*)r + list[i]);
                cnt = p->count;
                if (!iSPCH_GetSampleSizeData(gVoxBanks[q->entries[i].id], q->buf[q->entries[i].sel], &span)) {
                    ok = 0;
                    goto end;
                }
                for (j = 0; j < cnt; j++) {
                    c = p->idx[j];
                    if (c == 0xFF) {
                        continue;
                    }
                    if (!(c & 0x80)) {
                        continue;
                    }
                    c &= 0x7F;
                    if (p->ids[j] == 0xFF) {
                        m = words[c];
                        if (m == 0) {
                            q->entries[i].flag = 0;
                            again = 0;
                            continue;
                        }
                        if (!((m >> span.ids[j]) & 1)) {
                            ok = 0;
                            goto end;
                        }
                    } else if (p->ids[j] == 0xFE) {
                        words[c] = 1 << span.ids[j];
                    }
                }
            }
                i++;
            } while (i < n);
        }
    } while (!again);
end:
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceGetChoices);
#ifdef SKIP_ASM

int iSPCH_TestRuleBits(unsigned char value, unsigned char ignore, EventSpec* key);
int iSPCH_FindBank(unsigned short id);
int iSPCH_FindSubBank(unsigned short id, unsigned short subId);
int iSPCH_TestSubBankBounds(int index, unsigned int value);
int iSPCH_ChooseSamples(SentencePickInfo* q, VoxSentence* r, PhrasePickInfo* e, VoxPhrase* pat, int* data);

/* The record's words, as RECORD_WORDS but with the b6 words' size rounded up too. */
static __inline__ unsigned int* Unk_words(VoxSentence* r) {
    return (unsigned int*)((unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8) + ((r->b6 * 4 + 3) & 0xFFFFFFFC));
}

/* The sentence's kind (b4 & 3) against the filter mode: 1 = only mode 2, 2 = never mode 2. */
static __inline__ int Unk_modeAllows(unsigned int kind, int mode) {
    return ((kind == 1 && mode == 2) || (kind == 2 && mode != 2)) ? 1 : kind == 0;
}

/* The first two fields of a PhrasePickInfo. */
typedef struct {
    short slot;
    short sub;
} UnkBankRef;

/* iSPCH_GetPhraseBank, inlined here: the out-of-line copy is at the end of the file. */
static __inline__ int Unk_getPhraseBank(EventSpec* key, int* table, UnkBankRef* out) {
    unsigned short id = key->id;
    unsigned int mode = key->b3;
    unsigned int sel = key->b2;
    int slot;
    int none = -1;

    out->sub = none;
    out->slot = none;
    switch (mode) {
    case 0:
        out->slot = iSPCH_FindBank(id);
        break;
    case 1:
        if (sel >= 20) {
            out->slot = none;
        } else {
            out->slot = iSPCH_FindSubBank(id, *(unsigned short*)&table[sel]);
        }
        break;
    case 2: {
        int* entry;
        int bank = iSPCH_FindBank(id);
        entry = (int*)(sel * 4 + (int)table);
        if (iSPCH_TestSubBankBounds(bank, *entry)) {
            out->sub = *(unsigned short*)entry;
        } else {
            bank = -1;
        }
        out->slot = bank;
        break;
    }
    }
    slot = out->slot;
    if (slot <= -1) {
        return 0;
    }
    return 1;
}

// Fills in the candidate samples of every phrase of a sentence, in up to 200 passes so a phrase can wait for a
// variable another one binds; 1 on success.
int iSPCH_SentenceGetChoices(SentencePickInfo* q, VoxSentence* r, int* data, int settings, int missed, int mode) {
    int result = 1;
    int done;
    int tries;
    int n = r->b4 >> 2;
    int i;

    tries = 200;
    if (n > 12 || !Unk_modeAllows(r->b4 & 3, mode) || !iSPCH_TestRuleBits(settings, missed, (EventSpec*)r)) {
    fail:
        result = 0;
        goto end;
    }
    {
        unsigned int* words = RECORD_WORDS(r);
        int k;

        for (k = 0; k < r->count; k++) {
            words[k] = 0;
        }
    }
    q->b60 = n;
    do {
        unsigned char* list;

        done = 1;
        tries--;
        i = 0;
        if (n != 0) {
            list = r->hdr;
            do {
            PhrasePickInfo* e = &q->entries[i];
            VoxPhrase* pat = (VoxPhrase*)((int*)r + list[i]);
            int ok = 1;
            int j;
            int total = pat->count;

            for (j = 0; j < total; j++) {
                if (pat->ids[j] == 0xFF) {
                    int idx = pat->idx[j];

                    if (idx != 0xFF && (idx & 0x80)) {
                        unsigned int* words = Unk_words(r);

                        if (words != 0) {
                            idx &= 0x7F;
                            if (words[idx] == 0) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                }
            }
            if (!ok) {
                done = 0;
            } else if (e->flag == 0) {
                int count;

                e->start = q->used;
                if (!Unk_getPhraseBank((EventSpec*)pat, data, (UnkBankRef*)e)) {
                    goto fail;
                }
                count = iSPCH_ChooseSamples(q, r, e, pat, data);
                if (count == 0) {
                    result = 0;
                    goto end;
                }
                e->count = count;
                e->flag = 1;
            }
                i++;
            } while (i < n);
        }
    } while (!done && tries > 0);
    if (tries == 0) {
        result = 0;
    }
end:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ChooseSentenceIteratively);
#ifdef SKIP_ASM



int iSPCH_TestMatchParms(SentencePickInfo* q, VoxSentence* r);

/* iSPCH_SentenceLength, inlined. */
static __inline__ int UnkQueue_percent(VoxSentence* r, SentencePickInfo* q) {
    int v;
    int total = 0;
    int i;
    int result;
    int n = r->b4 >> 2;

    for (i = 0; i < n; i++) {
        if (iSPCH_GetSampleSizeData(gVoxBanks[q->entries[i].id], q->buf[q->entries[i].sel], &v)) {
            total += v;
        }
    }
    result = 0;
    if (gDataRate != 0) {
        result = total * 100 / gDataRate;
    }
    return result;
}

/* Steps the selections to the next combination like an odometer; returns 1 when it wraps. */
static __inline__ int UnkQueue_next(VoxSentence* r, PhrasePickInfo* entries) {
    int wrapped = 0;
    int stop = 0;
    int k = (r->b4 >> 2) - 1;
    PhrasePickInfo* e = &entries[k];
    int t = e->count;
    int end = e->start + t;
    do {
        if (++e->sel < end) {
            stop = 1;
        } else {
            e->sel = e->start;
            if (--k < 0) {
                stop = 1;
                wrapped = 1;
            }
            e = &entries[k];
            t = e->count;
            end = e->start + t;
        }
    } while (!stop);
    return wrapped;
}

int iSPCH_ChooseSentenceIteratively(VoxSentence* r, SentencePickInfo* q, int limit) {
    int ok = 0;
    int done = 0;
    int i;
    int n;
    int pct;
    n = r->b4 >> 2;
    for (i = 0; i < n; i++) {
        q->entries[i].sel = q->entries[i].start;
    }
    do {
        ok = 1;
        pct = 0;
        if (limit != 0) {
            pct = UnkQueue_percent(r, q);
            if (limit < pct) ok = 0;
        }
        if (ok) {
            if (r->count != 0) {
                if (iSPCH_TestMatchParms(q, r) == 0) ok = 0;
            }
        }
        if (!ok) {
            done = UnkQueue_next(r, q->entries);
        }
    } while (!done && !ok);
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceMakeChoice);

#ifdef SKIP_ASM




int iSPCH_GetGlobalMatchParmsArray(EventSpec* key, void** out);
int iSPCH_ChooseSentenceIteratively(VoxSentence* r, SentencePickInfo* q, int limit);

int iSPCH_SentenceMakeChoice(EventSpec* key, SentencePickInfo* q, VoxSentence* r, int mode, int limit) {
    unsigned char* map;
    int result;

    if (mode == 1 || r->count != 0) {
        int n = r->b4 >> 2;
        int i;

        for (i = 0; i < n; i++) {
            unsigned char* b = &q->buf[q->entries[i].start];
            int k = q->entries[i].count;

            for (; k >= 2; k--) {
                int x = iSPCH_Rand(k, -1);
                unsigned char t = b[k - 1];
                b[k - 1] = b[x];
                b[x] = t;
            }
        }
        result = iSPCH_ChooseSentenceIteratively(r, q, mode != 2 ? limit : 0);
    } else {
        int n = r->b4 >> 2;
        int i;

        result = 1;
        for (i = 0; i < n; i++) {
            if (q->entries[i].count == 0) {
                result = 0;
                goto end;
            }
            q->entries[i].sel = q->entries[i].start + iSPCH_Rand(q->entries[i].count, q->entries[i].id);
        }
    }
    if (iSPCH_GetGlobalMatchParmsArray(key, (void**)&map)) {
        int n = r->b4 >> 2;
        int i;

        for (i = 0; i < n; i++) {
            VoxPhrase* p = (VoxPhrase*)((unsigned char*)r + r->hdr[i] * 4);
            int j;

            for (j = 0; j < p->count; j++) {
                UnkSpan span;

                if (p->ids[j] != 0xFE || (p->idx[j] & 0x80)) {
                    continue;
                }
                if (iSPCH_GetSampleSizeData(gVoxBanks[q->entries[i].id], q->buf[q->entries[i].sel], &span)) {
                    map[p->idx[j]] = span.ids[j];
                }
            }
        }
    }
end:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_MakeSampleRequests);

#ifdef SKIP_ASM



/* What the gCallbacks[0] callback gets. */
typedef struct {
    int id;      /* 0x00 */
    int pos;     /* 0x04 */
    int length;  /* 0x08 */
    EventSpec key;  /* 0x0C */
    int value;   /* 0x10: iSPCH_FindEventChannel's */
    int subId;   /* 0x14 */
    int keyVal;  /* 0x18: iSPCH_GetDatID's */
} UnkPlayInfo;

extern int gClearCycle; /* gp+0x1740 */

int iSPCH_GetDatID(EventSpec* key, int* out);
int iSPCH_FindEventChannel(EventSpec* key, int* value);
void iSPCHBank_AddToQueue(VOXBANKHDR* slot, int value);

int iSPCH_MakeSampleRequests(VoxSentence* r, EventSpec* key, int first) {
    UnkSpan span;
    UnkPlayInfo info;
    int keyVal;
    int value;
    int total;
    int cnt;
    int n;
    int result;
    int pos;
    int t;
    int id;
    int sub;
    UnkStateEntry* e;
    VOXBANKHDR* slot;

    total = 0;
    result = 0;
    value = 0;
    if (gCallbacks[0] != 0) {
        iSPCH_GetDatID(key, &keyVal);
        iSPCH_FindEventChannel(key, &value);
        n = r->b4 >> 2;
        if (n != 0) {
            cnt = n;
            e = &STATE.entries[first];
            do {
                id = e->a;
                slot = (VOXBANKHDR*)gVoxBanks[id];
                sub = (unsigned short)e->c;
                if ((slot->flags & 0x80) && gClearCycle != 0) {
                    int q = sub / 8;
                    unsigned char* p = SLOT_DATA(slot) + (q + 1);
                    *p &= ~(1 << (sub - q * 8));
                }
                if (iSPCH_GetSampleSizeData(slot, sub, &span)) {
                    t = slot->end * ((slot->scale + 1) << 8);
                    pos = span.start;
                    if (e->b != -1) {
                        pos = e->b * t + pos;
                    }
                    info.pos = pos;
                    info.id = id;
                    total += span.length;
                    info.length = span.length;
                    info.key = *key;
                    info.keyVal = keyVal;
                    info.value = value;
                    info.subId = slot->subId;
                    ((int (*)(UnkPlayInfo*))gCallbacks[0])(&info); /* the play callback returns an int, unused here */
                    iSPCHBank_AddToQueue(slot, sub);
                }
                cnt--;
                e++;
            } while (cnt != 0);
        }
        result = 0;
        if (gDataRate != 0) {
            result = total * 100 / gDataRate;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_InitSentenceChoice);
#ifdef SKIP_ASM

void iSPCH_InitSentenceChoice(void) {
    int i;

    STATE.key = -1;
    STATE.value = 0;
    STATE.w8 = 0;
    for (i = 0; i < 8; i++) {
        STATE.records[i].w0 = 0;
        STATE.records[i].w4 = 0;
        STATE.records[i].b8 = 0;
        STATE.records[i].b9 = 0;
        STATE.records[i].bB = 0;
    }
    for (i = 0; i < 48; i++) {
        STATE.entries[i].a = -1;
        STATE.entries[i].b = -1;
        STATE.entries[i].c = 0;
        STATE.entries[i].d = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SaveChosenSentence);
#ifdef SKIP_ASM


void iSPCH_SaveChosenSentence(SentencePickInfo* q, int key, int w0, VoxSentence* rec, int b8, int* data) {
    int n;
    int i;
    int m;
    int j;

    if (STATE.key < 0 || STATE.key == key) {
        n = STATE.value++;
        if (n < 8) {
            STATE.key = key;
            STATE.records[n].w0 = w0;
            STATE.records[n].w4 = rec;
            STATE.records[n].b8 = b8;
            for (i = 0; i < 20; i++) {
                STATE.records[n].data[i] = data[i];
            }
            STATE.records[n].b9 = 1;
            m = rec->b4 >> 2;
            j = STATE.w8;
            for (i = 0; i < m; i++) {
                STATE.entries[j + i].a = q->entries[i].id;
                STATE.entries[j + i].b = q->entries[i].row;
                STATE.entries[j + i].c = q->buf[q->entries[i].sel];
            }
            STATE.w8 += m;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_PlayChosen);
#ifdef SKIP_ASM

void iSPCH_RuleSet(EventSpec* key, void* table, int which, int* args);
int iSPCH_GetRuleID(void* table, unsigned int index);

/* iSPCH_ConstantRuleSet, inlined here: the out-of-line copy is at the end of the file. */
static __inline__ void Unk_constantRuleSet(EventSpec* key, void* table, VoxSentence* rec, int first) {
    int keyVal;
    int n;
    int i;

    if (gCallbacks[2] == 0) {
        return;
    }
    iSPCH_GetDatID(key, &keyVal);
    n = rec->b4 >> 2;
    for (i = 0; i < n; i++) {
        unsigned char* ids = (unsigned char*)rec + rec->hdr[i] * 4 + 0xC;
        int j;

        for (j = 0; j < 4; j++) {
            UnkSpan span;
            unsigned char c = ids[j];
            int v;
            int r;
            long bits;

            if (c == 0xFF) {
                continue;
            }
            r = iSPCH_GetRuleID(table, c);
            v = (unsigned short)STATE.entries[i + first].c;
            if (iSPCH_GetSampleSizeData(gVoxBanks[STATE.entries[i + first].a], v, &span)) {
                bits = 1 << span.ids[j];
                ((void (*)(EventSpec*, int, int, int))gCallbacks[2])(key, r, (int)bits, keyVal);
            }
        }
    }
}

static __inline__ int Unk_oneChosen(int a) {
    int result = 0;

    if (gChosenKey[0] == a) {
        result = gChosenKey[1] > 0;
    }
    return result;
}

int iSPCH_PlayChosen(int a) {
    int total = 0;

    if (Unk_oneChosen(a)) {
        int n = STATE.value;
        int i;

        for (i = 0; i < n; i++) {
            EventSpec key = *(EventSpec*)STATE.records[i].data;

            iSPCH_RuleSet(&key, (void*)STATE.records[i].w0, (unsigned char)STATE.records[i].b8, STATE.records[i].data);
            Unk_constantRuleSet(&key, (void*)STATE.records[i].w0, (VoxSentence*)STATE.records[i].w4, total);
            iSPCH_MakeSampleRequests((VoxSentence*)STATE.records[i].w4, &key, total);
            total += ((VoxSentence*)STATE.records[i].w4)->b4 >> 2;
            if (i == 0) {
                if (key.id == gVoxInGame[a].id) {
                    gVoxInGame[a].value++;
                } else {
                    *(EventSpec*)&gVoxInGame[a] = key;
                    gVoxInGame[a].value = 1;
                }
            }
        }
    }
    iSPCH_InitSentenceChoice();
    return total;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceIsContextMatch);
#ifdef SKIP_ASM

typedef struct {
    char pad0[6];
    unsigned char b6;    /* 0x6 */
    unsigned char lo : 4; /* 0x7 */
    signed char hi : 4;
} UnkTable;

typedef struct {
    int a;
    int b;
    int c;
} UnkTriple;

int iSPCH_SentenceIsContextMatch(UnkTable* t, VoxSentence* r, unsigned int* masks) {
    UnkTriple tr;
    unsigned int* words;
    unsigned char* e;
    int n, ok, i;

    n = t->hi;
    ok = 1;
    if (n != 0) {
        words = (unsigned int*)((unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8));
        e = (unsigned char*)t + (((t->b6 * 2 + 3) & 0xFFFFFFFC) + 0xC) + ((t->lo * 3 + 3) & ~3);
        for (i = 0; i < n; i++) {
            tr.a = e[i * 3];
            tr.b = e[i * 3 + 1];
            tr.c = e[i * 3 + 2];
            if (words[i] != 0 && !(words[i] & masks[tr.b])) {
                ok = 0;
                break;
            }
        }
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ChooseSentence);
#ifdef SKIP_ASM
/* 87.54% (same behaviour): see docs/problematic_functions.md. */

/* An event record as iSPCH_ChooseSentence reads it: count sentences, then the 20 context bits and one u16 per sentence. */
typedef struct {
    unsigned short id;       /* 0x0 */
    char pad2[4];
    unsigned char count;     /* 0x6: sentences */
    signed char extra;       /* 0x7: two nibble counts of 3-byte entries before the context data */
    signed char need;        /* 0x8: repeat limit */
    char pad9;
    unsigned char flags;     /* 0xA: 0x1, 0x8 = has context data */
    char padB;
    unsigned short index[1]; /* 0xC: count entries, word offsets of the sentences */
} UnkEventRec;

/* The context data after the sentence offsets and the two groups of 3-byte entries. */
static __inline__ char* Unk_context(UnkEventRec* rec) {
    char* p = (char*)rec + (((rec->count * 2 + 3) & 0x3FC) + 0xC);

    p += ((rec->extra & 0xF) * 3 + 3) & ~3;
    p += ((rec->extra >> 4) * 3 + 3) & ~3;
    return p;
}

extern int gFilterSetting[];

unsigned short* iSPCH_FindEvent(EventSpec* key);
int iSPCH_FindEventChannel(EventSpec* key, int* channel);
unsigned short iSPCH_GetFilterLength(EventSpec* key);
int iSPCH_GetRuleSettings(EventSpec* key, UnkEventRec* rec, int* data, unsigned char* missed);
void iSPCH_OrderSentences(UnkWeights* w, unsigned char* out);
int iSPCH_SentenceIsContextMatch();
int iSPCH_SentenceGetChoices(SentencePickInfo* q, VoxSentence* r, int* data, int settings, int missed, int mode);
int iSPCH_SentenceMakeChoice();
void iSPCH_SaveChosenSentence();

/* iSPCH_RepeatEvent, inlined here: the out-of-line copy is at the end of the file. */
static __inline__ int Unk_repeatEvent(UnkEventRec* rec, int channel) {
    int result = 1;

    if (rec->id == gVoxInGame[channel].id) {
        int need = rec->need;
        if (need > 0 && gVoxInGame[channel].value >= need) {
            result = 0;
        }
    }
    return result;
}

/* The chance roll against the sentence's weight byte; keeps pass or clears it. */
static __inline__ int Unk_roll(int pass, unsigned char* sentence) {
    if (iSPCH_Rand(100, -1) >= sentence[1]) {
        pass = 0;
    }
    return pass;
}

/* iSPCH_InitSentencePickInfo, inlined here: the out-of-line copy is further down. */
static __inline__ void Unk_initPickInfo(SentencePickInfo* q) {
    int i;

    q->used = 0;
    q->b60 = 0;
    for (i = 11; i >= 0; i--) {
        q->entries[i].flag = 0;
    }
}

int iSPCH_ChooseSentence(int* data) {
    unsigned char order[100];
    SentencePickInfo q;
    EventSpec key;
    unsigned char missed = 0;
    int channel;
    int n;
    int result = 0;
    int settings;
    unsigned int mask = 0;
    int hasContext;
    int filterLength = 0;
    UnkEventRec* rec;
    int mode;
    int ok;
    int i = 0;

    key = *(EventSpec*)data;
    rec = (UnkEventRec*)iSPCH_FindEvent(&key);
    if (rec == 0) {
        goto end;
    }
    if (!iSPCH_FindEventChannel(&key, &channel)) {
        goto end;
    }
    if (!Unk_repeatEvent(rec, channel)) {
        goto end;
    }
    mode = gFilterSetting[channel];
    if (!(rec->flags & 1) && mode == 1) {
        mode = 0;
    }
    if (mode != 0) {
        filterLength = iSPCH_GetFilterLength(&key);
    }
    settings = iSPCH_GetRuleSettings(&key, rec, data, &missed);
    iSPCH_OrderSentences((UnkWeights*)rec, order);
    n = rec->count;
    if (n <= 0) {
        result = -1;
        goto end;
    }
    ok = 1;
    hasContext = (rec->flags >> 3) & 1;
    if (hasContext) {
        unsigned int word = *(unsigned int*)Unk_context(rec);
        unsigned int bits = 0;
        unsigned short bit = 1;
        int j;

        for (j = 0; j < 20; j++) {
            int v = data[j + 1];
            int match = 0;

            switch ((word >> (j * 2)) & 3) {
            case 1:
                if (v != 0) {
                    match = ok;
                }
                break;
            case 2:
                if (~v != 0) {
                    match = ok;
                }
                break;
            }
            if (match) {
                bits |= bit;
            }
            bit <<= 1;
        }
        mask = bits;
    }
    if (ok) {
        unsigned short* offsets = rec->index;

        result = 0;
        while (1) {
            int index = order[i];
            unsigned char* sentence;
            int pass = 1;
            int use;

            /* A return, not a break: a break would let expand_end_loop rotate this exit test to the bottom. */
            if (index < 0 || index >= n) {
                return result;
            }
            sentence = (unsigned char*)rec + offsets[index] * 4;
            use = Unk_roll(pass, sentence);
            if (use && iSPCH_SentenceIsContextMatch(rec, sentence, data)) {
                if (hasContext && ((unsigned short*)(Unk_context(rec) + 4))[index] != mask) {
                    pass = 0;
                }
                if (pass) {
                    Unk_initPickInfo(&q);
                    if (iSPCH_SentenceGetChoices(&q, (VoxSentence*)sentence, data, settings, missed, mode) > 0) {
                        result = iSPCH_SentenceMakeChoice(&key, &q, sentence, mode, filterLength);
                        if (result != 0) {
                            iSPCH_SaveChosenSentence(&q, channel, rec, sentence, index, data);
                        }
                    }
                }
            }
            i++;
            if (result != 0 || i >= n) {
                break;
            }
        }
    }
end:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", SPCH_GetEventDatInfo);
#ifdef SKIP_ASM
typedef struct Func003DA3A8Obj {
    /* 0x0 */ char unk0[8];
    /* 0x8 */ unsigned char unk8;
    /* 0x9 */ unsigned char unk9;
} Func003DA3A8Obj;

void SPCH_GetEventDatInfo(const Func003DA3A8Obj* obj, int* out8, int* out9) {
    *out8 = obj->unk8;
    *out9 = obj->unk9;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", SPCH_SetPreLoadTicks);
#ifdef SKIP_ASM

void SPCH_SetPreLoadTicks(int a) {
    gPreLoadTicks = a;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_DecodeWeight);
#ifdef SKIP_ASM

int iSPCH_DecodeWeight(unsigned char a) {
    return (a & 0x1F) * gWeightScale[a >> 5];
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_OneChosen);
#ifdef SKIP_ASM

int iSPCH_OneChosen(int a) {
    int result = 0;

    if (gChosenKey[0] == a) {
        result = gChosenKey[1] > 0;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ChooseSingleSentence);
#ifdef SKIP_ASM

/* A voice's data words (gVoxEvents.voices[i].data, read past its 20 words). */
typedef struct {
    int words[24];
} UnkVoiceData;

int iSPCH_ChooseSentence(int* data);

int iSPCH_ChooseSingleSentence(unsigned int index) {
    UnkVoiceData* v = (UnkVoiceData*)gVoxEvents.voices[index].data;
    int result = iSPCH_ChooseSentence(v->words);

    if (result == 0 && gCallbacks[4] != 0) {
        int i = 0;
        int status;
        do {
            status = ((int (*)(int, UnkVoiceData*))gCallbacks[4])(i, v);
            if (status >= 0) {
                result = iSPCH_ChooseSentence(v->words);
            }
            i++;
        } while (result == 0 && status > 0);
    }
    if (result > -1) {
        return result;
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_PostMatchParmValue);
#ifdef SKIP_ASM

void iSPCH_PostMatchParmValue(VoxSentence* r, VoxPhrase* pat, unsigned char* bits) {
    int i = 0;
    unsigned int* words = RECORD_WORDS(r);
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFE) {
            unsigned int c = pat->idx[i];
            if (c & 0x80) {
                words[c & 0x7F] |= 1 << bits[i];
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_HasMatchParmToPost);
#ifdef SKIP_ASM

int iSPCH_HasMatchParmToPost(VoxPhrase* pat) {
    int i = 0;
    int result = 0;
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFE) {
            result = 1;
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_GetPhraseBank);
#ifdef SKIP_ASM

typedef struct {
    short slot; /* 0x0 */
    short sub;  /* 0x2 */
} UnkSlotRef;

int iSPCH_FindBank(unsigned short id);
int iSPCH_FindSubBank(unsigned short id, unsigned short subId);
int iSPCH_TestSubBankBounds(int index, unsigned int value);

int iSPCH_GetPhraseBank(EventSpec* key, unsigned int* table, UnkSlotRef* out) {
    unsigned int sel = key->b2;
    unsigned int mode = key->b3;
    unsigned int id = key->id;
    int slot;
    int none = -1;

    out->sub = none;
    out->slot = none;
    switch (mode) {
    case 0:
        out->slot = iSPCH_FindBank(id);
        break;
    case 1:
        if (sel >= 20) {
            out->slot = none;
        } else {
            out->slot = iSPCH_FindSubBank(id, *(unsigned short*)&table[sel]);
        }
        break;
    case 2:
        slot = iSPCH_FindBank(id);
        if (iSPCH_TestSubBankBounds(slot, table[sel])) {
            out->sub = *(unsigned short*)&table[sel];
        } else {
            slot = -1;
        }
        out->slot = slot;
        break;
    }
    if (out->slot > -1) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ClearCycleBit);
#ifdef SKIP_ASM

void iSPCH_ClearCycleBit(VOXBANKHDR* s, int bit) {
    unsigned char* p = SLOT_DATA(s) + (bit / 8 + 1);
    *p &= ~(1 << (bit % 8));
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_TestBit);
#ifdef SKIP_ASM
int iSPCH_TestBit(unsigned char* map, int bit) {
    unsigned char mask = 1 << (bit % 8);
    return map[bit / 8] & mask;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_CheckTemplateSample);
#ifdef SKIP_ASM



static __inline__ int UnkRowBit(VOXBANKHDR* s, int width, int row, int col) {
    int r = 0;
    if (row < s->limit) {
        int skip = 0;
        unsigned char* data = SLOT_DATA(s);
        unsigned char* p;
        int n;
        col += width * row;
        if (s->flags & 0x80) {
            skip = (width + 7) / 8 + 1;
        }
        p = data + skip;
        n = s->count;
        if (n) {
            p += n + 1;
        }
        r = UnkBitTest(p, col);
    }
    return r;
}

int iSPCH_CheckTemplateSample(PhrasePickInfo* ref, VOXBANKHDR* s, int col) {
    int current = ref->row;
    int res = 0;

    if (current < s->limit) {
        int k = 0;
        unsigned char* matrix;
        unsigned char* rowsEnd;
        unsigned char mask;
        int idx;
        col += s->width * current;
        rowsEnd = SLOT_DATA(s);
        if (s->flags & 0x80) {
            k = (s->width + 7) / 8 + 1;
        }
        matrix = rowsEnd + k;
        if (s->count) {
            matrix += s->count + 1;
        }
        idx = col / 8;
        mask = 1 << (col - idx * 8);
        res = matrix[idx] & mask;
    }
    return res;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_AddSampleToValidPicks);
#ifdef SKIP_ASM

int iSPCH_AddSampleToValidPicks(SentencePickInfo* q, int value) {
    int result = 0;

    if (q->used < 200) {
        result = 1;
        q->buf[q->used] = value;
        q->used++;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_BankHasValidSamples);
#ifdef SKIP_ASM

int iSPCH_BankHasValidSamples(VoxPhrase* pat, VOXBANKHDR* s, unsigned int* masks) {
    int n = s->flags & 0xF;
    int result = 1;
    int i = 0;
    unsigned int* words = (unsigned int*)((unsigned char*)s + ((s->width * (n + 2) + 15) & 0x3FFC));

    for (; i < n; i++) {
        int id = pat->ids[i];
        if (id == 0 || id == 0xFF) {
            continue;
        }
        if (id != 0xFE) {
            if (!(words[i] & masks[id])) {
                result = 0;
                goto end;
            }
        }
    }
end:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ConvertTime);
#ifdef SKIP_ASM

int iSPCH_ConvertTime(int a) {
    int result = 0;

    if (gDataRate != 0) {
        result = a * 100 / gDataRate;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceLength);
#ifdef SKIP_ASM



int iSPCH_SentenceLength(VoxSentence* r, SentencePickInfo* q) {
    int n = r->b4 >> 2;
    int total = 0;
    int i;
    int result;

    for (i = 0; i < n; i++) {
        int v;
        if (iSPCH_GetSampleSizeData(gVoxBanks[q->entries[i].id], q->buf[q->entries[i].sel], &v)) {
            total += v;
        }
    }
    result = 0;
    if (gDataRate != 0) {
        result = total * 100 / gDataRate;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_RepeatEvent);
#ifdef SKIP_ASM

typedef struct {
    unsigned short id; /* 0x0 */
    char pad2[6];
    signed char need;  /* 0x8 */
} UnkRequest;

int iSPCH_RepeatEvent(UnkRequest* req, int index) {
    int result = 1;

    if (req->id == gVoxInGame[index].id) {
        int need = req->need;
        if (need > 0 && gVoxInGame[index].value >= need) {
            result = 0;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ShortRuleStatus);
#ifdef SKIP_ASM
typedef struct {
    char pad0[4];
    unsigned char mode; /* 0x4: low 2 bits */
} UnkMode;

int iSPCH_ShortRuleStatus(UnkMode* p, int kind) {
    unsigned int mode = p->mode & 3;

    if (mode == 1 && kind == 2) {
        return 1;
    }
    if (mode == 2 && kind != 2) {
        return 1;
    }
    return mode == 0;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_InitMatchParmIO);
#ifdef SKIP_ASM

void iSPCH_InitMatchParmIO(VoxSentence* r) {
    int i = 0;
    unsigned int* words = RECORD_WORDS(r);

    for (; i < r->count; i++) {
        words[i] = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_MatchParmInputsSet);
#ifdef SKIP_ASM

int iSPCH_MatchParmInputsSet(VoxSentence* r, VoxPhrase* pat) {
    int i = 0;
    int result = 1;
    int n = pat->count;

    for (; i < n; i++) {
        if (pat->ids[i] == 0xFF) {
            unsigned int c = pat->idx[i];
            if (c != 0xFF && (c & 0x80)) {
                unsigned int* words = (unsigned int*)((unsigned char*)r + ((((r->b4 >> 2) + 3) & 0xFFFFFFFC) + 8) +
                                                      ((r->b6 * 4 + 3) & 0xFFFFFFFC));
                c &= 0x7F;
                if (words != 0 && words[c] == 0) {
                    result = 0;
                    break;
                }
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_RandomizeSentencePicks);
#ifdef SKIP_ASM


int iSPCH_Rand(int a, int b);

void iSPCH_RandomizeSentencePicks(VoxSentence* r, SentencePickInfo* q) {
    int n = r->b4 >> 2;
    int i;

    for (i = 0; i < n; i++) {
        int k = q->entries[i].count;
        unsigned char* base = &q->buf[q->entries[i].start];
        for (; k >= 2; k--) {
            int j = iSPCH_Rand(k, -1);
            unsigned char t = base[k - 1];
            base[k - 1] = base[j];
            base[j] = t;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_IterateChoice);
#ifdef SKIP_ASM

typedef struct {
    char pad0[4];
    unsigned char base;  /* 0x4 */
    unsigned char range; /* 0x5 */
    unsigned char cur;   /* 0x6 */
    char pad7;
} UnkCounter;

int iSPCH_IterateChoice(VoxSentence* r, UnkCounter* c) {
    int wrap = 0;
    int done = 0;
    int i = (r->b4 >> 2) - 1;
    UnkCounter* slot = &c[i];
    int length = slot->range;
    int limit = slot->base + length;
    do {
        if (++slot->cur < limit) {
            done = 1;
        } else {
            slot->cur = slot->base;
            if (--i < 0) {
                done = 1;
                wrap = 1;
            }
            slot = &c[i];
            length = slot->range;
            limit = slot->base + length;
        }
    } while (!done);
    return wrap;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_PickPhraseSample);
#ifdef SKIP_ASM

typedef struct {
    short id;           /* 0x0 */
    char pad2[2];
    unsigned char base; /* 0x4 */
    unsigned char kind; /* 0x5 */
    unsigned char value; /* 0x6 */
} UnkRoll;

int iSPCH_PickPhraseSample(UnkRoll* p) {
    p->value = p->base + iSPCH_Rand(p->kind, p->id);
    return 1;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_PostGlobalMatchParms);
#ifdef SKIP_ASM


int iSPCH_GetGlobalMatchParmsArray(EventSpec* key, void** out);

void iSPCH_PostGlobalMatchParms(EventSpec* key, SentencePickInfo* q, VoxSentence* r) {
    UnkSpan span;
    unsigned char* map;
    int n;
    int i;

    if (iSPCH_GetGlobalMatchParmsArray(key, (void**)&map)) {
        n = r->b4 >> 2;
        for (i = 0; i < n; i++) {
            VoxPhrase* pat = (VoxPhrase*)((unsigned char*)r + r->hdr[i] * 4);
            int j;
            for (j = 0; j < pat->count; j++) {
                if (pat->ids[j] == 0xFE && !(pat->idx[j] & 0x80)) {
                    if (iSPCH_GetSampleSizeData(gVoxBanks[q->entries[i].id], q->buf[q->entries[i].sel], &span)) {
                        map[pat->idx[j]] = span.ids[j];
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ConstantRuleSet);

#ifdef SKIP_ASM


int iSPCH_GetRuleID(void* table, unsigned int index);

void iSPCH_ConstantRuleSet(int a, void* table, VoxSentence* rec, int first) {
    int key;
    int n;
    int i;

    if (gCallbacks[2] == 0) {
        return;
    }
    iSPCH_GetDatID(a, &key);
    n = rec->b4 >> 2;
    for (i = 0; i < n; i++) {
        unsigned char* ids = (unsigned char*)rec + rec->hdr[i] * 4 + 0xC;
        int j;

        for (j = 0; j < 4; j++) {
            UnkSpan span;
            unsigned char c = ids[j];
            int v;
            int r;
            long bits;

            if (c == 0xFF) {
                continue;
            }
            r = iSPCH_GetRuleID(table, c);
            v = (unsigned short)STATE.entries[i + first].c;
            if (iSPCH_GetSampleSizeData(gVoxBanks[STATE.entries[i + first].a], v, &span)) {
                /* The callback takes an int; the shift goes through a long first (dsll32/dsra32). */
                bits = 1 << span.ids[j];
                ((void (*)(int, int, int, int))gCallbacks[2])(a, r, (int)bits, key);
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_InitSentencePickInfo);
#ifdef SKIP_ASM

void iSPCH_InitSentencePickInfo(SentencePickInfo* q) {
    int i;

    q->used = 0;
    q->b60 = 0;
    for (i = 11; i >= 0; i--) {
        q->entries[i].flag = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_CheckFrequency);
#ifdef SKIP_ASM

typedef struct {
    char pad0;
    unsigned char level; /* 0x1 */
} UnkLevel;

int iSPCH_CheckFrequency(UnkLevel* p) {
    return iSPCH_Rand(100, -1) < p->level;
}
#endif

#ifdef SKIP_ASM
// .data at this point of the file in retail (the linked build takes it from the asm piece).
// The largest weight each range of iSPCH_DecodeWeight's encoding holds; nothing reads it.
int gWeightRangeLimit[] = {32, 126, 504, 2016, 8064, 32256, 0x1F800, 0x7E000};
int gWeightScale[] = {1, 4, 16, 64, 256, 1024, 4096, 16384};
// The whole UnkState block (STATE in spchpriv.h), kept an int array as the code reads it.
int gChosenKey[sizeof(UnkState) / sizeof(int)] = {0};
#endif
