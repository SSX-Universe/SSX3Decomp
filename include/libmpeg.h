#ifndef LIBMPEG_H
#define LIBMPEG_H

// Sony's EE MPEG library (libmpeg). Only what decompiled code calls; the sceMpeg object isn't modelled.
#ifdef __cplusplus
extern "C" {
#endif

// Non-zero when the decoder has reached the end of the stream.
int sceMpegIsEnd(void* mpeg);

// Feeds size bytes of the stream at data to the decoder.
void sceMpegAddBs(void* mpeg, void* data, int size);
// Decodes the next picture into data (macroblocks of 16x16 in the picture).
void sceMpegGetPicture(void* mpeg, void* data, int macroblocks);
// Starts the library, and sets a decoder up in a work area of size bytes.
void sceMpegInit(void);
void sceMpegCreate(void* mpeg, void* work, int size);
// Unnamed: adds a callback of the given type to the decoder (sceMpegAddCallback in the DevvyDont decomp).
void func_00402C08(void* mpeg, int type, int (*callback)(void*, void*, void*), void* arg);

#ifdef __cplusplus
}
#endif

#endif /* LIBMPEG_H */
