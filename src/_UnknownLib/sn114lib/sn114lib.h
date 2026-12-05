#ifndef SN114LIB_H
#define SN114LIB_H

/* Shared declarations for the SN 1.14 library units in this folder (0x3D6498-0x3DB9D8). */

#define SN114LIB_INIT_MAGIC 0x1789A34

typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    unsigned char flags;  /* 0x4: low nibble = extra word count, 0x80 = has bitmap */
    unsigned char width;  /* 0x5 */
    unsigned char count;  /* 0x6 */
    char pad7[3];
    unsigned short limit; /* 0xA */
} UnkSlot_004A4824;

/* Variable-length data after the slot header: an optional bitmap (flags & 0x80), then a ring buffer. */
#define SLOT_DATA(s) ((unsigned char*)(s) + (((s)->width * (((s)->flags & 0xF) + 2) + 15) & 0x3FFC) + ((s)->flags & 0xF) * 4)

typedef struct {
    unsigned short id;
    int value;
} UnkEntry_00450660;

/* The bank table D_0044FFB8: 8 entries. func_003D66F0 reads the first word as a plain key. */
typedef struct {
    unsigned short id; /* 0x0 */
    unsigned char b2;  /* 0x2: matched against UnkBank.b9 */
    unsigned char b3;  /* 0x3: matched against UnkBank.b8 */
} UnkKey;

typedef struct {
    char pad0[8];
    unsigned char b8;        /* 0x8 */
    unsigned char b9;        /* 0x9 */
    char padA[6];
    unsigned short count;    /* 0x10 */
    unsigned char b12;       /* 0x12: bytes of per-bank flags after the index */
    char pad13;
    unsigned short field14;  /* 0x14 */
    char pad16[2];
    unsigned short index[1]; /* 0x18: count entries, word offsets of the records */
} UnkBank;

typedef struct {
    UnkBank* bank;
    int value;
} UnkBankEntry;

extern UnkBankEntry D_0044FFB8[];

/* func_003D84A0, also inlined into the bank lookups. */
static __inline__ int UnkBank_find(UnkKey* key, UnkBankEntry** out) {
    UnkBankEntry* entry = D_0044FFB8;
    int found = 0;
    int i;

    i = 0;
    do {
        if (entry->bank != 0 && entry->bank->b9 == key->b2 && entry->bank->b8 == key->b3) {
            *out = entry;
            found = 1;
            break;
        }
        i++;
        entry++;
    } while (i < 8);
    return found;
}

/* func_003D8460, also inlined into func_003D7110. */
static __inline__ unsigned short* UnkBank_findRecord(UnkBank* b, unsigned int id) {
    unsigned short* record;
    int count = b->count;
    int i;

    for (i = 0; i < count; i++) {
        record = (unsigned short*)((char*)b + b->index[i] * 4);
        if (*record == id) {
            return record;
        }
    }
    return 0;
}

/* A record: an 8-byte head, a header of (b4 >> 2) entry bytes at 0x8 rounded to words, b6 words, then count words. */
typedef struct {
    char pad0[4];
    unsigned char b4;     /* 0x4: >> 2 = header byte (entry) count */
    unsigned char count;  /* 0x5 */
    unsigned char b6;     /* 0x6 */
    char pad7;
    unsigned char hdr[4]; /* 0x8: word offsets of the patterns */
} UnkRecord;

#define RECORD_WORDS(r) ((unsigned int*)((unsigned char*)(r) + (((((r)->b4 >> 2) + 3) & ~3) + 8) + (r)->b6 * 4))

/* A match pattern: up to 8 ids (0xFE = from the slot bitmap, 0 and 0xFF = any), indices into the record's words. */
typedef struct {
    char pad0[2];
    unsigned char b2;     /* 0x2: func_003DB040 matches it against a triple's id */
    char pad3;
    signed char count;    /* 0x4 */
    char pad5[3];
    unsigned char ids[8]; /* 0x8 */
    unsigned char idx[4]; /* 0x10: 0x80 = index into the record's words */
    unsigned int mask[4]; /* 0x14 */
} UnkPattern;

