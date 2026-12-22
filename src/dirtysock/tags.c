#include "common.h"
#include "dirtysock/tags.h"
#include <string.h>
#include <stdio.h>
#include <time.h>

// The leap days from year 0 through the end of year y.
#define LEAPS_THRU_END_OF(y) ((y) / 4 - (y) / 100 + (y) / 400)

// Maps a flag letter to its bit (the inverse of the letters TagFieldSetFlags writes).
extern const int _TagField_aFlagBits[256]; // descriptive name
extern const int _TagField_aMonthDays[2][12]; // the days in each month, of a leap year and of a common year (descriptive name)
extern const unsigned char _TagField_aUpper[256]; // the upper-case form of every character (descriptive name)
// The high and low hex digit of every byte value (unnamed; see docs/unnamed_symbols.md).
extern const unsigned char _TagField_aHexEncodeHi[256]; // descriptive name
extern const unsigned char _TagField_aHexEncodeLo[256]; // descriptive name

INCLUDE_ASM("dirtysock/tags", _ParseNumber);
#ifdef SKIP_ASM
// Parses the decimal digits at data into *number; returns the first character after them.
const unsigned char* _ParseNumber(const unsigned char* data, int* number)
{
    for (*number = 0; *data >= '0' && *data <= '9'; data++) {
        *number = *number * 10 + (*data & 15);
    }
    return data;
}
#endif

INCLUDE_ASM("dirtysock/tags", _SecsToTime);
#ifdef SKIP_ASM
// Splits seconds since 1970 into a calendar time (the day of the week is left alone).
struct tm* _SecsToTime(struct tm* time, unsigned long secs)
{
    unsigned int elapsed = secs;
    int days = elapsed / 86400;
    int rem = elapsed % 86400;
    int year = 1970;
    int yeardays;
    const int* month;

    time->tm_sec = rem % 60;
    rem /= 60;
    time->tm_min = rem % 60;
    time->tm_hour = rem / 60;
    while (days >= (yeardays = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 366 : 365)) {
        int guess = year + days / 366;
        if (guess == year) {
            guess++;
        }
        days -= (guess - year) * 365;
        days += LEAPS_THRU_END_OF(year - 1);
        days -= LEAPS_THRU_END_OF(guess - 1);
        year = guess;
    }
    time->tm_year = year - 1900;
    time->tm_yday = days;
    time->tm_mon = 0;
    for (month = _TagField_aMonthDays[yeardays & 1]; days >= *month; month++) {
        days -= *month;
        time->tm_mon++;
    }
    time->tm_mday = days + 1;
    time->tm_isdst = 0;
    return time;
}
#endif

