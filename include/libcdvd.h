#ifndef LIBCDVD_H
#define LIBCDVD_H

// Sony libcdvd (EE side), the calls the game makes; the real header isn't in the tree.

#ifdef __cplusplus
extern "C" {
#endif

// sceCdInit modes (the SDK's names and values): initialise and wait for the drive, or shut the library down.
#define SCECdINIT 0x00
#define SCECdINoD 0x01
#define SCECdEXIT 0x05

// sceCdMmode media.
#define SCECdCD 1
#define SCECdDVD 2

// sceCdGetDiskType results for a PlayStation 2 disc.
#define SCECdPS2CD 0x12
#define SCECdPS2CDDA 0x13
#define SCECdPS2DVD 0x14

// sceCdTrayReq requests.
#define SCECdTrayOpen 0
#define SCECdTrayClose 1
#define SCECdTrayCheck 2

// sceCdRMode datapattern: 2048-byte sectors.
#define SCECdSecS2048 0

// Initialises the CD/DVD library (mode 0: wait for the drive).
int sceCdInit(int mode);
// Sets the media type (2: DVD).
int sceCdMmode(int media);
// A read's mode: retries, spindle control (1: normal speed) and the data pattern.
typedef struct {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} sceCdRMode;
// Starts reading sectors from lbn into buf; 0 if the drive refused the command.
int sceCdRead(unsigned int lbn, unsigned int sectors, void* buf, sceCdRMode* mode);
// Waits for (mode 0) or polls (mode 1, nonzero while busy) the running command.
int sceCdSync(int mode);
int sceCdDiskReady(int mode);
// The last command's error code, 0 for none.
int sceCdGetError(void);
int sceCdGetDiskType(void);
int sceCdGetToc(unsigned char* toc);
// Sets the function the callback thread calls when a command finishes (0 for none); returns the old one.
void* sceCdCallback(void* func);
// Starts the callback thread with this priority and stack.
int sceCdInitEeCB(int priority, void* stack, int size);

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
