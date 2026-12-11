#ifndef LIBCDVD_H
#define LIBCDVD_H

// Sony libcdvd (EE side), the calls the game makes; the real header isn't in the tree.

#ifdef __cplusplus
extern "C" {
#endif

// Initialises the CD/DVD library (mode 0: wait for the drive).
int sceCdInit(int mode);
// Sets the media type (2: DVD).
int sceCdMmode(int media);

// Powers the drive off (result: nonzero while busy).
int sceCdPowerOff(int* result);
// Registers the callback run when the console's power button is pressed.
void sceCdPOffCallback(void (*callback)(int), int arg);
// Tray request (mode 2: check); traycnt gets the number of tray openings.
int sceCdTrayReq(int mode, unsigned int* traycnt);

#ifdef __cplusplus
}
#endif

#endif /* LIBCDVD_H */