INCLUDE_ASM("dirtysock/tags", _TimeToSecs);
#ifdef SKIP_ASM
// The seconds since 1970 of a calendar time, found by a binary search over _SecsToTime; 0 if none matches.
unsigned long _TimeToSecs(const struct tm* time)
{
    struct tm guess;
    unsigned int lo = 0;
    unsigned int hi = 0xFFFFFFFF;
    unsigned int mid;
    int diff;

    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        _SecsToTime(&guess, mid);
        if ((diff = guess.tm_year - time->tm_year) == 0 && (diff = guess.tm_mon - time->tm_mon) == 0
            && (diff = guess.tm_mday - time->tm_mday) == 0 && (diff = guess.tm_hour - time->tm_hour) == 0
            && (diff = guess.tm_min - time->tm_min) == 0 && (diff = guess.tm_sec - time->tm_sec) == 0) {
            break;
        }
        if (diff > 0) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return diff == 0 ? mid : 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", _TagFieldReturnZero);
#ifdef SKIP_ASM
int _TagFieldReturnZero()
{
    return 0;
}
#endif

//100%
//https://decomp.me/scratch/fZ4tu
INCLUDE_ASM("dirtysock/tags", _TagFieldNametag);
#ifdef SKIP_ASM
// DirtySDK's static helper _TagFieldNametag (C).
char* _TagFieldNametag(char* message, char* buffer, char* key)
{
    if (key == (char*)0x0) {
        *message = 0;
    }
    else {
        while (*key != 0x0) {
            *buffer = *key;
            key = key + 1;
            buffer = buffer + 1;
        }
        *buffer = '=';
        buffer = buffer + 1;
    }
    return buffer;
}
#endif

INCLUDE_ASM("dirtysock/tags", _TagFieldInsert);
#ifdef SKIP_ASM
extern char _TagField_cDivider; // the field divider
extern const unsigned char _TagField_aCharClass[256]; // the class of each name character: 0 none, 1 '=' and ':', else itself (descriptive name)

// DirtySDK's _TagFieldInsert: puts the "name=value" term field into the record, over a term of the same name or at
// the end; a name starting with '~' is only appended. Returns its length, 0 if it was there already, -1 on failure.
int _TagFieldInsert(char* record, int reclen, const char* field)
{
    unsigned char* rec = (unsigned char*)record;
    unsigned char* cursor;
    unsigned char* start;
    unsigned char* end;
    int n;
    int delta;
    unsigned int recordClass;
    unsigned int fieldClass;
    int old;

    if (rec == 0) {
        return -1;
    }
    if (field == 0 || (unsigned char)*field <= ' ') {
        return -1;
    }
    if (*field == '~') {
        cursor = rec;
        while (*cursor != 0) {
            cursor++;
        }
        if (cursor != rec && cursor[-1] >= 0x20 && cursor[-1] != _TagField_cDivider && cursor < rec + reclen - 1) {
            *cursor++ = _TagField_cDivider;
            *cursor = 0;
        }
        end = cursor;
        start = cursor;
    } else {
        cursor = rec;
        for (;;) {
            if (*cursor == 0) {
                if (cursor != rec && cursor[-1] >= 0x20 && cursor[-1] != _TagField_cDivider && cursor < rec + reclen - 1) {
                    *cursor++ = _TagField_cDivider;
                    *cursor = 0;
                }
                end = cursor;
                start = cursor;
                break;
            }
            if (*cursor <= ' ') {
                cursor++;
                continue;
            }
            if (_TagField_aCharClass[*cursor] == 1) {
                end = cursor;
                start = cursor;
                break;
            }
            recordClass = _TagField_aCharClass[*cursor];
            fieldClass = _TagField_aCharClass[*field];
            n = 0;
            while (recordClass == fieldClass && recordClass >= 2) {
                n++;
                recordClass = _TagField_aCharClass[cursor[n]];
                fieldClass = _TagField_aCharClass[field[n]];
            }
            if (recordClass + fieldClass == 2) {
                end = cursor;
                start = cursor;
                while (*end >= 0x20) {
                    end++;
                }
                if (*end != 0) {
                    end++;
                }
                goto found;
            }
            cursor++;
            while (*cursor >= 0x20) {
                cursor++;
            }
        }
    }
found:
    old = end - cursor;
    n = 0;
    while (field[n] >= 0x20) {
        n++;
    }
    cursor = end;
    n++;
    delta = n - old;
    while (*cursor != 0) {
        cursor++;
    }
    cursor++;
    if (delta > 0 && rec + reclen - cursor < delta) {
        return -1;
    }
    if (delta == 0 && memcmp(start, field, n) == 0) {
        return 0;
    }
    if (delta > 0) {
        memmove(end + delta, end, cursor - end);
    }
    if (delta < 0) {
        memmove(start, start - delta, cursor - (start - delta));
    }
    memcpy(start, field, n);
    if (start[n] == 0 && _TagField_cDivider != '\n') {
        start[n - 1] = 0;
    } else {
        start[n - 1] = _TagField_cDivider;
    }
    return n - 1;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldDivider);
#ifdef SKIP_ASM
// DirtySock's TagFieldDivider: sets the character that separates tag fields and returns the previous one.
extern char _TagField_cDivider;

char TagFieldDivider(char divider)
{
    char old = _TagField_cDivider;
    _TagField_cDivider = divider;
    return old;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldFormat);
#ifdef SKIP_ASM
// DirtySock's TagFieldFormat: normalizes a record in place. Control character runs become the divider up to the
// first lone separator line, a trailing divider becomes a newline or the end, and each later run becomes one newline.
void TagFieldFormat(char* record, unsigned char divider)
{
    unsigned char* dst = (unsigned char*)record;
    unsigned char* start = dst;
    unsigned char* src = dst;
    unsigned char run;

    if (*src != 0) {
        do {
            if (*src < 0x20) {
                *dst++ = divider;
                while (*src != 0 && *src < 0x20) {
                    src++;
                }
                if ((*src == '=' || *src == ':') && src[1] < 0x20) {
                    break;
                }
            } else {
                *dst++ = *src++;
            }
        } while (*src != 0);
    }
    if (dst != start && dst[-1] == divider) {
        dst[-1] = (divider == '\n' || *src != 0) ? '\n' : 0;
    }
    while (*src != 0) {
        if (*src < 0x20) {
            *dst++ = '\n';
            run = *src++;
            while (*src != 0 && *src < 0x20 && *src != run) {
                src++;
            }
        } else {
            *dst++ = *src++;
        }
    }
    *dst = 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldFind);
#ifdef SKIP_ASM
// DirtySock's TagFieldFind: the value text of the named field, 0 if there is none. Each '=' or ':' is a candidate;
// the name before it is compared backwards, ignoring case. A lone separator ends the search.
const char* TagFieldFind(const char* record, const char* name)
{
    const unsigned char* data = (const unsigned char*)record;
    const unsigned char* key = (const unsigned char*)name;
    const unsigned char* last;
    const unsigned char* cursor;
    const unsigned char* src;
    const unsigned char* match;
    long next;
    int c;

    if (data != 0 && *data != 0 && key != 0 && *key != 0) {
        for (last = key; *last != 0; last++) {
        }
        last--;
        for (cursor = data; *cursor != 0; cursor++) {
            if (*cursor == '=' || *cursor == ':') {
                c = cursor[1];
                next = c;
                if ((unsigned char)c < 0x20 && cursor[-1] <= 0x20) {
                    break;
                }
                src = cursor - 1;
                match = last;
                while (src >= data && _TagField_aUpper[*src] == _TagField_aUpper[*match]) {
                    if (match == key) {
                        if (src == data || src[-1] <= 0x20) {
                            return (const char*)(cursor + (((unsigned char)next == ' ') ? 2 : 1));
                        }
                    }
                    src--;
                    match--;
                }
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldFind2);
#ifdef SKIP_ASM
const char* TagFieldFind2(const char* record, const char* prefix, const char* name)
{
    char fullName[256];

    const char* result;
    if (prefix == 0) {
        result = TagFieldFind(record, name);
    } else if (name == 0) {
        result = TagFieldFind(record, prefix);
    } else {
        strcpy(fullName, prefix);
        strcat(fullName, name);
        result = TagFieldFind(record, fullName);
    }
    return result;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
char _TagField_cDivider = 10;
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSkip);
#ifdef SKIP_ASM
const char* TagFieldSkip(const char* record)
{
    const unsigned char* value = (const unsigned char*)(TagFieldFind(record, "~~"));
    if (value) {
        while (*value != 0 && *value <= 0x20) {
            value++;
        }
        if (*value == 0) {
            value = 0;
        }
    }
    return (const char*)(value);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldDelete);
#ifdef SKIP_ASM
// Removes the named field (its whole line) from the record; returns -1 when it isn't there.
int TagFieldDelete(char* record, const char* name)
{
    unsigned char* field = (unsigned char*)TagFieldFind(record, name);
    unsigned char* dst;
    unsigned char* src;
    int curChar;

    if (field == 0) {
        return -1;
    }
    dst = field;
    while (dst != (unsigned char*)record && dst[-1] > ' ') {
        dst--;
    }
    src = field;
    while (*src >= ' ') {
        src++;
    }
    while ((unsigned int)(*src - 1) < 0x1FU) {
        src++;
    }
    curChar = *src;
    if (curChar != 0) {
        do {
            *dst = curChar;
            src++;
            curChar = *src;
            dst++;
        } while (curChar != 0);
    }
    *dst = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldRename);
#ifdef SKIP_ASM
// Renames a field; returns -1 when it is missing or the record has no room.
int TagFieldRename(char* record, int reclen, const char* name, const char* newname)
{
    unsigned char* end = (unsigned char*)TagFieldFind(record, name);
    unsigned char* start;
    unsigned char* scan;
    int diff;

    if (end == 0) {
        return -1;
    }
    if (end[-1] == ' ') {
        end--;
    }
    end--;
    start = end;
    while ((start != (unsigned char*)record) && (start[-1] > 0x20)) {
        start--;
    }
    diff = strlen(newname) - (end - start);
    if (diff < 0) {
        // Never advances: retail spins here once a shorter name meets a non-empty tail.
        while (*end != 0) {
            end[diff] = *end;
        }
        *end = 0;
    }
    if (diff > 0) {
        for (scan = end; *scan != 0; scan++) {
        }
        if (scan - (unsigned char*)record < reclen - diff) {
            return -1;
        }
        while (scan != end) {
            scan[diff] = *scan;
            scan--;
        }
    }
    while (*newname != 0) {
        *start++ = *newname++;
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldDupl);
#ifdef SKIP_ASM
// DirtySock's TagFieldDupl: copies a string into a buffer of the given size, truncating it, and returns the
// number of characters copied.
int TagFieldDupl(char* buffer, int size, const char* string)
{
    int remaining = size;
    while (remaining > 1 && *string != 0) {
        *buffer++ = *string++;
        remaining--;
    }
    if (remaining > 0) {
        *buffer = 0;
    }
    return size - remaining;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldFirst);
#ifdef SKIP_ASM
// DirtySock's TagFieldFirst: copies the name of the record's first field; returns its length.
int TagFieldFirst(const char* record, char* buffer, int buflen)
{
    const unsigned char* data = (const unsigned char*)record;
    const unsigned char* cursor;
    const unsigned char* name;
    int length = 0;

    if (buflen > 0) {
        *buffer = 0;
    }
    if (data == 0 || *data == 0) {
        return 0;
    }
    for (cursor = data; *cursor != 0; cursor++) {
        if (*cursor != '=' && *cursor != ':') {
            continue;
        }
        if (cursor[1] < 0x20 && cursor[-1] <= 0x20) {
            break;
        }
        name = cursor;
        while (name != data && name[-1] > 0x20) {
            name--;
        }
        while (name != cursor && length + 1 < buflen) {
            buffer[length++] = *name++;
        }
        buffer[length] = 0;
        break;
    }
    return length;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetBulk);
#ifdef SKIP_ASM
// Cuts the record at its first '=' or ':' that is followed by a control character (or at its end), then
// appends value as a text block ("=\n" and the text, truncated to fit). Returns -1 when there is no room.
int TagFieldSetBulk(char* record, int reclen, const char* value)
{
    char* cursor = record;
    unsigned char c;
    char* end;
    while ((c = *cursor) != 0) {
        if ((c == '=' || c == ':') && (unsigned char)(cursor[1]) < 0x20) {
            break;
        }
        cursor++;
    }
    *cursor = 0;
    if (value == 0) {
        return 0;
    }
    end = record + reclen - 1;
    if (end - cursor < 5) {
        return -1;
    }
    *cursor++ = '=';
    *cursor++ = '\n';
    while (*value != 0 && cursor != end) {
        *cursor++ = *value++;
    }
    *cursor = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetRecord);
#ifdef SKIP_ASM

// Ends the record's last field with the divider and starts the "~~" record field; returns -1 when there is no
// room.
int TagFieldSetRecord(char* pRecord, int reclen)
{
    unsigned char* record = (unsigned char*)pRecord;
    const char* tag = "~~=\n";
    int result = -1;
    int len;

    for (len = 0; record[len] != 0; len++) {
    }
    if ((len > 0) && (record[len - 1] >= 0x20) && (record[len - 1] != _TagField_cDivider) &&
        (len < reclen - 1)) {
        record[len++] = _TagField_cDivider;
        record[len] = 0;
    }
    if (len + 4 < reclen) {
        while (*tag != 0) {
            record[len++] = *tag++;
        }
        record[len] = 0;
        result = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetNumber);
#ifdef SKIP_ASM
int TagFieldSetNumber(char* record, int reclen, const char* name, int value)
{
    char data[0x120];
    char* end = _TagFieldNametag(record, data, (char*)name);
    unsigned char* digits;

    if (value < 0) {
        *end++ = '-';
        value = -value;
    }
    digits = (unsigned char*)end + 31;
    end[31] = 0;
    while (value > 0) {
        *--digits = (value % 10) + '0';
        value /= 10;
    }
    if (*digits == 0) {
        *--digits = '0';
    }
    do {
        *end++ = *digits++;
    } while (*digits != 0);
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetFlags);
#ifdef SKIP_ASM
// The flag letters are indexed by bit number.
int TagFieldSetFlags(char* record, int reclen, char* name, int value)
{
    char data[0x120];
    char* end = _TagFieldNametag(record, data, name);
    const char* letter = "@ABCDEFGHIJKLMNOPQRSTUVWXYZ0123";
    while (value != 0 && *letter != 0) {
        if (value & 1) {
            *end++ = *letter;
        }
        value >>= 1;
        letter++;
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetAddress);
#ifdef SKIP_ASM
// Sets a field to a dotted address ("a.b.c.d").
int TagFieldSetAddress(char* record, int reclen, char* name, unsigned int addr)
{
    unsigned char quad[4];
    char data[0x120];
    char* end = _TagFieldNametag(record, data, name);
    unsigned char part;
    int i;

    quad[3] = addr;
    addr >>= 8;
    quad[2] = addr;
    addr >>= 8;
    quad[1] = addr;
    addr >>= 8;
    quad[0] = addr;
    for (i = 0; i < 4; i++) {
        part = quad[i];
        if (i > 0) {
            *end++ = '.';
        }
        if (part >= 10) {
            if (part >= 100) {
                *end++ = (part / 100) + '0';
                part %= 100;
            }
            *end++ = (part / 10) + '0';
            part %= 10;
        }
        *end++ = part + '0';
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetToken);
#ifdef SKIP_ASM
int TagFieldSetToken(char* record, int reclen, char* name, int value)
{
    char data[0x120];
    char* end = _TagFieldNametag(record, data, name);
    while (value != 0) {
        if (value > 0x20FFFFFF) {
            *end++ = value >> 24;
        }
        value <<= 8;
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetString);
#ifdef SKIP_ASM
// Sets a field to a text value: quoted when it has a space, with control and special characters as "%xx".
// A null value deletes the field.
int TagFieldSetString(char* record, int reclen, const char* name, const char* value)
{
    char data[0xA00];
    const unsigned char* src = (const unsigned char*)value;
    const unsigned char* scan;
    char* end;
    long escape; /* 64 bits, so the compare's '%' cannot share its register */

    if (src == 0) {
        TagFieldDelete(record, name);
        return 0;
    }
    end = _TagFieldNametag(record, data, (char*)name);
    for (scan = src; (*scan != 0) && (*scan != ' '); scan++) {
    }
    if (*scan == ' ') {
        *end++ = '"';
    }
    escape = '%';
    for (; *src != 0; src++) {
        if ((*src < 0x20) || (*src > 0x7E) || (*src == '=') || (*src == '"') || (*src == ':') || (*src == '%')) {
            *end++ = escape;
            *end++ = _TagField_aHexEncodeHi[*src];
            *end++ = _TagField_aHexEncodeLo[*src];
        } else {
            *end++ = *src;
        }
    }
    if (*scan == ' ') {
        *end++ = '"';
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetBinary);
#ifdef SKIP_ASM

// Sets a field to '$' followed by two hex digits per byte of value.
int TagFieldSetBinary(char* record, int reclen, char* name, const void* value, int length)
{
    char data[0x1100];
    const unsigned char* bytes = (const unsigned char*)(value);
    char* end = _TagFieldNametag(record, data, name);
    *end++ = '$';
    while (length > 0) {
        *end++ = _TagField_aHexEncodeHi[*bytes];
        *end++ = _TagField_aHexEncodeLo[*bytes];
        bytes++;
        length--;
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetStructure);
#ifdef SKIP_ASM
extern const unsigned char _TagField_aCharClass[256]; // nonzero for the characters a string value keeps unescaped (descriptive name)

// DirtySock's TagFieldSetStructure: writes the structure that pattern describes as comma separated values (see
// TagFieldGetStructure).
int TagFieldSetStructure(char* record, int reclen, const char* name, const void* data, int length, const char* pattern)
{
    char field[2560];
    const char* buf = (const char*)data;
    const char* limit;
    char* out;
    int count;
    unsigned int val;
    int c;
    const unsigned char* str;

    val = 0;
    if (length < 0) {
        limit = buf + 65536;
    } else {
        limit = buf + length;
    }
    out = _TagFieldNametag(record, field, (char*)name);
    while (*pattern != 0) {
        char type;
        if (*pattern == '#') {
            for (++pattern; *pattern != 0 && *pattern++ != '=';) {
            }
        }
        c = (unsigned char)*pattern;
        for (count = 0; (unsigned int)(c - '0') < 10; c = (unsigned char)*pattern) {
            pattern++;
            count = count * 10 + (c & 15);
        }
        c = 0;
        str = 0;
        if (*pattern == 'a') {
            if (count != 0) {
                buf += count;
            } else {
                buf += 1;
            }
        }
        type = (char)*(unsigned char*)pattern;
        if (type == 'b') {
            val = *(const unsigned char*)buf;
            c = 2;
            buf += 1;
        }
        if (type == 'w') {
            val = *(const unsigned short*)buf;
            c = 4;
            buf += 2;
        }
        if (type == 'l') {
            val = *(const unsigned int*)buf;
            c = 8;
            buf += 4;
        }
        if (type == 's') {
            str = (const unsigned char*)buf;
            buf += count;
        }
        if (limit < buf) {
            break;
        }
        if (c > 0) {
            char* end;
            char* digit;
            if (val > 0xFFFF0000U) {
                val = -val;
                *out++ = '-';
            }
            end = out + c;
            digit = end;
            *end = 0;
            for (; val != 0; val >>= 4) {
                *--digit = _TagField_aHexEncodeLo[val & 15];
            }
            if (out == digit) {
                out = end;
            } else {
                while (*digit != 0) {
                    *out++ = *digit++;
                }
                *out++ = ',';
            }
        }
        if (str != 0) {
            while (*str != 0) {
                val = *str++;
                if (_TagField_aCharClass[val] != 0) {
                    *out++ = val;
                } else {
                    *out++ = '%';
                    *out++ = _TagField_aHexEncodeHi[val];
                    *out++ = _TagField_aHexEncodeLo[val];
                }
            }
            *out++ = ',';
        }
        ++pattern;
        if (*pattern == '*') {
            --pattern;
        }
    }
    if (out[-1] == ',') {
        do {
            out--;
        } while (out[-1] == ',');
        *out = 0;
    } else {
        *out = 0;
    }
    return _TagFieldInsert(record, reclen, field);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetCrypt);
#ifdef SKIP_ASM

// Sets a field to '$' and the hex of value, each byte mixed with the key and the previous output byte.
int TagFieldSetCrypt(char* record, int reclen, const char* name, const char* key, const char* value)
{
    char data[0x1100];
    const unsigned char* keyBase = (const unsigned char*)key;
    const unsigned char* cursor = (const unsigned char*)value;
    const unsigned char* k;
    unsigned int cipher;
    unsigned int plain;
    char* end;

    if ((keyBase == 0) || (*keyBase == 0)) {
        keyBase = (const unsigned char*)"GS";
    }
    end = _TagFieldNametag(record, data, (char*)name);
    cipher = 0;
    *end++ = '$';
    k = keyBase;
    plain = *(const unsigned char*)value;
    while (plain != 0) {
        unsigned int mix = plain ^ cipher;
        unsigned int kc = *k++;
        cursor++;
        if (*k == 0) {
            k = keyBase;
        }
        cipher = (kc ^ ((mix << 3) | (mix >> 5))) & 0xFF;
        *end++ = _TagField_aHexEncodeHi[cipher];
        *end++ = _TagField_aHexEncodeLo[cipher];
        plain = *cursor;
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetEpoch);
#ifdef SKIP_ASM
int LobbyTime(void);

// Sets a field to a date and time ("y.m.d h:mm:ss"); a time of 0 means now.
int TagFieldSetEpoch(char* record, int reclen, const char* name, unsigned int epoch)
{
    struct tm time;
    char data[0x120];
    struct tm* parts;
    unsigned long secs = epoch;

    if (secs == 0) {
        secs = (unsigned int)LobbyTime();
    }
    parts = _SecsToTime(&time, secs);
    if (parts == 0) {
        return -1;
    }
    sprintf(_TagFieldNametag(record, data, (char*)name), "%d.%d.%d %d:%02d:%02d", parts->tm_year + 1900,
            parts->tm_mon + 1, parts->tm_mday, parts->tm_hour, parts->tm_min, parts->tm_sec);
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetDate);
#ifdef SKIP_ASM
// Sets a field to the given date and time, moved back by offset seconds.
int TagFieldSetDate(char* record, int reclen, const char* name, int year, int month, int day, int hour, int minute,
                    int second, int offset)
{
    struct tm time;
    int secs;

    memset(&time, 0, sizeof(time));
    time.tm_isdst = -1;
    time.tm_year = year - 1900;
    time.tm_mon = month - 1;
    time.tm_mday = day;
    time.tm_hour = hour;
    time.tm_min = minute;
    time.tm_sec = second;
    secs = _TimeToSecs(&time);
    return TagFieldSetEpoch(record, reclen, name, (secs != 0) ? secs - offset : 0);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetPackedDate);
#ifdef SKIP_ASM
// TagFieldSetDate with the date packed as year<<16|month<<8|day and the time as hour<<16|minute<<8|second.
int TagFieldSetPackedDate(char* record, int reclen, const char* name, int date, int clock, int offset)
{
    struct tm time;
    int secs;

    memset(&time, 0, sizeof(time));
    time.tm_isdst = -1;
    time.tm_year = ((unsigned int)date >> 16) - 1900;
    time.tm_mon = ((date >> 8) & 0xFF) - 1;
    time.tm_mday = date & 0xFF;
    time.tm_hour = (clock >> 16) & 0xFF;
    time.tm_min = (clock >> 8) & 0xFF;
    time.tm_sec = clock & 0xFF;
    secs = _TimeToSecs(&time);
    return TagFieldSetEpoch(record, reclen, name, (secs != 0) ? secs - offset : 0);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetCopy);
#ifdef SKIP_ASM
int TagFieldSetCopy(char* record, int reclen, const char* name, const char* source)
{
    const char* field = TagFieldFind(source, name);
    if (field == 0) {
        return 0;
    }
    // Back up to the start of the line, where the name begins.
    while (field != source && (unsigned char)(field[-1]) >= 0x20) {
        field--;
    }
    return _TagFieldInsert(record, reclen, field);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetMerge);
#ifdef SKIP_ASM
// Inserts every "name=value" line of source into the record, up to the "=" or ":" that starts a bulk or record
// field; returns how many were inserted.
int TagFieldSetMerge(char* record, int reclen, const char* source)
{
    int count = 0;
    unsigned char c;

    while ((c = *source) != 0) {
        if (c <= 0x20) {
            source++;
            continue;
        }
        if ((c == '=') || (c == ':')) {
            break;
        }
        if (_TagFieldInsert(record, reclen, source) > 0) {
            ++count;
        }
        while ((unsigned char)*source >= 0x20) {
            source++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldPrintf);
#ifdef SKIP_ASM
#include <stdarg.h>



// DirtySock's TagFieldPrintf: builds a record from a template; white space becomes the divider and %s, %d, %a, %f,
// %e and %r take arguments. Returns the length written.
int TagFieldPrintf(char* buffer, int buflen, const char* format, ...)
{
    va_list args;
    int size;
    unsigned char c;

    va_start(args, format);
    size = buflen;
    c = *format++;
    while (c != 0 && buflen >= 2) {
        if (c <= ' ') {
            *buffer++ = _TagField_cDivider;
            buflen--;
            while (*format != 0 && *format <= ' ') {
                format++;
            }
        } else if (c != '%') {
            *buffer++ = c;
            buflen--;
        } else if (*format != 0) {
            int n = 0;
            c = *format++;
            if (buffer[-1] == '=') {
                buffer--;
                buflen++;
            }
            *buffer = 0;
            if (c == 's') {
                n = TagFieldSetString(buffer, buflen, "", va_arg(args, char*));
            } else if (c == 'd') {
                n = TagFieldSetNumber(buffer, buflen, "", va_arg(args, int));
            } else if (c == 'a') {
                n = TagFieldSetAddress(buffer, buflen, "", va_arg(args, unsigned int));
            } else if (c == 'f') {
                n = TagFieldSetFlags(buffer, buflen, "", va_arg(args, int));
            } else if (c == 'e') {
                n = TagFieldSetEpoch(buffer, buflen, "", va_arg(args, unsigned int));
            } else if (c == 'r') {
                const char* text = va_arg(args, char*);
                while (*text != 0 && buflen > 0) {
                    *buffer++ = *text++;
                    buflen--;
                }
            }
            if (n > 0) {
                buffer += n;
                buflen -= n;
            }
        }
        c = *format++;
    }
    if (buflen > 0) {
        *buffer = 0;
    }
    va_end(args);
    return size - buflen;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetBulk);
#ifdef SKIP_ASM
// 93.8%: same behaviour, see docs/problematic_functions.md.
// Copies the record's bulk text (what follows the "=" or ":" ending a line) into buffer, or defval when there is
// none; returns the bulk text, or null.
const char* TagFieldGetBulk(const char* record, const char* name, char* buffer, int buflen, const char* defval)
{
    int i;
    unsigned char* cursor = (unsigned char*)record;
    while (*cursor != 0) {
        if ((*cursor == '=' || *cursor == ':') && cursor[1] < 0x20) {
            if (cursor[1] == 0)
                break;
            cursor += 2;
            if (buffer != 0) {
                buflen--;
                for (i = 0; i < buflen && cursor[i] != 0; i++)
                    buffer[i] = cursor[i];
                buffer[i] = 0;
            }
            return (const char*)cursor;
        }
        cursor++;
    }
    if (buffer != 0 && defval != 0) {
        buflen--;
        for (i = 0; i < buflen && defval[i] != 0; i++)
            buffer[i] = defval[i];
        buffer[i] = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetNumber);
#ifdef SKIP_ASM
int TagFieldGetNumber(const char* data, int defval)
{
    int sign;
    int value;
    if (!data) {
        return defval;
    }
    sign = 1;
    if (*data == '+') {
        data++;
    } else if (*data == '-') {
        data++;
        sign = -1;
    }
    value = 0;
    while (*data >= '0' && *data <= '9') {
        value = value * 10 + (*data++ & 15);
    }
    return sign * value;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetFlags);
#ifdef SKIP_ASM

int TagFieldGetFlags(const char* data, int defval)
{
    if (data) {
        int flags = 0;
        int bit;
        while ((bit = _TagField_aFlagBits[*data]) != 0) {
            flags |= bit;
            data++;
        }
        defval = flags;
    }
    return defval;
}
#endif

//56.50%
//https://decomp.me/scratch/98Kir
INCLUDE_ASM("dirtysock/tags", TagFieldGetAddress);
#ifdef SKIP_ASM
int TagFieldGetAddress(const char* data, int defval)
{
    unsigned int addr = 0;
    if (data == 0) {
        return defval;
    }
    for (;; data++) {
        if (*data >= '0' && *data <= '9') {
            addr = (addr & 0xFFFFFF00) | ((addr & 0xFF) * 10 + (*data & 15));
        } else if (*data == '.') {
            addr <<= 8;
        } else {
            break;
        }
    }
    return addr;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetToken);
#ifdef SKIP_ASM
// Packs up to four printable characters of a field value into a four-character token, space padded. Returns
// defval if the value does not start with a printable character.
int TagFieldGetToken(const char* data, int defval)
{
    int token;
    if (data == 0 || *data <= ' ' || *data >= 127) {
        return defval;
    }
    for (token = 0x20202020; token < 0x20FFFFFF && *data > ' ' && *data < 127; data++) {
        token = (token << 8) | *data;
    }
    return token;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetDelim);
#ifdef SKIP_ASM
extern const unsigned char _TagField_aHexDecodeHi[256]; // the high and low half of a byte for each hex digit character (descriptive name)
extern const unsigned char _TagField_aHexDecodeLo[256]; // descriptive name

// DirtySock's TagFieldGetDelim: TagFieldGetString for the index'th item of a value split by delim.
int TagFieldGetDelim(const char* data, char* buffer, int buflen, const char* defval, int index, int delim)
{
    int size;
    unsigned char quote;
    const unsigned char* cursor;

    if (data != 0) {
        if (*data == '"' || *data == '\'') {
            quote = *data++;
        } else {
            quote = 0;
        }
        for (; index > 0; --index) {
            for (;;) {
                char c = *data;
                if (c == quote || c < ' ' || c == delim) {
                    break;
                }
                ++data;
            }
            if (*data++ != delim) {
                data = 0;
                break;
            }
        }
    }
    if (data == 0) {
        if (defval == 0) {
            return -1;
        }
        if (buffer == 0) {
            return strlen(defval);
        }
        for (size = 1; size < buflen && *defval != 0; ++size) {
            *buffer++ = *defval++;
        }
        *buffer = 0;
        return size - 1;
    }
    if (buffer == 0) {
        cursor = (const unsigned char*)data;
        for (size = 0; *cursor != quote && *cursor >= ' ' && *cursor != delim; ++size) {
            if (cursor[0] == '%' && cursor[1] >= ' ' && cursor[2] >= ' ') {
                cursor += 2;
            }
            ++cursor;
        }
        return size;
    }
    if (buflen <= 0) {
        return -1;
    }
    cursor = (const unsigned char*)data;
    for (size = 1; size < buflen && *cursor != quote && *cursor >= ' ' && *cursor != delim;) {
        if (cursor[0] == '%' && cursor[1] == '%') {
            *buffer++ = '%';
            cursor += 2;
            ++size;
        } else if (cursor[0] == '%' && cursor[1] >= ' ' && cursor[2] >= ' ') {
            ++size;
            *buffer++ = _TagField_aHexDecodeHi[cursor[1]] | _TagField_aHexDecodeLo[cursor[2]];
            cursor += 3;
        } else {
            ++size;
            *buffer++ = *cursor++;
        }
    }
    *buffer = 0;
    return size - 1;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetString);
#ifdef SKIP_ASM
extern const unsigned char _TagField_aHexDecodeHi[256]; // the high and low half of a byte for each hex digit character (descriptive name)
extern const unsigned char _TagField_aHexDecodeLo[256]; // descriptive name

// DirtySock's TagFieldGetString: copies a field value (quoted or not, with %xx escapes) into buffer, or defval when
// there is no field. With no buffer, returns the length.
int TagFieldGetString(const char* data, char* buffer, int buflen, const char* defval)
{
    int size;
    unsigned char quote;
    const unsigned char* cursor;

    if (data == 0) {
        if (defval == 0) {
            return -1;
        }
        if (buffer == 0) {
            return strlen(defval);
        }
        for (size = 1; size < buflen && *defval != 0; ++size) {
            *buffer++ = *defval++;
        }
        *buffer = 0;
        return size - 1;
    }
    if (*data == '"' || *data == '\'') {
        quote = *data++;
    } else {
        quote = 0;
    }
    if (buffer == 0) {
        cursor = (const unsigned char*)data;
        for (size = 0; *cursor != quote && *cursor >= ' '; ++size) {
            if (cursor[0] == '%' && cursor[1] >= ' ' && cursor[2] >= ' ') {
                cursor += 2;
            }
            ++cursor;
        }
        return size;
    }
    if (buflen <= 0) {
        return -1;
    }
    cursor = (const unsigned char*)data;
    for (size = 1; size < buflen && *cursor != quote && *cursor >= ' ';) {
        if (cursor[0] == '%' && cursor[1] == '%') {
            *buffer++ = '%';
            cursor += 2;
            ++size;
        } else if (cursor[0] == '%' && cursor[1] >= ' ' && cursor[2] >= ' ') {
            ++size;
            *buffer++ = _TagField_aHexDecodeHi[cursor[1]] | _TagField_aHexDecodeLo[cursor[2]];
            cursor += 3;
        } else {
            ++size;
            *buffer++ = *cursor++;
        }
    }
    *buffer = 0;
    return size - 1;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetBinary);
#ifdef SKIP_ASM
extern const unsigned char _TagField_aHexDecodeHi[256]; // the high nibble each hex digit character stands for (descriptive name)
extern const unsigned char _TagField_aHexDecodeLo[256]; // the low nibble (descriptive name)

// Reads a "$" hex field into buffer (at most buflen bytes); with no buffer, returns how many bytes it holds.
// Returns -1 when the field is missing or not hex.
int TagFieldGetBinary(const char* data, void* buffer, int buflen)
{
    const unsigned char* src;
    unsigned char* dst = (unsigned char*)buffer;
    int count;

    if ((data == 0) || (*data != '$')) {
        return -1;
    }
    if (dst == 0) {
        count = 0;
        for (src = (const unsigned char*)data + 1; (src[0] >= '0') && (src[1] >= '0'); src += 2) {
            count++;
        }
        return count;
    }
    if (buflen <= 0) {
        return -1;
    }
    src = (const unsigned char*)data + 1;
    for (count = 0; (count < buflen) && (src[0] >= '0') && (src[1] >= '0'); count++) {
        *dst++ = _TagField_aHexDecodeHi[src[0]] | _TagField_aHexDecodeLo[src[1]];
        src += 2;
    }
    return count;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetStructure);
#ifdef SKIP_ASM
extern const unsigned char _TagField_aHexDecodeHi[256]; // the high and low half of a byte for each hex digit character (descriptive name)
extern const unsigned char _TagField_aHexDecodeLo[256]; // descriptive name

// DirtySock's TagFieldGetStructure: reads comma separated values into the structure that pattern describes ('a' skips,
// 'b', 'w', 'l' are hex numbers, 's' a string; a count before a letter, '*' repeats). Returns the bytes covered.
int TagFieldGetStructure(const char* data, void* buf, int length, const char* pattern)
{
    int count;
    int size;
    int sign;
    unsigned int value;
    char* out = (char*)buf;
    char* limit;
    char scratch[1024];

    if (length < 0) {
        limit = out + 65535;
    } else {
        limit = out + length;
    }
    if (data == 0) {
        data = "";
    }
    if (out == 0) {
        out = (char*)(buf = scratch);
    }
    while (*pattern != 0) {
        if (*pattern == '#') {
            for (++pattern; *pattern != 0 && *pattern++ != '=';) {
            }
        }
        for (count = 0; *pattern >= '0' && *pattern <= '9'; ++pattern) {
            count = count * 10 + (*pattern & 15);
        }
        if (*pattern == 'a') {
            if (count != 0) {
                out += count;
            } else {
                out += 1;
            }
        }
        size = 0;
        if (*pattern == 'b') {
            size = 2;
        }
        if (*pattern == 'w') {
            size = 4;
        }
        if (*pattern == 'l') {
            size = 8;
        }
        if (size > 0) {
            sign = *data;
            if (sign == '-') {
                ++data;
            }
            for (value = 0; size > 0 && *data >= '0'; --size) {
                value = (value << 4) | _TagField_aHexDecodeLo[*data++];
            }
            if (size > 0 && *data == ',') {
                ++data;
            }
            if (sign == '-') {
                value = -value;
            }
            if (*pattern == 'b') {
                *out++ = value;
            }
            if (*pattern == 'w') {
                *(short*)out = value;
                out += 2;
            }
            if (*pattern == 'l') {
                *(int*)out = value;
                out += 4;
            }
        }
        if (*pattern == 's' && count > 0) {
            for (size = 0; (*data >= '0' || *data == '%') && size + 1 < count; ++size) {
                if (*data == '%') {
                    out[size] = _TagField_aHexDecodeHi[data[1]] | _TagField_aHexDecodeLo[data[2]];
                    data += 3;
                } else {
                    out[size] = *data++;
                }
            }
            for (; size < count; ++size) {
                out[size] = 0;
            }
            if (*data == ',') {
                ++data;
            }
            out += size;
        }
        if (out >= limit) {
            break;
        }
        ++pattern;
        if (*pattern == '*') {
            --pattern;
        }
    }
    return out - (char*)buf;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetCrypt);
#ifdef SKIP_ASM
// The default key and the hex digit tables are declared with the functions above.

int TagFieldGetString(const char* data, char* buffer, int buflen, const char* defval);

// DirtySock's TagFieldGetCrypt: reads a "$" field of key-encrypted hex bytes; other fields are read as text. With no
// buffer, returns the length.
int TagFieldGetCrypt(const char* data, char* buffer, int buflen, const unsigned char* key, const char* defval)
{
    int count;
    const unsigned char* cursor;
    const unsigned char* base = key;
    const unsigned char* k;
    int prev;

    if (data == 0) {
        return -1;
    }
    if (*data != '$') {
        return TagFieldGetString(data, buffer, buflen, defval);
    }
    if (base == 0 || *base == 0) {
        base = (const unsigned char*)"GS";
    }
    if (buffer == 0) {
        for (count = 0, cursor = (const unsigned char*)data + 1; cursor[0] >= '0' && cursor[1] >= '0'; count++) {
            cursor += 2;
        }
        return count;
    }
    count = 1;
    if (buflen <= 0) {
        return -1;
    }
    cursor = (const unsigned char*)data + 1;
    k = base;
    prev = 0;
    for (; count < buflen && cursor[0] >= '0' && cursor[1] >= '0'; count++) {
        unsigned int decoded = *k ^ (_TagField_aHexDecodeHi[cursor[0]] | _TagField_aHexDecodeLo[cursor[1]]);
        int hi;
        int lo;
        if (*++k == 0) {
            k = base;
        }
        *buffer++ = ((decoded << 5) | (decoded >> 3)) ^ prev;
        hi = _TagField_aHexDecodeHi[cursor[0]];
        lo = _TagField_aHexDecodeLo[cursor[1]];
        prev = lo | hi;
        cursor += 2;
    }
    *buffer = 0;
    return count - 1;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetEpoch);
#ifdef SKIP_ASM
extern const unsigned char _TagField_aHexDecodeLo[256]; // the low half of a byte for each hex digit character (descriptive name)

// DirtySock's TagFieldGetEpoch: a time in seconds since 1970, from "$" hex, a number or "year.month.day h:m:s".
// With nothing to parse it gives defval, or the current time.
int TagFieldGetEpoch(const char* data, int defval)
{
    struct tm time;
    int value;
    unsigned int result = 0;

    if (data != 0) {
        if (*data == '$') {
            for (++data; *data >= '0'; ++data) {
                result = (result << 4) | _TagField_aHexDecodeLo[*data];
            }
        } else if (*data >= '0' && *data <= '9') {
            const char* end = (const char*)_ParseNumber((const unsigned char*)data, &value);
            if (*end <= ' ') {
                result = value;
            } else if (*data >= '0' && *data <= '9') {
                memset(&time, 0, sizeof(time));
                time.tm_isdst = -1;
                data = (const char*)_ParseNumber((const unsigned char*)data, &time.tm_year);
                if ((unsigned char)(*data - '-') <= 1) {
                    data++;
                }
                data = (const char*)_ParseNumber((const unsigned char*)data, &time.tm_mon);
                if ((unsigned char)(*data - '-') <= 1) {
                    data++;
                }
                data = (const char*)_ParseNumber((const unsigned char*)data, &time.tm_mday);
                if (*data == ' ') {
                    data++;
                }
                data = (const char*)_ParseNumber((const unsigned char*)data, &time.tm_hour);
                if (*data == ':') {
                    data++;
                }
                data = (const char*)_ParseNumber((const unsigned char*)data, &time.tm_min);
                if (*data == ':') {
                    data++;
                }
                data = (const char*)_ParseNumber((const unsigned char*)data, &time.tm_sec);
                if (time.tm_year < 1970 || time.tm_year > 2099 || time.tm_mon < 1 || time.tm_mon > 12 || time.tm_mday < 1 || time.tm_mday > 31) {
                    time.tm_year = 0;
                }
                if (time.tm_hour < 0 || time.tm_hour > 23 || time.tm_min < 0 || time.tm_min > 59 || time.tm_sec < 0 || time.tm_sec > 61) {
                    time.tm_year = 0;
                }
                if (time.tm_year != 0) {
                    time.tm_year -= 1900;
                    time.tm_mon -= 1;
                    result = _TimeToSecs(&time);
                }
            }
        }
    }
    if (result == 0) {
        result = defval;
        if (result == 0) {
            result = LobbyTime();
        }
    }
    return result;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetDate);
#ifdef SKIP_ASM
int TagFieldGetDate(const char* data, int* year, int* month, int* day, int* hour, int* minute, int* second,
                    int offset)
{
    struct tm time;
    struct tm* parts;
    unsigned int secs = TagFieldGetEpoch(data, 1);

    if (secs < 2) {
        return -1;
    }
    parts = _SecsToTime(&time, secs + offset);
    if (parts == 0) {
        return -1;
    }
    if (year != 0) {
        *year = parts->tm_year + 1900;
    }
    if (month != 0) {
        *month = parts->tm_mon + 1;
    }
    if (day != 0) {
        *day = parts->tm_mday;
    }
    if (hour != 0) {
        *hour = parts->tm_hour;
    }
    if (minute != 0) {
        *minute = parts->tm_min;
    }
    if (second != 0) {
        *second = parts->tm_sec;
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetPackedDate);
#ifdef SKIP_ASM
// Reads a date field (moved by offset seconds) into packed year<<16|month<<8|day and hour<<16|minute<<8|second.
int TagFieldGetPackedDate(const char* data, int* date, int* clock, int offset)
{
    struct tm time;
    struct tm* parts;
    unsigned int secs = TagFieldGetEpoch(data, 1);

    if (secs < 2) {
        return -1;
    }
    parts = _SecsToTime(&time, secs + offset);
    if (parts == 0) {
        return -1;
    }
    if (date != 0) {
        *date = ((parts->tm_year + 1900) << 16) | ((parts->tm_mon + 1) << 8) | parts->tm_mday;
    }
    if (clock != 0) {
        *clock = (parts->tm_hour << 16) | (parts->tm_min << 8) | parts->tm_sec;
    }
    return 0;
}
#endif

INCLUDE_RODATA("dirtysock/tags", _TagField_aHexEncodeHi);
#ifdef SKIP_ASM
const unsigned char _TagField_aHexEncodeHi[256] = {48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 53, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 54, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 97, 98, 98, 98, 98, 98, 98, 98, 98, 98, 98, 98, 98, 98, 98, 98, 98, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 101, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102, 102}; // descriptive name
#endif

INCLUDE_RODATA("dirtysock/tags", _TagField_aHexEncodeLo);
#ifdef SKIP_ASM
const unsigned char _TagField_aHexEncodeLo[256] = {48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102}; // descriptive name
#endif

INCLUDE_RODATA("dirtysock/tags", _TagField_aHexDecodeHi);
#ifdef SKIP_ASM
const unsigned char _TagField_aHexDecodeHi[256] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 32, 48, 64, 80, 96, 112, 128, 144, 0, 0, 0, 0, 0, 0, 0, 160, 176, 192, 208, 224, 240, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 160, 176, 192, 208, 224, 240, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // descriptive name
#endif

INCLUDE_RODATA("dirtysock/tags", _TagField_aHexDecodeLo);
#ifdef SKIP_ASM
const unsigned char _TagField_aHexDecodeLo[256] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0, 0, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // descriptive name
#endif

INCLUDE_RODATA("dirtysock/tags", _TagField_aUpper);
#ifdef SKIP_ASM
const unsigned char _TagField_aUpper[256] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255}; // descriptive name
#endif

INCLUDE_RODATA("dirtysock/tags", _TagField_aCharClass);
#ifdef SKIP_ASM
const unsigned char _TagField_aCharClass[256] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 1, 0, 0, 1, 0, 0, 0, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 0, 0, 0, 0, 95, 0, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // descriptive name
#endif

INCLUDE_RODATA("dirtysock/tags", D_004965C0);

INCLUDE_RODATA("dirtysock/tags", _TagField_aFlagBits);
#ifdef SKIP_ASM
const int _TagField_aFlagBits[256] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0x8000000, 0x10000000, 0x20000000, 0x40000000, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0, 0, 0, 0, 0,
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
}; // descriptive name
#endif

INCLUDE_RODATA("dirtysock/tags", _TagField_aMonthDays);
#ifdef SKIP_ASM
const int _TagField_aMonthDays[2][12] = {
    {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
    {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
}; // descriptive name
#endif

INCLUDE_RODATA("dirtysock/tags", D_00496A40);

INCLUDE_ASM("dirtysock/tags", TagFieldCmpString);
#ifdef SKIP_ASM
// Compares a field value with a string, ignoring case. Either may be quoted with " or '; an unquoted one ends
// at its first control character. Returns 0 when they match, -1 when data is null or empty.
int TagFieldCmpString(const char* data, const char* string)
{
    unsigned int quote1;
    unsigned int quote2;
    unsigned int c1;
    unsigned int c2;

    if (data == 0 || *data == 0) {
        return -1;
    }
    quote1 = (*data == '"' || *data == '\'') ? *(const unsigned char*)data++ : 0;
    quote2 = (*string == '"' || *string == '\'') ? *(const unsigned char*)string++ : 0;
    do {
        c1 = _TagField_aUpper[*data++];
        if (c1 == quote1 || (c1 < ' ' && quote1 == 0)) {
            c1 = 0;
        }
        c2 = _TagField_aUpper[*string++];
        if (c2 == quote2 || (c2 < ' ' && quote2 == 0)) {
            c2 = 0;
        }
    } while (c1 == c2 && c1 != 0);
    return c1 - c2;
}
#endif
