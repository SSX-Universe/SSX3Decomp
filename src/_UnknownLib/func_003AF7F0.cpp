#include "common.h"
#include "string.h"
#include "_UnknownLib/tUnknownSubtitle.h"
#include "movie/movieplayer.h"

void func_003B03A8(int* settings, int value);
void func_003B03B0(int* settings, int value);
void func_003B03B8(int* settings, int value);
void func_003B03C0(int* settings, int value);
void func_003B03C8(int* settings, int value);
void func_003B03D0(int* settings, int value);
void func_003B03D8(int* settings, int value);
void func_003B03E0(int* settings, int value);
void func_003B03E8(int* settings, int value);
void func_003B03F0(char* settings, char value);
void func_003B03F8(char* settings, char value);
void func_003B0400(char* settings, char value);
void func_003B0408(char* settings, char value);
unsigned int func_003AF428(char* text, unsigned int length);
bool func_003AF560(char** text, unsigned int* length, int* result);
void func_003AF670(char** text, unsigned int* length, char** words, unsigned int* lengths, unsigned int count,
                   unsigned int* index);

INCLUDE_ASM("_UnknownLib/func_003AF7F0", func_003AF7F0__21tUnknownSubtitleArrayPcUi);
#ifdef SKIP_ASM
// The column names a header row can use.
struct tUnknownSubtitleWords {
    char* word[13];
};
extern const tUnknownSubtitleWords D_00495340;
extern const char D_00495260[]; // the allocation name

// The row whose values an empty or unreadable cell keeps.
static inline int PreviousRow(int row)
{
    return row - 1 > -1 ? row - 1 : 0;
}

// 84.76%: same behaviour, see docs/problematic_functions.md.
// Reads the subtitles from a tab-separated text. The header row (the first row naming a known column) says which
// column holds which setting; each row after it makes one subtitle, starting as a copy of the one before.
void tUnknownSubtitleArray::func_003AF7F0(char* text, unsigned int length)
{
    tUnknownSubtitleWords words = D_00495340;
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
                func_003AF670(&at, &left, words.word, lengths, 13, &index);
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
        Count = 0;
        Subtitles = 0;
        return;
    }

    {
        int count = rows - headerRow - 1;
        int n = count - 1;
        unsigned int* raw = static_cast<unsigned int*>(
            RCMP::rcmp_sys.Alloc(D_00495260, count * sizeof(tUnknownSubtitle) + 0x10, 0, 0, RCMP::rcmp_sys.Unknown8));
        tUnknownSubtitle* subtitles = reinterpret_cast<tUnknownSubtitle*>(reinterpret_cast<char*>(raw) + 0x10);
        tUnknownSubtitle* subtitle = subtitles;
        raw[0] = count;
        while (n != -1) {
            func_003B0340(subtitle);
            n--;
            subtitle++;
        }
        Subtitles = subtitles;
        Count = count;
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
            func_003AF670(&at, &left, words.word, lengths, 13, &index);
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
                int value = Subtitles[PreviousRow(row)].Unknown14;
                func_003AF560(&at, &left, &value);
                func_003B03D0(reinterpret_cast<int*>(&Subtitles[row]), value);
            } else if (column == columns[1]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown10;
                func_003AF560(&at, &left, &value);
                func_003B03C8(reinterpret_cast<int*>(&Subtitles[row]), value);
            } else if (column == columns[2]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown08;
                func_003AF560(&at, &left, &value);
                func_003B03B8(reinterpret_cast<int*>(&Subtitles[row]), value);
            } else if (column == columns[3]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown0C;
                func_003AF560(&at, &left, &value);
                func_003B03C0(reinterpret_cast<int*>(&Subtitles[row]), value);
            } else if (column == columns[4]) {
                int value = func_003AF428(text + pos, length - pos);
                if (value != -1) {
                    func_003B03D8(reinterpret_cast<int*>(&Subtitles[row]), value);
                } else {
                    func_003B03D8(reinterpret_cast<int*>(&Subtitles[row]), Subtitles[PreviousRow(row)].Unknown18);
                }
            } else if (column == columns[5]) {
                int value = func_003AF428(text + pos, length - pos);
                if (value != -1) {
                    func_003B03E0(reinterpret_cast<int*>(&Subtitles[row]), value);
                } else {
                    func_003B03E0(reinterpret_cast<int*>(&Subtitles[row]), Subtitles[PreviousRow(row)].Unknown1C);
                }
            } else if (column == columns[6]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown20;
                func_003AF560(&at, &left, &value);
                func_003B03E8(reinterpret_cast<int*>(&Subtitles[row]), value);
            } else if (column == columns[7]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown00;
                func_003AF560(&at, &left, &value);
                func_003B03A8(reinterpret_cast<int*>(&Subtitles[row]), value);
            } else if (column == columns[8]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown04;
                func_003AF560(&at, &left, &value);
                func_003B03B0(reinterpret_cast<int*>(&Subtitles[row]), value);
            } else if (column == columns[9]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown24;
                func_003AF560(&at, &left, &value);
                func_003B03F0(reinterpret_cast<char*>(&Subtitles[row]), value);
            } else if (column == columns[10]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown25;
                func_003AF560(&at, &left, &value);
                func_003B03F8(reinterpret_cast<char*>(&Subtitles[row]), value);
            } else if (column == columns[11]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown26;
                func_003AF560(&at, &left, &value);
                func_003B0400(reinterpret_cast<char*>(&Subtitles[row]), value);
            } else if (column == columns[12]) {
                char* at = text + pos;
                unsigned int left = length - pos;
                int value = Subtitles[PreviousRow(row)].Unknown27;
                func_003AF560(&at, &left, &value);
                func_003B0408(reinterpret_cast<char*>(&Subtitles[row]), value);
            }
            column = next;
            if (end != length) {
                text[end] = saved;
            }
        } else {
            if (text[pos++] == '\n') {
                int last;
                row++;
                last = Count - 1;
                if ((unsigned int)row < (unsigned int)last) {
                    last = row;
                }
                Subtitles[last] = Subtitles[row - 1];
                column = 0;
                lineStart = 1;
            }
        }
    }
}
#endif
