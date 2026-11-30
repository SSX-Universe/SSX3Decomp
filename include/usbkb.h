#ifndef USBKB_H
#define USBKB_H

// Stand-in for the C USB keyboard library calls that online/usbkeyboard makes. The functions have no known
// names (see docs/unnamed_symbols.md).
#ifdef __cplusplus
extern "C" {
#endif

// Starts the library. info receives the keyboards' state; onKeyboard is called per keyboard. Negative on error.
int func_003F61D0(int unknown0, int unknown1, void* info, void (*onKeyboard)(int keyboard, int unknown),
                  int unknown4);
// Shuts the library down.
int func_003F62F8(void);
void func_003F6358(int keyboard, int unknown);
// These two set one per-keyboard mode each (0x40C7C0: 0-2; 0x40D430: 0-1).
int func_0040C7C0(int keyboard, int mode);
int func_0040D430(int keyboard, int mode);

#ifdef __cplusplus
}
#endif

#endif /* USBKB_H */
