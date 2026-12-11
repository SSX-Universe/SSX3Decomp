#ifndef LOCALELIB_H
#define LOCALELIB_H

// The EA library's locale file routines that are real C functions (unmangled symbols).

#ifdef __cplusplus
extern "C" {
#endif

// Sets the current language id, unless skip is set.
void LOCALE_setstate(unsigned char* data, int skip, unsigned int value);
int LOCALE_create(int value);

// A value of a locale file's header: 0 the language id, 1 the language count, 2 the current language's string count,
// 3 whether the file has an index (PSP geti).
int LOCALE_getstate(const char* data, int state);
// The string for a string table ID, 0 when it is out of range (PSP LOCALE_getstr).
unsigned short* LOCALE_getstr(const char* data, unsigned int id);

#ifdef __cplusplus
}
#endif

#endif /* LOCALELIB_H */
