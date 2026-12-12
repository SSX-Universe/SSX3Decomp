// File name: the July 17 prototype files cBXString's copy-constructor asserts under
// d:/ssx/code/source/bx/bxstring.cpp (and the class header as ../source/bx/bxstring.h).
#include "common.h"
#include "bx/bxstring.h"
#include "bx/memman.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

INCLUDE_ASM("bx/bxstring", __9cBXStringRC9cBXString);
#ifdef SKIP_ASM
cBXString::cBXString(const cBXString& other)
{
    if (other.getData()->NumRefs >= 0) {
        Str = other.Str;
        getData()->NumRefs++;
    } else {
        init();
        *this = other.Str;
    }
}
#endif

INCLUDE_ASM("bx/bxstring", allocBuffer__9cBXStringi);
#ifdef SKIP_ASM
// Gives the string a new, unshared buffer that holds length characters.
void cBXString::allocBuffer(int length)
{
    if (length == 0) {
        init();
    } else {
        tStringData* data = reinterpret_cast<tStringData*>(
            new ("cStringData", 0x20000000, 0) char[length + 1 + sizeof(tStringData)]);
        data->NumRefs = 1;
        data->data()[length] = '\0';
        data->DataLength = length;
        data->AllocLength = length;
        Str = data->data();
    }
}
#endif

INCLUDE_ASM("bx/bxstring", release__9cBXString);
#ifdef SKIP_ASM
// Drops this string's reference to its buffer and leaves it empty. Retail tests against the empty literal.
void cBXString::release()
{
    if (Str != "") {
        if (--getData()->NumRefs == 0) {
            delete[] (char*)getData();
        }
        init();
    }
}
#endif

INCLUDE_ASM("bx/bxstring", copyBeforeWrite__9cBXString);
#ifdef SKIP_ASM
// Gives the string its own copy of the characters if it shares them.
void cBXString::copyBeforeWrite()
{
    int old = (int)Str;
    if (getNumRefsAt(old) > 1) {
        release();
        allocBuffer(getDataLengthAt(old));
        memcpy(Str, (const char*)old, getDataLengthAt(old) + 1);
    }
}
#endif

INCLUDE_ASM("bx/bxstring", allocBeforeWrite__9cBXStringi);
#ifdef SKIP_ASM
// Gives the string a buffer of its own that holds at least length characters.
void cBXString::allocBeforeWrite(int length)
{
    if (getData()->NumRefs > 1 || getAllocLength() < length) {
        release();
        allocBuffer(length);
    }
}
#endif

INCLUDE_ASM("bx/bxstring", allocCopy__C9cBXStringR9cBXStringiii);
#ifdef SKIP_ASM
// Makes dest a copy of copyLength characters from copyIndex, with room for extraLength more.
void cBXString::allocCopy(cBXString& dest, int copyLength, int copyIndex, int extraLength) const
{
    int length = copyLength + extraLength;
    if (length == 0) {
        dest.init();
    } else {
        dest.allocBuffer(length);
        memcpy(dest.Str, Str + copyIndex, copyLength);
    }
}
#endif

INCLUDE_ASM("bx/bxstring", _$_9cBXString);
#ifdef SKIP_ASM
cBXString::~cBXString()
{
    if (Str != "") {
        if (--getData()->NumRefs <= 0) {
            delete[] reinterpret_cast<char*>(getData());
        }
    }
}
#endif

INCLUDE_ASM("bx/bxstring", __9cBXStringPCc);
#ifdef SKIP_ASM
cBXString::cBXString(const char* str)
{
    init();
    int length = str ? strlen(str) : 0;
    if (length) {
        allocBuffer(length);
        memcpy(Str, str, length);
    }
}
#endif

INCLUDE_ASM("bx/bxstring", __9cBXStringPCcUi);
#ifdef SKIP_ASM
// At most length characters of str.
cBXString::cBXString(const char* str, unsigned int length)
{
    init();
    if (!(length < strlen(str))) {
        length = strlen(str);
    }
    if (length) {
        allocBuffer(length);
        memcpy(Str, str, length);
    }
}
#endif

