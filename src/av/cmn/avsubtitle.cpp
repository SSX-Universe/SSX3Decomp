#include "common.h"
#include "av/cmn/avsubtitle.h"
#include "movie/movieplayer.h"
#include "ctype.h"
#include "stdlib.h"
#include "string.h"
#include "movie/ps2sonycodec.h"

inline void* operator new(unsigned int, void* where) { return where; }

// The justification keyword table and its values, copied into locals by value like an initialised local array.
struct tJustifyNames {
    const char* names[5];
};
struct tJustifyValues {
    RCMP::AV_SUBTITLE::JUSTIFY_ENUM values[5];
};
extern const tJustifyNames D_00495290;
extern const tJustifyValues D_004952A8;

// The column names a header row can use.
struct tSubtitleCommands {
    char* word[13];
};
extern const tSubtitleCommands D_00495340;
extern const char D_00495260[]; // the allocation name


INCLUDE_ASM("av/cmn/avsubtitle", __Q24RCMP17AV_SUBTITLE_ARRAY);
#ifdef SKIP_ASM
RCMP::AV_SUBTITLE_ARRAY::AV_SUBTITLE_ARRAY()
{
    mSubTitle = 0;
    mNumberOfSubtitle = 0;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", _$_Q24RCMP17AV_SUBTITLE_ARRAY);
#ifdef SKIP_ASM
// Deletes the entries (freed through the movie library's free function) and clears the count.
RCMP::AV_SUBTITLE_ARRAY::~AV_SUBTITLE_ARRAY()
{
    if (mSubTitle) {
        delete[] mSubTitle;
        mSubTitle = 0;
    }
    mNumberOfSubtitle = 0;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", Init__Q24RCMP17AV_SUBTITLE_ARRAYUiiiUiUi);
#ifdef SKIP_ASM
// Allocates count subtitles (array new: the count in a 0x10 byte header, then the elements), constructs each, sets
// the first one's frame number to 0, then gives each the position, the size and its index as string id (PSP name).
// Does not free earlier entries.
void RCMP::AV_SUBTITLE_ARRAY::Init(unsigned int count, int posX, int posY, unsigned int width, unsigned int height)
{
    int i = count - 1;
    unsigned int* raw = static_cast<unsigned int*>(RCMP::rcmp_sys.Alloc("", count * sizeof(RCMP::AV_SUBTITLE) + 0x10, 0, 0, RCMP::rcmp_sys.m_DefaultMemDir));
    RCMP::AV_SUBTITLE* subtitles = reinterpret_cast<RCMP::AV_SUBTITLE*>(reinterpret_cast<char*>(raw) + 0x10);
    raw[0] = count;
    RCMP::AV_SUBTITLE* subtitle = subtitles;
    if (count != 0) {
        do {
            i--;
            new (subtitle) RCMP::AV_SUBTITLE;
            subtitle++;
        } while (i != -1);
    }
    mSubTitle = subtitles;
    mNumberOfSubtitle = count;
    if (count != 0) {
        subtitles->SetFrameNumber(0);
    }
    for (unsigned int k = 0; k < mNumberOfSubtitle; k++) {
        mSubTitle[k].SetPosX(posX);
        mSubTitle[k].SetPosY(posY);
        mSubTitle[k].SetWidth(width);
        mSubTitle[k].SetHeight(height);
        mSubTitle[k].SetStrID(k);
    }
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", GetSubtitle__Q24RCMP17AV_SUBTITLE_ARRAYUi);
#ifdef SKIP_ASM
// The subtitle at that index; 0 past the end (the index equal to the count still passes).
RCMP::AV_SUBTITLE* RCMP::AV_SUBTITLE_ARRAY::GetSubtitle(unsigned int Subtitle)
{
    if (mNumberOfSubtitle < Subtitle) {
        return 0;
    }
    return &mSubTitle[Subtitle];
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", FindSubtitle__Q24RCMP17AV_SUBTITLE_ARRAYUi);
#ifdef SKIP_ASM
// Binary search: the last subtitle whose frame number is below Frame (the first when none is), 0 when there are
// none.
RCMP::AV_SUBTITLE* RCMP::AV_SUBTITLE_ARRAY::FindSubtitle(unsigned int Frame)
{
    if (mNumberOfSubtitle == 0) {
        return 0;
    }
    int hi = mNumberOfSubtitle;
    AV_SUBTITLE* subtitles = mSubTitle;
    int lo = -1;
    while (hi - lo >= 2) {
        int mid = (hi + lo) / 2;
        if (Frame <= subtitles[mid].mFrameNumber) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    int i = hi - 1;
    if (i < 0) {
        i = 0;
    }
    i = (i < (int)mNumberOfSubtitle - 1) ? i : mNumberOfSubtitle - 1;
    return &subtitles[i];
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", GetNumberOfSubtitle__Q24RCMP17AV_SUBTITLE_ARRAY);
#ifdef SKIP_ASM
unsigned int RCMP::AV_SUBTITLE_ARRAY::GetNumberOfSubtitle()
{
    return mNumberOfSubtitle;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SkipWhiteSpace__FPPcPUi);
#ifdef SKIP_ASM
// Skips leading white space in a counted string: advances *text and shortens *length (PSP name).
void SkipWhiteSpace(char** text, unsigned int* length)
{
    unsigned int i;
    char* string = *text;
    for (i = 0; i < *length && isspace(string[i]); i++) {
    }
    *text = string + i;
    *length -= i;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", MyStrCmpi__FPCcT0);
#ifdef SKIP_ASM
static inline int toLower(int c)
{
    if ((_ctype_ + 1)[c] & 1) {
        return c + 0x20;
    }
    return c;
}

// Compares two strings ignoring case (PSP name). Quirk: the differences are
// summed, and once a string ends the raw difference of the last characters is returned.
int MyStrCmpi(const char* lhs, const char* rhs)
{
    int i;
    int diff;
    diff = 0;
    i = 0;
    while (lhs[i] != 0 && rhs[i] != 0) {
        diff += toLower(lhs[i]) - toLower(rhs[i]);
        if (diff != 0) {
            return diff;
        }
        i++;
    }
    return lhs[i] - rhs[i];
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", FindJust__FPcUi);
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
    tJustifyNames names = D_00495290;
    tJustifyValues values = D_004952A8;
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

INCLUDE_ASM("av/cmn/avsubtitle", ReadNumber__FPPcPUiPi);
#ifdef SKIP_ASM
// Parses a decimal number from a text span: the text is temporarily ended at the first tab or newline, converted with
// strtol and the length shortened by the characters read (PSP name). Returns true when a
// number was read.
bool ReadNumber(char** text, unsigned int* length, int* result)
{
    unsigned int i;
    int saved = 9;
    char* end;
    long value;
    for (i = 0; i < *length; i++) {
        unsigned char c = (*text)[i];
        if ((unsigned int)(c - 9) < 2) {
            saved = (signed char)c;
            (*text)[i] = 0;
            break;
        }
    }
    value = strtol(*text, &end, 10);
    *length = *length - (end - *text);
    if (i != *length) {
        (*text)[i] = saved;
    }
    if (end == *text) {
        return false;
    }
    *result = value;
    return true;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", FindFirstCommand__FPPcPUiT0T1UiT1);
#ifdef SKIP_ASM
// Finds the first of several keywords in a text span and moves past it (PSP name): skips leading white space, then for each position tries every keyword in order; on the first match it
// sets the text pointer just after it, shortens the length and reports the keyword index. Without a match (or without
// text) it clears pointer and length and reports 0xFFFFFFFF. The subtitle-file parser uses it.
void FindFirstCommand(char** ps, unsigned int* plen, char** words, unsigned int* lens, unsigned int nwords, unsigned int* outIdx)
{
    char* text = *ps;
    if (text == 0) {
        *ps = 0;
        *plen = 0;
        *outIdx = 0xFFFFFFFF;
        return;
    }
    SkipWhiteSpace(&text, plen);
    for (unsigned int i = 0; i < *plen; i++) {
        for (unsigned int k = 0; k < nwords; k++) {
            unsigned int j;
            for (j = 0; j < lens[k] && i + j < *plen && words[k][j] == text[i + j]; j++) {
            }
            if (j == lens[k]) {
                unsigned int consumed = i + j;
                *ps = text + consumed;
                *plen -= consumed;
                *outIdx = k;
                return;
            }
        }
    }
    *ps = 0;
    *plen = 0;
    *outIdx = 0xFFFFFFFF;
}
#endif

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495260);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495268);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495270);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495278);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495280);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495288);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495290);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004952A8);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004952C0);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004952C8);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004952D8);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004952E0);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004952E8);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004952F0);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004952F8);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495308);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495318);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495320);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495328);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495330);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495338);