/* A sound record (func_003D7110's result) as the voice code reads it. */
typedef struct {
    char pad0[2];
    unsigned short timeout; /* 0x2: 0 = never times out */
    unsigned short level;   /* 0x4 */
    char pad6[3];
    signed char priority;   /* 0x9: 100 = top */
    unsigned char flags;    /* 0xA: 0x1 = bank-level lock, 0x4 = don't steal, 0x20 = linked */
} UnkSound;

typedef struct {
    unsigned int age;     /* 0x0 */
    unsigned short sub;   /* 0x4 */
    unsigned char active; /* 0x6 */
    unsigned char slot;   /* 0x7: index into UnkVoiceState.counts/a/b */
    short busy;           /* 0x8 */
    short next;           /* 0xA: next voice in the chain, -1 = end */
    UnkSound* sound;      /* 0xC */
    int data[20];         /* 0x10 */
} UnkVoice;

/* The voice state D_0044FFF8. */
typedef struct {
    int counts[8];        /* 0x00 */
    int a[8];             /* 0x20 */
    int b[8];             /* 0x40 */
    int stolen;           /* 0x60 */
    UnkVoice voices[16];  /* 0x64 */
} UnkVoiceState;

extern UnkVoiceState D_0044FFF8;

/* The state block at D_00450700. */
typedef struct {
    short a;    /* 0x0 */
    short b;    /* 0x2 */
    short c;    /* 0x4 */
    short d;    /* 0x6 */
} UnkStateEntry;

typedef struct {
    int w0;          /* 0x00 */
    void* w4;        /* 0x04 */
    char b8;         /* 0x08 */
    char b9;         /* 0x09 */
    char padA;
    char bB;         /* 0x0B */
    int data[20];    /* 0x0C */
} UnkStateRecord;

typedef struct {
    int key;                   /* 0x000 */
    int value;                 /* 0x004 */
    int w8;                    /* 0x008 */
    UnkStateEntry entries[48]; /* 0x00C */
    UnkStateRecord records[8]; /* 0x18C */
} UnkState;

/* D_00450700 stays an int array: accessing it through this cast reloads the base on each use, as retail does. */
#define STATE (*(UnkState*)D_00450700)

extern int D_004A4820;                 /* gp+0x1730: SN114LIB_INIT_MAGIC once initialised */
extern UnkSlot_004A4824** D_004A4824;  /* gp+0x1734: slot table */
extern int D_004A4828;                 /* gp+0x1738: slot count */
extern void (*D_004A482C)(int first, int count, ...); /* gp+0x173C: callback, set to func_003D76F0 */
extern int D_004A4834;                 /* gp+0x1744 */
extern int D_004A4838;                 /* gp+0x1748: divisor for func_003DA8E0's percentage */
extern int D_004A483C;                 /* gp+0x174C: set by func_003DA3C0 */
extern int D_004A484C;                 /* gp+0x175C: re-entry guard */

extern unsigned int (*D_0044FFB0[])(void); /* [0]: clock callback read by func_003DB9A0 */
extern int D_004506E0[];               /* 8 per-range scales for func_003DA3C8 */
extern int D_00450700[];               /* {key, value} checked by func_003DA3F0 */
extern int D_0044FF90[];
extern int D_0044FF9C[];
extern int D_0044FFA0[];
extern UnkEntry_00450660 D_00450660[];

void func_003D6D30(void);
void func_003D6D40(void);
void func_003D6F80(UnkSlot_004A4824* slot);
void func_003D7038(UnkSlot_004A4824* slot);
void func_003D71D8(void);
void func_003D76F0(int first, int count, ...);
void func_003D8278(void);
void func_003D9A40(void);
void func_003DA3C0(int a);
void func_003D7C38(unsigned int index);
int func_003D7EC8(int a);
int func_003D9BD8(int a);
int func_003DA3F0(int a);
int func_003DA418(unsigned int a);
void func_003DB790(int a);
int func_003DB5C0(int a, int b);
unsigned int func_003DB9A0(void);

#endif
