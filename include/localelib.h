#ifndef LOCALELIB_H
#define LOCALELIB_H

// The EA library's locale file routines that are real C functions (unmangled symbols).

#ifdef __cplusplus
extern "C" {
#endif

// Looks a string id up in a locale file's index; returns the string number, -1 when it isn't there.
int getstringidbyindex(int key, unsigned char* index);

#ifdef __cplusplus
}
#endif

#endif /* LOCALELIB_H */
