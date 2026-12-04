#ifndef DNAS_H
#define DNAS_H

// DirtySock's DNAS (Dynamic Network Authentication System) layer, src/dirtysock/dirtydnas.c. DirtyDnasInit loads
// the DNAS overlay with DirtyElf (named from Burnout 3); the other calls go through the overlay's export table
// and Burnout 3's newer DirtyDnas doesn't line up with them, so they keep placeholder names.
#ifdef __cplusplus
extern "C" {
#endif

struct tUnknownDNASParam;
void func_003FD0D8(struct tUnknownDNASParam* param);
// Takes the loaded authentication data; negative on error.
int DirtyDnasInit(void* data, int size);
// 0 once the authentication has finished.
int func_003FD100(int handle);
// Fills in the result (0x38C bytes); 0 on success.
int func_003FD128(void* result);

#ifdef __cplusplus
}
#endif

#endif /* DNAS_H */