INCLUDE_ASM("bx/bxstring", assignCopy__9cBXStringiPCc);
#ifdef SKIP_ASM
// Replaces the characters with the first length characters of str. Retail tests against the empty literal.
void cBXString::assignCopy(int length, const char* str)
{
    allocBeforeWrite(length);
    if (Str != "") {
        memcpy(Str, str, length);
        getData()->DataLength = length;
        Str[length] = '\0';
    }
}
#endif

INCLUDE_ASM("bx/bxstring", __as__9cBXStringRC9cBXString);
#ifdef SKIP_ASM
// Shares the other buffer, or copies the characters when either buffer must not be shared. Retail tests
// against the empty literal.
const cBXString& cBXString::operator=(const cBXString& other)
{
    if (Str != other.Str) {
        if ((getData()->NumRefs < 0 && Str != "") || other.getData()->NumRefs < 0) {
            assignCopy(other.length(), other.Str);
        } else {
            release();
            Str = other.Str;
            getData()->NumRefs++;
        }
    }
    return *this;
}
#endif

INCLUDE_ASM("bx/bxstring", __as__9cBXStringPCc);
#ifdef SKIP_ASM
const cBXString& cBXString::operator=(const char* str)
{
    assignCopy(str ? strlen(str) : 0, str);
    return *this;
}
#endif

INCLUDE_ASM("bx/bxstring", concatCopy__9cBXStringiPCciT2);
#ifdef SKIP_ASM
// Builds a new buffer from length1 characters of str1 followed by length2 characters of str2.
void cBXString::concatCopy(int length1, const char* str1, int length2, const char* str2)
{
    int length = length1 + length2;
    if (length != 0) {
        allocBuffer(length);
        memcpy(Str, str1, length1);
        memcpy(Str + length1, str2, length2);
    }
}
#endif

INCLUDE_ASM("bx/bxstring", __pl__FRC9cBXStringT0);
#ifdef SKIP_ASM
cBXString operator+(const cBXString& string1, const cBXString& string2)
{
    cBXString result;
    result.concatCopy(string1.length(), string1, string2.length(), string2);
    return result;
}
#endif

INCLUDE_ASM("bx/bxstring", __pl__FRC9cBXStringPCc);
#ifdef SKIP_ASM
// A null C string counts as empty.
cBXString operator+(const cBXString& string, const char* str)
{
    cBXString result;
    int length;
    const int& count = string.getData()->DataLength; // bound before strlen, as in retail
    if (str != 0) {
        length = strlen(str);
    } else {
        length = 0;
    }
    result.concatCopy(count, string, length, str);
    return result;
}
#endif

INCLUDE_ASM("bx/bxstring", __pl__FPCcRC9cBXString);
#ifdef SKIP_ASM
// A null C string counts as empty.
cBXString operator+(const char* str, const cBXString& string)
{
    cBXString result;
    int length;
    if (str != 0) {
        length = strlen(str);
    } else {
        length = 0;
    }
    result.concatCopy(length, str, string.length(), string);
    return result;
}
#endif

INCLUDE_ASM("bx/bxstring", __pl__FRC9cBXStringc);
#ifdef SKIP_ASM
cBXString operator+(const cBXString& string, char ch)
{
    cBXString result;
    result.concatCopy(string.length(), string, 1, &ch);
    return result;
}
#endif

INCLUDE_ASM("bx/bxstring", __pl__FcRC9cBXString);
#ifdef SKIP_ASM
cBXString operator+(char ch, const cBXString& string)
{
    cBXString result;
    result.concatCopy(1, &ch, string.length(), string);
    return result;
}
#endif

INCLUDE_ASM("bx/bxstring", concatInPlace__9cBXStringiPCc);
#ifdef SKIP_ASM
// Appends count characters of str, moving to a new buffer when this one is shared or too small.
void cBXString::concatInPlace(int count, const char* str)
{
    tStringData* data = getData();
    if (data->NumRefs > 1 || data->DataLength + count > data->AllocLength) {
        cBXString old(*this);
        int oldStr = (int)Str;
        release();
        concatCopy(getDataLengthAt(oldStr), reinterpret_cast<const char*>(oldStr), count, str);
    } else {
        memcpy(Str + reinterpret_cast<tStringData*>(Str)[-1].DataLength, str, count);
        reinterpret_cast<tStringData*>(Str)[-1].DataLength += count;
        Str[length()] = 0;
    }
}
#endif

