#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B13D8", Get_Hdr);
#ifdef SKIP_ASM
void next_start_code(void);
int Get_Bits32(void);
void sequence_header(void);
void group_of_pictures_header(void);
void picture_header(void);

int Get_Hdr(void)
{
    for (;;) {
        next_start_code();
        switch (Get_Bits32()) {
        case 0x1B3:
            sequence_header();
            break;
        case 0x1B8:
            group_of_pictures_header();
            break;
        case 0x100:
            picture_header();
            return 1;
        case 0x1B7:
            return 0;
        }
    }
}
#endif
