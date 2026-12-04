#ifndef DNAS_H
#define DNAS_H

// DirtySock's DNAS (Dynamic Network Authentication System) layer, src/dirtysock/dirtydnas.c. DirtyDnasInit loads
// the DNAS overlay with DirtyElf and looks up its DirtyDnasRelInit/Updt/Exit entry points; Start, Update, Stop and
// Execute call through them (names from Burnout 3's libdirtydnas, which has the same API).
#ifdef __cplusplus
extern "C" {
#endif

struct tUnknownDNASParam;
void DirtyDnasStart(struct tUnknownDNASParam* param);
// Takes the loaded authentication data; negative on error.
int DirtyDnasInit(void* data, int size);
// 0 once the authentication has finished.
int DirtyDnasUpdate(int handle);
// Fills in the result (0x38C bytes); 0 on success.
int DirtyDnasStop(void* result);
// Start, then Update with !callback(context) until it stops returning 1, then Stop.
int DirtyDnasExecute(struct tUnknownDNASParam* param, void* result, int (*callback)(void* context), void* context);

#ifdef __cplusplus
}
#endif

#endif /* DNAS_H */
