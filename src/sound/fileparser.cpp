#include "common.h"
#include "sound/fileparser.h"
#include <string.h>

INCLUDE_ASM("sound/fileparser", __10FileParserPCci);

INCLUDE_ASM("sound/fileparser", _$_10FileParser);

INCLUDE_ASM("sound/fileparser", func_002A78E0);

INCLUDE_ASM("sound/fileparser", func_002A78F8);

INCLUDE_ASM("sound/fileparser", func_002A79C8);

INCLUDE_ASM("sound/fileparser", func_002A7A20__10FileParser);

INCLUDE_ASM("sound/fileparser", func_002A7A90);

INCLUDE_ASM("sound/fileparser", func_002A7B08__10FileParser);

INCLUDE_ASM("sound/fileparser", func_002A7BF8__10FileParserPCc);

INCLUDE_ASM("sound/fileparser", func_002A7C68__10FileParserPCc);

INCLUDE_ASM("sound/fileparser", GetString__10FileParser);

INCLUDE_ASM("sound/fileparser", func_002A7DA0__10FileParser);

INCLUDE_ASM("sound/fileparser", GetFloat__10FileParser);

INCLUDE_ASM("sound/fileparser", GetInt__10FileParser);

INCLUDE_ASM("sound/fileparser", ExpectToken__10FileParserPCc);

INCLUDE_ASM("sound/fileparser", func_002A7F90__10FileParser);

INCLUDE_ASM("sound/fileparser", AssignString__10FileParserPCcPc);
#ifdef SKIP_ASM
bool FileParser::AssignString(const char* key, char* out)
{
    if (strcasecmp(mKey, key) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    char* value = GetString();
    if (value == 0) {
        return false;
    }
    strcpy(out, value);
    return true;
}
#endif

INCLUDE_ASM("sound/fileparser", AssignFloat__10FileParserPCcPf);
#ifdef SKIP_ASM
bool FileParser::AssignFloat(const char* key, float* out)
{
    if (strcasecmp(mKey, key) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    *out = GetFloat();
    return true;
}
#endif

INCLUDE_ASM("sound/fileparser", AssignInt__10FileParserPCcPi);
#ifdef SKIP_ASM
bool FileParser::AssignInt(const char* key, int* out)
{
    if (strcasecmp(mKey, key) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    *out = GetInt();
    return true;
}
#endif

