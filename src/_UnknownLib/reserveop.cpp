#include "common.h"
#include "filesys.h"
#include "mutex.h"

// The file system's state (unnamed static; 0x00519AB0), as in filesys.cpp, which has the rest of its fields.
// Local because filesys.cpp keeps its definition local too.
struct tUnknown00519AB0 {
    /* 0x00 */ int Unknown00; // operation slots (FILESYS_initadr's ops)
    /* 0x04 */ char pad04[0x10];
    /* 0x14 */ MUTEX Unknown14; // the file system lock
    /* 0x24 */ FILEOPERATION_def* Unknown24;
    /* 0x28 */ FILEOPERATION_def* Unknown28; // the operation slots
};
extern tUnknown00519AB0 D_00519AB0;

// The next operation's use count, 1 to 0xFFFFF (the PSP build's static opcount in reserveop). An unknown-size
// array so this -G8 unit addresses it with lui/%lo, as the retail code does.
extern int D_00450C0C[];

INCLUDE_ASM("_UnknownLib/reserveop", reserveop__Fv);
#ifdef SKIP_ASM
// Takes a free operation slot and gives it a new handle (PSP name and signature).
FILEOPERATION_def* reserveop()
{
    int i;

    MUTEX_lock(&D_00519AB0.Unknown14);
    for (i = 0; i < D_00519AB0.Unknown00; i++) {
        if ((FILEOPTYPE)D_00519AB0.Unknown28[i].op.sep.type == FOPTYPE_unused) {
            D_00519AB0.Unknown28[i].op.sep.type = FOPTYPE_used;
            D_00519AB0.Unknown28[i].op.sep.index = i;
            D_00519AB0.Unknown28[i].op.sep.count = D_00450C0C[0]++;
            if (D_00450C0C[0] > 0xFFFFF) {
                D_00450C0C[0] = 1;
            }
            break;
        }
    }
    MUTEX_unlock(&D_00519AB0.Unknown14);
    if (i == D_00519AB0.Unknown00) {
        // The PSP build reports this with REAL_abortmessage first.
        for (;;) {
        }
    }
    return &D_00519AB0.Unknown28[i];
}
#endif