//94.09%
//https://decomp.me/scratch/4rHwX
INCLUDE_ASM("bx/bxstring", __apl__9cBXStringPCc);
#ifdef SKIP_ASM
// Appends a C string; a null string appends nothing.
const cBXString& cBXString::operator+=(const char* str)
{
    int length;
    if (str != 0) {
        length = strlen(str);
    } else {
        length = 0;
    }
    concatInPlace(length, str);
    return *this;
}
#endif

INCLUDE_ASM("bx/bxstring", __apl__9cBXStringc);
#ifdef SKIP_ASM
const cBXString& cBXString::operator+=(char ch)
{
    concatInPlace(1, &ch);
    return *this;
}
#endif

INCLUDE_ASM("bx/bxstring", __apl__9cBXStringRC9cBXString);
#ifdef SKIP_ASM
const cBXString& cBXString::operator+=(const cBXString& string)
{
    concatInPlace(string.length(), string);
    return *this;
}
#endif

INCLUDE_ASM("bx/bxstring", getBuffer__9cBXStringi);
#ifdef SKIP_ASM
// A writable buffer for at least length characters that this string doesn't share.
char* cBXString::getBuffer(int length)
{
    if (getData()->NumRefs > 1 || getAllocLength() < length) {
        cBXString old(*this);
        int oldLength = old.length();
        release();
        allocBuffer(oldLength >? length);
        memcpy(Str, old.Str, oldLength);
        getData()->DataLength = oldLength;
        Str[oldLength] = 0;
    }
    return Str;
}
#endif

INCLUDE_ASM("bx/bxstring", releaseBuffer__9cBXStringi);
#ifdef SKIP_ASM
// Sets the length after the characters were written directly; -1 measures them. Retail tests against the empty literal.
void cBXString::releaseBuffer(int length)
{
    copyBeforeWrite();
    if (length == -1)
    {
        length = strlen(Str);
    }
    if (Str != "")
    {
        getData()->DataLength = length;
        Str[length] = 0;
    }
}
#endif

INCLUDE_ASM("bx/bxstring", getBufferSetLength__9cBXStringi);
#ifdef SKIP_ASM
char* cBXString::getBufferSetLength(int length)
{
    getBuffer(length);
    getData()->DataLength = length;
    Str[length] = 0;
    return Str;
}
#endif

INCLUDE_ASM("bx/bxstring", freeExtra__9cBXString);
#ifdef SKIP_ASM
// Shrinks the buffer to the string.
void cBXString::freeExtra()
{
    if (length() != getAllocLength()) {
        cBXString old(*this);
        int length = old.length();
        release();
        allocBuffer(length);
        memcpy(Str, old.Str, length);
    }
}
#endif

INCLUDE_ASM("bx/bxstring", lockBuffer__9cBXString);
#ifdef SKIP_ASM
// A buffer that is never shared until unlockBuffer.
char* cBXString::lockBuffer()
{
    char* buffer = getBuffer(0);
    getData()->NumRefs = -1;
    return buffer;
}
#endif

INCLUDE_ASM("bx/bxstring", unlockBuffer__9cBXString);
#ifdef SKIP_ASM
void cBXString::unlockBuffer()
{
    if (Str != "") {
        getData()->NumRefs = 1;
    }
}
#endif

INCLUDE_ASM("bx/bxstring", find__C9cBXStringci);
#ifdef SKIP_ASM
// Returns the offset of the first ch at or after start, or -1.
int cBXString::find(char ch, int start) const
{
    char* found = strchr(Str + start, ch);
    if (found == 0) {
        return -1;
    }
    return found - Str;
}
#endif
//94.17%
//https://decomp.me/scratch/p8aRA

INCLUDE_ASM("bx/bxstring", findOneOf__C9cBXStringPCc);
#ifdef SKIP_ASM
// The index of the first character that is in chars, or -1.
int cBXString::findOneOf(const char* chars) const
{
    const char* found = strpbrk(Str, chars);
    return found ? found - Str : -1;
}
#endif

