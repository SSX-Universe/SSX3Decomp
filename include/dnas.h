#ifndef DNAS_H
#define DNAS_H

// Stand-in for the C DNAS (Dynamic Network Authentication System) library calls that online/dnasman makes.
// The functions have no known names (see docs/unnamed_symbols.md).
#ifdef __cplusplus
extern "C" {
#endif

struct tUnknownDNASParam;
// A string that is copied into the parameters.
char* func_003F3F78(void);
void func_003FD0D8(struct tUnknownDNASParam* param);
// Takes the loaded authentication data; negative on error.
int func_003FCFD8(void* data, int size);
// 0 once the authentication has finished.
int func_003FD100(int handle);
// Fills in the result (0x38C bytes); 0 on success.
int func_003FD128(void* result);

#ifdef __cplusplus
}
#endif

#endif /* DNAS_H */
