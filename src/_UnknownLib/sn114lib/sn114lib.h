#ifndef SN114LIB_H
#define SN114LIB_H

/* Shared declarations for the SN 1.14 library units in this folder (0x3D6498-0x3DB9D8). */

#define SN114LIB_INIT_MAGIC 0x1789A34

typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    unsigned char flags;  /* 0x4: 0x80 tested by func_003D6BC0 */
    char pad5[5];
    unsigned short limit; /* 0xA */
} UnkSlot_004A4824;

extern int D_004A4820;                 /* gp+0x1730: SN114LIB_INIT_MAGIC once initialised */
extern UnkSlot_004A4824** D_004A4824;  /* gp+0x1734: slot table */
extern int D_004A4828;                 /* gp+0x1738: slot count */
extern void (*D_004A482C)();           /* gp+0x173C: callback, set to func_003D76F0 */
extern int D_004A4834;                 /* gp+0x1744 */
extern int D_004A4838;                 /* gp+0x1748 */

extern int D_0044FF90[];

void func_003D6D30(void);
void func_003D6D40(void);
void func_003D6F80(UnkSlot_004A4824* slot);
void func_003D7038(UnkSlot_004A4824* slot);
void func_003D71D8(void);
void func_003D76F0();
void func_003D8278(void);
void func_003D9A40(void);
void func_003DA3C0(int a);
void func_003DB790(int a);

#endif