//100%
//https://decomp.me/scratch/ETxUq
INCLUDE_ASM("bx/bxstring", reverseFind__C9cBXStringc);
#ifdef SKIP_ASM
int cBXString::reverseFind(char ch) const
{
    const char* found = strrchr(Str, ch);
    return found ? found - Str : -1;
}
#endif

INCLUDE_ASM("bx/bxstring", find__C9cBXStringPCci);
#ifdef SKIP_ASM
int cBXString::find(const char* str, int start) const
{
    const char* found = strstr(Str + start, str);
    return found ? found - Str : -1;
}
#endif

INCLUDE_ASM("bx/bxstring", makeUpper__9cBXString);
#ifdef SKIP_ASM
void cBXString::makeUpper()
{
    copyBeforeWrite();
    char* ch = Str;
    int i = getData()->DataLength;
    while (--i >= 0) {
        *ch = toupper(*ch);
        ch++;
    }
}
#endif

INCLUDE_ASM("bx/bxstring", makeLower__9cBXString);
#ifdef SKIP_ASM
void cBXString::makeLower()
{
    copyBeforeWrite();
    char* ch = Str;
    int i = getData()->DataLength;
    while (--i >= 0) {
        *ch = tolower(*ch);
        ch++;
    }
}
#endif

INCLUDE_ASM("bx/bxstring", substitute__9cBXStringcc);
#ifdef SKIP_ASM
void cBXString::substitute(char oldCh, char newCh)
{
    copyBeforeWrite();
    char* ch = Str;
    int i = getData()->DataLength;
    while (--i >= 0) {
        if (*ch == oldCh) {
            *ch = newCh;
        }
        ch++;
    }
}
#endif

INCLUDE_ASM("bx/bxstring", setAt__9cBXStringic);
#ifdef SKIP_ASM
void cBXString::setAt(int index, char ch)
{
    copyBeforeWrite();
    Str[index] = ch;
}
#endif

INCLUDE_ASM("bx/bxstring", __9cBXStringci);
#ifdef SKIP_ASM
// ch repeated repeat times.
cBXString::cBXString(char ch, int repeat)
{
    init();
    if (repeat > 0) {
        allocBuffer(repeat);
        memset(Str, ch, repeat);
    }
}
#endif

INCLUDE_ASM("bx/bxstring", __as__9cBXStringc);
#ifdef SKIP_ASM
const cBXString& cBXString::operator=(char ch)
{
    assignCopy(1, &ch);
    return *this;
}
#endif

INCLUDE_ASM("bx/bxstring", mid__C9cBXStringi);
#ifdef SKIP_ASM
cBXString cBXString::mid(int first) const
{
    return mid(first, length() - first);
}
#endif

INCLUDE_ASM("bx/bxstring", mid__C9cBXStringii);
#ifdef SKIP_ASM
// count characters from first, clipped to the string.
cBXString cBXString::mid(int first, int count) const
{
    if (first < 0) {
        first = 0;
    }
    if (count < 0) {
        count = 0;
    }
    if (first + count > length()) {
        count = length() - first;
    }
    if (first > length()) {
        count = 0;
    }
    cBXString result;
    allocCopy(result, count, first, 0);
    return result;
}
#endif

INCLUDE_ASM("bx/bxstring", right__C9cBXStringi);
#ifdef SKIP_ASM
// Returns the last count characters.
cBXString cBXString::right(int count) const
{
    if (count < 0) {
        count = 0;
    } else if (count > length()) {
        count = length();
    }
    cBXString result;
    allocCopy(result, count, length() - count, 0);
    return result;
}
#endif

INCLUDE_ASM("bx/bxstring", left__C9cBXStringi);
#ifdef SKIP_ASM
// The first count characters (all of them if there are fewer).
cBXString cBXString::left(int count) const
{
    if (count < 0) {
        count = 0;
    } else if (count > length()) {
        count = length();
    }
    cBXString result;
    allocCopy(result, count, 0, 0);
    return result;
}
#endif

INCLUDE_ASM("bx/bxstring", spanIncluding__C9cBXStringPCc);
#ifdef SKIP_ASM
// The leading characters that are all in chars.
cBXString cBXString::spanIncluding(const char* chars) const
{
    return left(strspn(Str, chars));
}
#endif

