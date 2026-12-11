#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1988", extension_and_user_data);
#ifdef SKIP_ASM
void next_start_code(void);           // aligns to the next start code
unsigned int Show_Bits(int bits); // peeks that many bits
void Flush_Buffer32(void);           // drops the 32 bits peeked
int Get_Bits(int bits);        // reads that many bits
void sequence_extension(void);           // sequence extension
void sequence_display_extension(void);           // sequence display extension
void quant_matrix_extension(void);           // quant matrix extension
void sequence_scalable_extension(void);           // sequence scalable extension
void picture_display_extension(void);           // picture display extension
void picture_coding_extension(void);           // picture coding extension
void picture_spatial_scalable_extension(void);           // picture spatial scalable extension
void picture_temporal_scalable_extension(void);           // picture temporal scalable extension
void copyright_extension(void);           // copyright extension
void user_data(void);           // user data

// Parses the extension and user-data blocks that follow an MPEG-2 header (extension_and_user_data in DevvyDont's decomp;
// name kept func_): aligns to the next start code, then while it is an extension (0x1B5) dispatches on its 4-bit id,
// for user data (0x1B2) skips it.
void extension_and_user_data(void)
{
    unsigned int code;
    next_start_code();
    while ((code = Show_Bits(0x20)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            Flush_Buffer32();
            switch (Get_Bits(4)) {
            case 1:
                sequence_extension();
                break;
            case 2:
                sequence_display_extension();
                break;
            case 3:
                quant_matrix_extension();
                break;
            case 5:
                sequence_scalable_extension();
                break;
            case 6:
                break;
            case 7:
                picture_display_extension();
                break;
            case 8:
                picture_coding_extension();
                break;
            case 9:
                picture_spatial_scalable_extension();
                break;
            case 10:
                picture_temporal_scalable_extension();
                break;
            case 4:
                copyright_extension();
                break;
            }
            next_start_code();
        } else {
            Flush_Buffer32();
            user_data();
        }
    }
}
#endif
