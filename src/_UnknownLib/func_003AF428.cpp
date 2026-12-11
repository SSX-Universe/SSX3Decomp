#include "common.h"
#include "_UnknownLib/avsubtitle.h"

// The justification keyword table and its values, copied into locals by value like an initialised local array.
struct tUnknownJustifyNames {
    const char* names[5];
};
struct tUnknownJustifyValues {
    RCMP::AV_SUBTITLE::JUSTIFY_ENUM values[5];
};
extern const tUnknownJustifyNames D_00495290;
extern const tUnknownJustifyValues D_004952A8;


INCLUDE_ASM("_UnknownLib/func_003AF428", FindJust__FPcUi);
#ifdef SKIP_ASM
// Parses a justification keyword (RIGHT, TOP, CENTER, LEFT, BOTTOM) into its value (PSP name): ends the word at the first tab or carriage return, compares it case-insensitively with the names
// and returns the matching value (0xFFFFFFFF for an unknown word), then restores the character.
RCMP::AV_SUBTITLE::JUSTIFY_ENUM FindJust(char* text, unsigned int length)
{
    unsigned int i;
    char ch = '\t';
    RCMP::AV_SUBTITLE::JUSTIFY_ENUM justify;
    unsigned int j;

    for (i = 0; i < length; i++) {
        char current = text[i];
        if (current == '\t' || current == '\r') {
            text[i] = 0;
            ch = current;
            break;
        }
    }
    tUnknownJustifyNames names = D_00495290;
    tUnknownJustifyValues values = D_004952A8;
    justify = (RCMP::AV_SUBTITLE::JUSTIFY_ENUM)-1;
    for (j = 0; j < 5; j++) {
        if (MyStrCmpi(names.names[j], text) == 0) {
            justify = values.values[j];
            break;
        }
    }
    if (i != length) {
        text[i] = ch;
    }
    return justify;
}
#endif
