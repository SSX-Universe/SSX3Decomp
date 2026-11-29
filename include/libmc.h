#ifndef LIBMC_H
#define LIBMC_H

// Sony's memory card library (libmc, C). Only what decompiled code calls is declared.

#ifdef __cplusplus
extern "C" {
#endif

int func_00409D10(int port, int slot, const char* name, int mode);     // used like sceMcOpen; not confirmed
int func_00409E38(int port, int slot, const char* name);               // used like sceMcMkdir; not confirmed
int func_00409E70(int fd);                                             // used like sceMcClose; not confirmed
int func_00409F28(int fd, int offset, int origin);                     // used like sceMcSeek; not confirmed
int func_0040A090(int fd, void* buffer, int size);                     // used like sceMcRead; not confirmed
int func_0040A1A8(int fd, const void* buffer, int size);               // used like sceMcWrite; not confirmed
int func_0040A360(int mode, int* cmd, int* result); // used like sceMcSync; not confirmed
int func_0040A498(int port, int slot, int* type, int* space, int* format); // used like sceMcGetInfo; not confirmed
int func_0040A688(int port, int slot, const char* name, unsigned int mode, int maxEntries,
                  void* table);                                        // used like sceMcGetDir; not confirmed
int func_0040A998(int port, int slot);                                 // used like sceMcFormat; not confirmed
int func_0040AA68(int port, int slot, const char* name);               // used like sceMcDelete; not confirmed
int func_0040AB80(int fd);                                             // used like sceMcFlush; not confirmed

#ifdef __cplusplus
}
#endif

#endif /* LIBMC_H */
