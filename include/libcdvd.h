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

#ifdef __cplusplus
}
#endif

#endif /* LIBCDVD_H */
