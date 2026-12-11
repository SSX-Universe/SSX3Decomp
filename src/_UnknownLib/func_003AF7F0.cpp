#include "common.h"
#include "string.h"
#include "_UnknownLib/avsubtitle.h"
#include "movie/movieplayer.h"

inline void* operator new(unsigned int, void* where) { return where; }

INCLUDE_ASM("_UnknownLib/func_003AF7F0", Init__Q24RCMP17AV_SUBTITLE_ARRAYPvUi);
#ifdef SKIP_ASM
// The column names a header row can use.
struct tSubtitleCommands {
    char* word[13];
};
extern const tSubtitleCommands D_00495340;
extern const char D_00495260[]; // the allocation name

// The row whose values an empty or unreadable cell keeps.
static inline int PreviousRow(int row)
{
    return row - 1 > -1 ? row - 1 : 0;
}

// 86.10%: same behaviour, see docs/problematic_functions.md.
// Reads the subtitles from a tab-separated text. The header row (the first row naming a known column) says which
// column holds which setting; each row after it makes one subtitle, starting as a copy of the one before.
void RCMP::AV_SUBTITLE_ARRAY::Init(void* Data, unsigned int length)
{
    char* text = static_cast<char*>(Data);
    tSubtitleCommands words = D_00495340;
    unsigned int lengths[13];
    int columns[13];
    unsigned int pos;
    unsigned int i;
    int lineStart;
    int headerRow = -1;
    int rows = 0;
    int row;
    int column;
    char saved = 0;

    columns[0] = -1;
    columns[1] = -1;
    columns[2] = -1;
    columns[3] = -1;
    columns[4] = -1;
    columns[5] = -1;
    columns[6] = -1;
    columns[7] = -1;
    columns[8] = -1;
    columns[9] = -1;
    columns[10] = -1;
    columns[11] = -1;
    columns[12] = -1;
    for (i = 0; i < 13; i++) {
        lengths[i] = strlen(words.word[i]);
    }

    lineStart = 1;
    for (pos = 0; pos < length; pos++) {
        char* c = text + pos;
        if (*c == '\t' || lineStart == 1) {
            lineStart = 0;
            if (headerRow == -1) {
                char* at = c;
                unsigned int left = length - pos;
                unsigned int index;
                FindFirstCommand(&at, &left, words.word, lengths, 13, &index);
                if (index != 0xFFFFFFFF) {
                    headerRow = rows;
                }
            }
        }
        if (*c == '\n') {
            lineStart = 1;
            rows++;
        }
    }

    if (headerRow == -1) {
        mNumberOfSubtitle = 0;
        mSubTitle = 0;
        return;
    }

    {
        int count = rows - headerRow - 1;
        int n = count - 1;
        unsigned int* raw = static_cast<unsigned int*>(
            RCMP::rcmp_sys.Alloc(D_00495260, count * sizeof(RCMP::AV_SUBTITLE) + 0x10, 0, 0, RCMP::rcmp_sys.Unknown8));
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
        char* c = text + pos;
        if (*c == '\t' || lineStart == 1) {
            char* at = c;
            unsigned int left = length - pos;
            unsigned int index;
            lineStart = 0;
            FindFirstCommand(&at, &left, words.word, lengths, 13, &index);
            switch (index) {
                case 0:
                    columns[0] = column;
                    break;
                case 1:
                    columns[1] = column;
                    break;
                case 2:
                    columns[7] = column;
                    break;
                case 3:
                    columns[8] = column;
                    break;
                case 4:
                    columns[2] = column;
                    break;
                case 5:
                    columns[3] = column;
                    break;
                case 6:
                    columns[4] = column;
                    break;
                case 7:
                    columns[5] = column;
                    break;
                case 8:
                    columns[6] = column;
                    break;
                case 9:
                    columns[9] = column;
                    break;
                case 10:
                    columns[10] = column;
                    break;
                case 11:
                    columns[11] = column;
                    break;
                case 12:
                    columns[12] = column;
                    break;
            }
            column++;
        }
        if (*c == '\n') {
            pos++;
            lineStart = 1;
            break;
        }
    }

    column = 0;
    row = 0;
    while (pos < length) {
        if (text[pos] == '\t' || lineStart == 1) {
            int next;
            unsigned int end;
            if (lineStart == 0) {
                pos++;
            }
            next = column + 1;
            for (end = pos; end < length; end++) {
                if ((unsigned int)((unsigned char)text[end] - '\t') < 2) {
                    break;
                }
            }
            if (end != length) {
                saved = text[end];
                text[end] = 0;
            }
            lineStart = 0;
            if (column == columns[0]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mFrameNumber;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetFrameNumber(value);
            } else if (column == columns[1]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mStrID;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetStrID(value);
            } else if (column == columns[2]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mWidth;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetWidth(value);
            } else if (column == columns[3]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mHeight;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetHeight(value);
            } else if (column == columns[4]) {
                RCMP::AV_SUBTITLE::JUSTIFY_ENUM value = FindJust(text + pos, length - pos);
                if (value != -1) {
                    mSubTitle[row].SetJustifyX(value);
                } else {
                    mSubTitle[row].SetJustifyX(mSubTitle[PreviousRow(row)].mJustifyX);
                }
            } else if (column == columns[5]) {
                RCMP::AV_SUBTITLE::JUSTIFY_ENUM value = FindJust(text + pos, length - pos);
                if (value != -1) {
                    mSubTitle[row].SetJustifyY(value);
                } else {
                    mSubTitle[row].SetJustifyY(mSubTitle[PreviousRow(row)].mJustifyY);
                }
            } else if (column == columns[6]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mShapeIndex;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetShapeIndex(value);
            } else if (column == columns[7]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mPosX;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetPosX(value);
            } else if (column == columns[8]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mPosY;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetPosY(value);
            } else if (column == columns[9]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mA;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetA(value);
            } else if (column == columns[10]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mR;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetR(value);
            } else if (column == columns[11]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mG;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetG(value);
            } else if (column == columns[12]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = mSubTitle[PreviousRow(row)].mB;
                ReadNumber(&at, &left, &value);
                mSubTitle[row].SetB(value);
            }
            column = next;
            if (end != length) {
                text[end] = saved;
            }
        } else {
            if (text[pos++] == '\n') {
                int last;
                row++;
                last = mNumberOfSubtitle - 1;
                if ((unsigned int)row < (unsigned int)last) {
                    last = row;
                }
                mSubTitle[last] = mSubTitle[row - 1];
                column = 0;
                lineStart = 1;
            }
        }
    }
}
#endif
