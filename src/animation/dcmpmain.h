//Known file in project
#ifndef ANIMATION_DCMPMAIN_H
#define ANIMATION_DCMPMAIN_H

#include "common.h"

struct tCmpFrameAccessor;

// Channel decompression (PSP names). Only what decompiled code uses is declared.
// Sets up an accessor for one compressed chunk of numFrames frames.
void dcmpInitFrameAccessor(tCmpFrameAccessor* accessor, const unsigned char* data, int numFrames);
// Decompresses the frame at time (in frames from the chunk's start) into out.
void dcmpGetFrame(const tCmpFrameAccessor* accessor, float time, int unknown, int numChannels, float* out);

#endif /* ANIMATION_DCMPMAIN_H */