INCLUDE_RODATA("av/cmn/avsubtitle", D_00495340);

INCLUDE_ASM("av/cmn/avsubtitle", Init__Q24RCMP17AV_SUBTITLE_ARRAYPvUi);
#ifdef SKIP_ASM
// The row whose values an empty or unreadable cell keeps.
static inline int PreviousRow(int row)
{
    return row - 1 > -1 ? row - 1 : 0;
}

// 96.19%: same behaviour, see docs/problematic_functions.md.
// Reads the subtitles from a tab-separated text. The header row (the first row naming a known column) says which
// column holds which setting; each row after it makes one subtitle, starting as a copy of the one before.
void RCMP::AV_SUBTITLE_ARRAY::Init(void* Data, unsigned int length)
{
    char* text = static_cast<char*>(Data);
    tSubtitleCommands words = D_00495340;
    unsigned int lengths[13];
    int colFrame = -1;
    int colStrID = -1;
    int colWidth = -1;
    int colHeight = -1;
    int colJustifyX = -1;
    int colJustifyY = -1;
    int colShapeIndex = -1;
    int colPosX = -1;
    int colPosY = -1;
    int colA = -1;
    int colR = -1;
    int colG = -1;
    int colB = -1;
    int column;
    unsigned int pos;
    int lineStart;
    int headerRow = -1;
    int rows = 0;
    unsigned int row;
    unsigned int index;

    for (pos = 0; pos < 13; pos++) {
        lengths[pos] = strlen(words.word[pos]);
    }

    char saved = 0;
    lineStart = 1;
    for (pos = 0; pos < length; pos++) {
        if (text[pos] == '\t' || lineStart == 1) {
            lineStart = 0;
            if (headerRow == -1) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                FindFirstCommand(&at, &left, words.word, lengths, 13, &index);
                if (index != 0xFFFFFFFF) {
                    headerRow = rows;
                }
            }
        }
        if (text[pos] == '\n') {
            lineStart = 1;
            rows++;
        }
    }

    if (headerRow == -1) {
        mSubTitle = 0;
        mNumberOfSubtitle = 0;
        return;
    }

    {
        int count = rows - headerRow - 1;
        unsigned int* raw = static_cast<unsigned int*>(
            RCMP::rcmp_sys.Alloc(D_00495260, count * sizeof(RCMP::AV_SUBTITLE) + 0x10, 0, 0, RCMP::rcmp_sys.m_DefaultMemDir));
        int n = count - 1;
        RCMP::AV_SUBTITLE* subtitles = reinterpret_cast<RCMP::AV_SUBTITLE*>(reinterpret_cast<char*>(raw) + 0x10);
        RCMP::AV_SUBTITLE* subtitle = subtitles;
        raw[0] = count;
        while (n != -1) {
            new (subtitle) RCMP::AV_SUBTITLE;
            n--;
            subtitle++;
        }
        mSubTitle = subtitles;
        mNumberOfSubtitle = count;
    }

    column = 0;
    row = 0;
    for (pos = 0; pos < length; pos++) {
        if (text[pos] == '\n') {
            row++;
        }
        if (headerRow == row) {
            break;
        }
    }

    lineStart = 1;
    for (; pos < length; pos++) {
        if (text[pos] == '\t' || lineStart == 1) {
            char* at = text + pos;
            unsigned int left = length - pos;
            lineStart = 0;
            FindFirstCommand(&at, &left, words.word, lengths, 13, &index);
            switch (index) {
                case 0:
                    colFrame = column;
                    break;
                case 1:
                    colStrID = column;
                    break;
                case 2:
                    colPosX = column;
                    break;
                case 3:
                    colPosY = column;
                    break;
                case 4:
                    colWidth = column;
                    break;
                case 5:
                    colHeight = column;
                    break;
                case 6:
                    colJustifyX = column;
                    break;
                case 7:
                    colJustifyY = column;
                    break;
                case 8:
                    colShapeIndex = column;
                    break;
                case 9:
                    colA = column;
                    break;
                case 10:
                    colR = column;
                    break;
                case 11:
                    colG = column;
                    break;
                case 12:
                    colB = column;
                    break;
            }
            column++;
        }
        if (text[pos] == '\n') {
            pos++;
            lineStart = 1;
            break;
        }
    }

    column = 0;
    row = 0;
    while (pos < length) {
        if (text[pos] == '\t' || lineStart == 1) {
            unsigned int len;
            unsigned int end;
            if (lineStart == 0) {
                pos++;
            }
            for (len = 0; pos + len < length; len++) {
                if ((unsigned int)((unsigned char)text[pos + len] - '\t') < 2) {
                    break;
                }
            }
            end = pos + len;
            if (end != length) {
                saved = text[end];
                text[end] = 0;
            }
            lineStart = 0;
            if (column == colFrame) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mFrameNumber;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetFrameNumber(value);
            } else if (column == colStrID) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mStrID;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetStrID(value);
            } else if (column == colWidth) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mWidth;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetWidth(value);
            } else if (column == colHeight) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mHeight;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetHeight(value);
            } else if (column == colJustifyX) {
                RCMP::AV_SUBTITLE::JUSTIFY_ENUM value = FindJust(text + pos, length - pos);
                if (value != -1) {
                    mSubTitle[row].SetJustifyX(value);
                } else {
                    mSubTitle[row].SetJustifyX(mSubTitle[PreviousRow(row)].mJustifyX);
                }
            } else if (column == colJustifyY) {
                RCMP::AV_SUBTITLE::JUSTIFY_ENUM value = FindJust(text + pos, length - pos);
                if (value != -1) {
                    mSubTitle[row].SetJustifyY(value);
                } else {
                    mSubTitle[row].SetJustifyY(mSubTitle[PreviousRow(row)].mJustifyY);
                }
            } else if (column == colShapeIndex) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mShapeIndex;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetShapeIndex(value);
            } else if (column == colPosX) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mPosX;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetPosX(value);
            } else if (column == colPosY) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mPosY;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetPosY(value);
            } else if (column == colA) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mA;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetA(value);
            } else if (column == colR) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mR;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetR(value);
            } else if (column == colG) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mG;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetG(value);
            } else if (column == colB) {
                char* at;
                unsigned int left;
                left = length - pos;
                at = text + pos;
                int value = mSubTitle[PreviousRow(row)].mB;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetB(value);
            }
            column++;
            if (end != length) {
                text[end] = saved;
            }
        } else {
            if (text[pos++] == '\n') {
                row++;
                mSubTitle[row < mNumberOfSubtitle - 1 ? row : mNumberOfSubtitle - 1] = mSubTitle[row - 1];
                column = 0;
                lineStart = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", __Q24RCMP11AV_SUBTITLE);
#ifdef SKIP_ASM
// The default subtitle: at (32, 350), 600 by 50, white, centred both ways, with no string id or frame.
RCMP::AV_SUBTITLE::AV_SUBTITLE()
{
    mPosX = 0x20;
    mPosY = 0x15E;
    mWidth = 0x258;
    mHeight = 0x32;
    mStrID = 0xFFFFFFFF;
    mA = 0xFF;
    mR = 0xFF;
    mG = 0xFF;
    mJustifyX = JUST_CENTER;
    mFrameNumber = 0xFFFFFFFF;
    mB = 0xFF;
    mJustifyY = JUST_CENTER;
    mShapeIndex = 0;
    mTexturePtr = 0;
    mStringPtr = 0;
    mWrapStringPtr = 0;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetPosX__Q24RCMP11AV_SUBTITLEi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetPosX(int PosX)
{
    mPosX = PosX;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetPosY__Q24RCMP11AV_SUBTITLEi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetPosY(int PosY)
{
    mPosY = PosY;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetWidth__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetWidth(unsigned int Width)
{
    mWidth = Width;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetHeight__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetHeight(unsigned int Height)
{
    mHeight = Height;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetStrID__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetStrID(unsigned int StrID)
{
    mStrID = StrID;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetFrameNumber__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetFrameNumber(unsigned int FrameNumber)
{
    mFrameNumber = FrameNumber;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetJustifyX__Q24RCMP11AV_SUBTITLEQ34RCMP11AV_SUBTITLE12JUSTIFY_ENUM);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetJustifyX(JUSTIFY_ENUM Justify)
{
    mJustifyX = Justify;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetJustifyY__Q24RCMP11AV_SUBTITLEQ34RCMP11AV_SUBTITLE12JUSTIFY_ENUM);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetJustifyY(JUSTIFY_ENUM Justify)
{
    mJustifyY = Justify;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetShapeIndex__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetShapeIndex(unsigned int i)
{
    mShapeIndex = i;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetA__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetA(unsigned int a)
{
    mA = a;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetR__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetR(unsigned int r)
{
    mR = r;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetG__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetG(unsigned int g)
{
    mG = g;
}
#endif

INCLUDE_ASM("av/cmn/avsubtitle", SetB__Q24RCMP11AV_SUBTITLEUi);
#ifdef SKIP_ASM
void RCMP::AV_SUBTITLE::SetB(unsigned int b)
{
    mB = b;
}
#endif

INCLUDE_RODATA("av/cmn/avsubtitle", D_004953B8);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004953C0);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004953D8);

INCLUDE_RODATA("av/cmn/avsubtitle", D_004953E8);
#ifdef SKIP_ASM
const char D_004953E8[] = "";
#endif

