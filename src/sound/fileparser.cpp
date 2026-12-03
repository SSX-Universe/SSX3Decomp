#include "common.h"
#include "sound/fileparser.h"
#include <string.h>
#include <stdio.h>

INCLUDE_ASM("sound/fileparser", __10FileParserPCci);

INCLUDE_ASM("sound/fileparser", _$_10FileParser);

INCLUDE_ASM("sound/fileparser", GetChar__10FileParser);
#ifdef SKIP_ASM
char FileParser::GetChar()
{
    return *mCursor++;
}
#endif

INCLUDE_ASM("sound/fileparser", SkipSpace__10FileParser);

INCLUDE_ASM("sound/fileparser", SkipComment__10FileParser);

INCLUDE_ASM("sound/fileparser", func_002A7A20__10FileParser);

INCLUDE_ASM("sound/fileparser", FindEOL__10FileParser);

INCLUDE_ASM("sound/fileparser", FindNextSection__10FileParser);

INCLUDE_ASM("sound/fileparser", FindSection__10FileParserPCc);

INCLUDE_ASM("sound/fileparser", func_002A7C68__10FileParserPCc);

INCLUDE_ASM("sound/fileparser", GetString__10FileParser);

INCLUDE_ASM("sound/fileparser", GetName__10FileParser);

INCLUDE_ASM("sound/fileparser", GetFloat__10FileParser);
#ifdef SKIP_ASM
float FileParser::GetFloat()
{
    float value;
    SkipSpace();
    GetName();
    sscanf(mKey, "%f", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/fileparser", GetInt__10FileParser);
#ifdef SKIP_ASM
int FileParser::GetInt()
{
    int value;
    SkipSpace();
    GetName();
    sscanf(mKey, "%d", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/fileparser", ExpectToken__10FileParserPCc);

INCLUDE_ASM("sound/fileparser", IsEOF__10FileParser);
#ifdef SKIP_ASM
// At the end of the file, or (after any space) of the section.
bool FileParser::IsEOF()
{
    if (mCursor - mStart >= mSize) {
        return true;
    }
    SkipSpace();
    char c = *mCursor;
    return c == 0 || c == '[';
}
#endif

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

