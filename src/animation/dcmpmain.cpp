#include "common.h"
#include "animation/animdatabase.h"
#include "animation/dcmpmain.h"

INCLUDE_ASM("animation/dcmpmain", dcmpGetFrame__FPC17tCmpFrameAccessorfiiPf);
#ifdef SKIP_ASM
// Evaluates channels firstChannel .. firstChannel + numChannels - 1 at the given time (in frames from the chunk's
// start), blending between the two nearest frames of the quantized and raw data, and stores one float per channel.
void dcmpGetFrame(const tCmpFrameAccessor* accessor, float findex, int startChan, int numChan, float* frameBuf)
{
    int frame = static_cast<int>(findex);
    int half = static_cast<int>(findex * 0.5f);
    float frac = findex - static_cast<float>(frame);
    float frac2 = findex * 0.5f - static_cast<float>(half);
    const tCmpChannel* channel = accessor->mChannels + startChan;
    const tCmpChannel* end = channel + numChan;
    const unsigned char* qb = accessor->mDataQB + frame * accessor->mNumQB;
    const unsigned char* qb2 = accessor->mDataQB2 + half * accessor->mNumQB2;
    const unsigned short* qs = accessor->mDataQS + frame * accessor->mNumQS;
    const float* raw = accessor->mDataRaw + frame * accessor->mNumRaw;
    if (frac < 0.001f) {
        frac = 0.0f;
    }
    if (frac2 < 0.001f) {
        frac2 = 0.0f;
    }
    if (frac != 0.0f || frac2 != 0.0f) {
        const unsigned char* qbNext = qb + accessor->mNumQB;
        const unsigned char* qb2Next = qb2 + accessor->mNumQB2;
        const unsigned short* qsNext = qs + accessor->mNumQS;
        const float* rawNext = raw + accessor->mNumRaw;
        for (;;) {
            const tCmpChannel& param = *channel;
            switch (channel->channelType) {
            case eCT_Zero:
                *frameBuf++ = 0.0f;
                break;
            case eCT_Constant:
                *frameBuf++ = param.uParam.Polynomial.coef0;
                break;
            case eCT_Linear:
                *frameBuf++ = findex * param.uParam.Polynomial.coef0 + param.uParam.Polynomial.coef1;
                break;
            case eCT_Quadratic:
                *frameBuf++ = findex * (findex * param.uParam.Polynomial.coef0 + param.uParam.Polynomial.coef1) + param.uParam.Polynomial.coef2;
                break;
            case eCT_Cubic:
                *frameBuf++ = findex * (findex * (findex * param.uParam.Polynomial.coef0 + param.uParam.Polynomial.coef1)
                                 + param.uParam.Polynomial.coef2)
                    + param.uParam.Polynomial.coef3;
                break;
            case eCT_TwoLine: {
                float split = param.uParam.Polynomial.coef3;
                float slope = param.uParam.Polynomial.coef0;
                float intercept = param.uParam.Polynomial.coef1;
                float tailSlope = param.uParam.Polynomial.coef2;
                if (findex <= split) {
                    *frameBuf++ = findex * slope + intercept;
                } else {
                    *frameBuf++ = slope * split + intercept + tailSlope * (findex - split);
                }
                break;
            }
            case eCT_QuantizeByte: {
                float low = qb[param.uParam.Quantized.dataIndex];
                float high = qbNext[param.uParam.Quantized.dataIndex];
                *frameBuf++ = (low + frac * (high - low)) * param.uParam.Quantized.scale + param.uParam.Quantized.offset;
                break;
            }
            case eCT_QuantizeByte2: {
                float low = qb2[param.uParam.Quantized.dataIndex];
                float high = qb2Next[param.uParam.Quantized.dataIndex];
                *frameBuf++ = (low + frac2 * (high - low)) * param.uParam.Quantized.scale + param.uParam.Quantized.offset;
                break;
            }
            case eCT_QuantizeShort: {
                float low = qs[param.uParam.Quantized.dataIndex];
                float high = qsNext[param.uParam.Quantized.dataIndex];
                *frameBuf++ = (low + frac * (high - low)) * param.uParam.Quantized.scale + param.uParam.Quantized.offset;
                break;
            }
            case eCT_Raw: {
                float low = raw[param.uParam.Quantized.dataIndex];
                float high = rawNext[param.uParam.Quantized.dataIndex];
                *frameBuf++ = low + frac * (high - low);
                break;
            }
            }
            channel++;
            if (channel == end) {
                return;
            }
        }
    } else {
        for (;;) {
            const tCmpChannel& param = *channel;
            switch (channel->channelType) {
            case eCT_Zero:
                *frameBuf++ = 0.0f;
                break;
            case eCT_Constant:
                *frameBuf++ = param.uParam.Polynomial.coef0;
                break;
            case eCT_Linear:
                *frameBuf++ = findex * param.uParam.Polynomial.coef0 + param.uParam.Polynomial.coef1;
                break;
            case eCT_Quadratic:
                *frameBuf++ = findex * (findex * param.uParam.Polynomial.coef0 + param.uParam.Polynomial.coef1) + param.uParam.Polynomial.coef2;
                break;
            case eCT_Cubic:
                *frameBuf++ = findex * (findex * (findex * param.uParam.Polynomial.coef0 + param.uParam.Polynomial.coef1)
                                 + param.uParam.Polynomial.coef2)
                    + param.uParam.Polynomial.coef3;
                break;
            case eCT_TwoLine: {
                float split = param.uParam.Polynomial.coef3;
                float slope = param.uParam.Polynomial.coef0;
                float intercept = param.uParam.Polynomial.coef1;
                float tailSlope = param.uParam.Polynomial.coef2;
                if (findex <= split) {
                    *frameBuf++ = findex * slope + intercept;
                } else {
                    *frameBuf++ = slope * split + intercept + tailSlope * (findex - split);
                }
                break;
            }
            case eCT_QuantizeByte:
                *frameBuf++ = qb[param.uParam.Quantized.dataIndex] * param.uParam.Quantized.scale + param.uParam.Quantized.offset;
                break;
            case eCT_QuantizeByte2:
                *frameBuf++ = qb2[param.uParam.Quantized.dataIndex] * param.uParam.Quantized.scale + param.uParam.Quantized.offset;
                break;
            case eCT_QuantizeShort:
                *frameBuf++ = qs[param.uParam.Quantized.dataIndex] * param.uParam.Quantized.scale + param.uParam.Quantized.offset;
                break;
            case eCT_Raw:
                *frameBuf++ = raw[param.uParam.Quantized.dataIndex];
                break;
            }
            channel++;
            if (channel == end) {
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/dcmpmain", dcmpInitFrameAccessor__FP17tCmpFrameAccessorPCUci);
#ifdef SKIP_ASM
// PSP dcmpGet3Float (inlined here): a float stored as its top three bytes, little-endian.
static inline float dcmpGet3Float(const unsigned char* ptr)
{
    union {
        unsigned int bits;
        float value;
    } u;
    u.bits = (ptr[0] << 8) | (ptr[1] << 16) | (ptr[2] << 24);
    return u.value;
}

// Reads a chunk's header: the channel count, a nibble per channel type, then each channel's parameters;
// the quantized and raw frame data follow.
void dcmpInitFrameAccessor(tCmpFrameAccessor* accessor, const unsigned char* chanBuf, int numFrames)
{
    const unsigned char* p = chanBuf;
    int numChannels = *p++;
    if (numChannels == 0) {
        return;
    }
    tCmpChannel* channel = accessor->mChannels;
    tCmpChannel* end = channel + numChannels;
    int type;
    accessor->mNumQB = 0;
    accessor->mNumQB2 = 0;
    accessor->mNumQS = 0;
    accessor->mNumRaw = 0;
    while (true) {
        // The high nibble is this channel's type; a quantized channel also gets its index among its type's channels.
        type = *p >> 4;
        if (type == eCT_QuantizeByte) {
            channel->uParam.Quantized.dataIndex = accessor->mNumQB++;
        } else if (type == eCT_QuantizeByte2) {
            channel->uParam.Quantized.dataIndex = accessor->mNumQB2++;
        } else if (type == eCT_QuantizeShort) {
            channel->uParam.Quantized.dataIndex = accessor->mNumQS++;
        } else if (type == eCT_Raw) {
            channel->uParam.Quantized.dataIndex = accessor->mNumRaw++;
        }
        channel->channelType = (eChanType)type;
        if (++channel == end) {
            break;
        }
        type = *p & 0xF;
        if (type == eCT_QuantizeByte) {
            channel->uParam.Quantized.dataIndex = accessor->mNumQB++;
        } else if (type == eCT_QuantizeByte2) {
            channel->uParam.Quantized.dataIndex = accessor->mNumQB2++;
        } else if (type == eCT_QuantizeShort) {
            channel->uParam.Quantized.dataIndex = accessor->mNumQS++;
        } else if (type == eCT_Raw) {
            channel->uParam.Quantized.dataIndex = accessor->mNumRaw++;
        }
        channel->channelType = (eChanType)type;
        if (++channel == end) {
            break;
        }
        p++;
    }
    p++;
    channel = accessor->mChannels;
    do {
        switch (channel->channelType) {
        case eCT_Constant:
            channel->uParam.Polynomial.coef0 = dcmpGet3Float(p);
            p += 3;
            break;
        case eCT_Quadratic:
            channel->uParam.Polynomial.coef0 = dcmpGet3Float(p);
            channel->uParam.Polynomial.coef1 = dcmpGet3Float(p + 3);
            channel->uParam.Polynomial.coef2 = dcmpGet3Float(p + 6);
            p += 9;
            break;
        case eCT_Cubic:
            channel->uParam.Polynomial.coef0 = dcmpGet3Float(p);
            channel->uParam.Polynomial.coef1 = dcmpGet3Float(p + 3);
            channel->uParam.Polynomial.coef2 = dcmpGet3Float(p + 6);
            channel->uParam.Polynomial.coef3 = dcmpGet3Float(p + 9);
            p += 12;
            break;
        case eCT_TwoLine:
            channel->uParam.Polynomial.coef0 = dcmpGet3Float(p);
            channel->uParam.Polynomial.coef1 = dcmpGet3Float(p + 3);
            channel->uParam.Polynomial.coef2 = dcmpGet3Float(p + 6);
            channel->uParam.Polynomial.coef3 = (float)(p[9] | (p[10] << 8));
            p += 11;
            break;
        case eCT_Linear:
        case eCT_QuantizeByte:
        case eCT_QuantizeByte2:
        case eCT_QuantizeShort:
            channel->uParam.Polynomial.coef0 = dcmpGet3Float(p);
            channel->uParam.Polynomial.coef1 = dcmpGet3Float(p + 3);
            p += 6;
            break;
        }
        channel++;
    } while (channel != end);

    int qbSize = numFrames * accessor->mNumQB;
    int qb2Size = ((numFrames - 2) / 2 + 2) * accessor->mNumQB2;
    int qsSize = numFrames * accessor->mNumQS * 2;
    int offset = (p - chanBuf) + qbSize + qb2Size;
    int qsPad = offset & 1;
    accessor->mDataQB = (unsigned char*)p;
    accessor->mDataQB2 = (unsigned char*)p + qbSize;
    accessor->mDataQS = (unsigned short*)(accessor->mDataQB2 + qb2Size + qsPad);
    accessor->mDataRaw = (float*)(accessor->mDataQB2 + qb2Size + qsSize + ((offset + qsSize + qsPad) & 3));
}
#endif

