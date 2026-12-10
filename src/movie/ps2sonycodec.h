#ifndef MOVIE_PS2SONYCODEC_H
#define MOVIE_PS2SONYCODEC_H

#pragma interface

#include "movie/movieplayer.h"

// The PS2 movie codec, as far as its vtable and type information go (retail vtable 0x456850). The units that
// work on its members still declare their own view of it.
class PS2_SONY_CODEC_INTERNAL : public RCMP::CODEC {
public:
    virtual ~PS2_SONY_CODEC_INTERNAL();
    virtual int Init(RCMP::DECODER* decoder, RCMP::CHUNK* chunk);
    virtual RCMP::FRAME* GetFrame(unsigned int frameNumber);
    virtual unsigned int GetCurrentFrameNumber();
    virtual float GetFrameRate();
    virtual void ReleaseFrame(RCMP::FRAME* frame);
};

#endif
