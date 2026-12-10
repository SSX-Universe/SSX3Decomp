#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1988", func_003B1988);
#ifdef SKIP_ASM
void func_003B1498(void);           // aligns to the next start code
unsigned int func_003B1258(int bits); // peeks that many bits
void func_003B1340(void);           // drops the 32 bits peeked
int func_003B1300(int bits);        // reads that many bits
void func_003B1AB0(void);           // sequence extension
void func_003B1CC0(void);           // sequence display extension
void func_003B1D58(void);           // quant matrix extension
void func_003B1EE0(void);           // sequence scalable extension
void func_003B1FC8(void);           // picture display extension
void func_003B20B8(void);           // picture coding extension
void func_003B2230(void);           // picture spatial scalable extension
void func_003B22F8(void);           // picture temporal scalable extension
void func_003B23A0(void);           // copyright extension
void func_003B2380(void);           // user data

// Parses the extension and user-data blocks that follow an MPEG-2 header (extension_and_user_data in DevvyDont's decomp;
// name kept func_): aligns to the next start code, then while it is an extension (0x1B5) dispatches on its 4-bit id,
// for user data (0x1B2) skips it.
void func_003B1988(void)
{
    unsigned int code;
    func_003B1498();
    while ((code = func_003B1258(0x20)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            func_003B1340();
            switch (func_003B1300(4)) {
            case 1:
                func_003B1AB0();
                break;
            case 2:
                func_003B1CC0();
                break;
            case 3:
                func_003B1D58();
                break;
            case 5:
                func_003B1EE0();
                break;
            case 6:
                break;
            case 7:
                func_003B1FC8();
                break;
            case 8:
                func_003B20B8();
                break;
            case 9:
                func_003B2230();
                break;
            case 10:
                func_003B22F8();
                break;
            case 4:
                func_003B23A0();
                break;
            }
            func_003B1498();
        } else {
            func_003B1340();
            func_003B2380();
        }
    }
}
#endif