INCLUDE_ASM("bx/bxstring", spanExcluding__C9cBXStringPCc);
#ifdef SKIP_ASM
// The leading characters that are all not in chars.
cBXString cBXString::spanExcluding(const char* chars) const
{
    return left(strcspn(Str, chars));
}
#endif

INCLUDE_ASM("bx/bxstring", vprintf__9cBXStringPCcPc);
#ifdef SKIP_ASM
// vsprintf into the string: first estimates the formatted length from the format (the MFC CString::FormatV
// scheme), reserves that much, then formats in place.
void cBXString::vprintf(const char* format, va_list args)
{
    va_list argList = args;
    int maxLen = 1;
    const char* fmt;
    for (fmt = format; *fmt != 0; fmt++) {
        if (*fmt != '%' || *++fmt == '%') {
            maxLen++;
            continue;
        }
        int width = 0;
        bool widthArg = false;
        for (; *fmt != 0; fmt++) {
            if (*fmt == '#') {
                maxLen += 2;
            } else if (*fmt == '*') {
                width = va_arg(argList, int);
                widthArg = true;
            } else if (*fmt == '-' || *fmt == '+' || *fmt == '0' || *fmt == ' ') {
            } else {
                break;
            }
        }
        if (!widthArg) {
            char* end;
            width = strtol(fmt, &end, 10);
            fmt = end;
        }
        int precision = 0;
        if (*fmt == '.') {
            fmt++;
            if (*fmt == '*') {
                precision = va_arg(argList, int);
                fmt++;
            } else {
                char* end;
                precision = strtol(fmt, &end, 10);
                fmt = end;
            }
        }
        switch (*fmt) {
        case 'h':
        case 'l':
        case 'F':
        case 'N':
        case 'L':
            fmt++;
            break;
        }
        int itemLen = 0;
        switch (*fmt) {
        case 'c':
        case 'C':
            itemLen = 2;
            va_arg(argList, int);
            break;
        case 's':
        case 'S':
            itemLen = strlen(va_arg(argList, const char*));
            itemLen = itemLen > 1 ? itemLen : 1;
            break;
        }
        if (itemLen != 0) {
            itemLen = itemLen > width ? itemLen : width;
            if (precision != 0) {
                itemLen = itemLen < precision ? itemLen : precision;
            }
        } else {
            switch (*fmt) {
            case 'e':
            case 'f':
            case 'g':
            case 'G':
                va_arg(argList, double);
                itemLen = 128;
                itemLen = itemLen > width + precision ? itemLen : width + precision;
                break;
            case 'd':
            case 'i':
            case 'u':
            case 'x':
            case 'X':
            case 'o':
                va_arg(argList, int);
                itemLen = 32;
                itemLen = itemLen > width + precision ? itemLen : width + precision;
                break;
            case 'p':
                va_arg(argList, void*);
                itemLen = 32;
                itemLen = itemLen > width + precision ? itemLen : width + precision;
                break;
            case 'n':
                va_arg(argList, int*);
                break;
            }
        }
        maxLen += itemLen;
    }
    getBuffer(maxLen);
    vsprintf(Str, format, args);
    releaseBuffer(-1);
}
#endif

INCLUDE_ASM("bx/bxstring", printf__9cBXStringPCce);
#ifdef SKIP_ASM
void cBXString::printf(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
}
#endif

INCLUDE_ASM("bx/bxstring", trimRight__9cBXString);
#ifdef SKIP_ASM
// Removes trailing white space.
void cBXString::trimRight()
{
    copyBeforeWrite();
    char* ch = Str;
    char* last = 0;
    while (*ch != 0) {
        if (isspace(*ch)) {
            if (last == 0) {
                last = ch;
            }
        } else {
            last = 0;
        }
        ch++;
    }
    if (last != 0) {
        *last = 0;
        getData()->DataLength = last - Str;
    }
}
#endif

INCLUDE_ASM("bx/bxstring", trimLeft__9cBXString);
#ifdef SKIP_ASM
// Removes leading white space.
void cBXString::trimLeft()
{
    copyBeforeWrite();
    const char* ch = Str;
    while (isspace(*ch)) {
        ch++;
    }
    int length = getData()->DataLength - (ch - Str);
    memmove(Str, ch, length + 1);
    getData()->DataLength = length;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const char* cBXString::EmptyString = "";
#endif
