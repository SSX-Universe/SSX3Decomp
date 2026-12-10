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

#ifdef __cplusplus
}
#endif

#endif /* LIBMPEG_H */
