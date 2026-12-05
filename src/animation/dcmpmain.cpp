#include "common.h"
#include "animation/animdatabase.h"
#include "animation/dcmpmain.h"

INCLUDE_ASM("animation/dcmpmain", dcmpGetFrame__FPC17tCmpFrameAccessorfiiPf);

INCLUDE_ASM("animation/dcmpmain", dcmpInitFrameAccessor__FP17tCmpFrameAccessorPCUci);
#ifdef SKIP_ASM
// PSP dcmpGet3Float (inlined here): a float stored as its top three bytes, little-endian.
static inline float dcmpGet3Float(const unsigned char* data)
{
    union {
        unsigned int bits;
        float value;
    } u;
    u.bits = (data[0] << 8) | (data[1] << 16) | (data[2] << 24);
    return u.value;
}

// Reads a chunk's header: the channel count, a nibble per channel type, then each channel's parameters;
// the quantized and raw frame data follow.
void dcmpInitFrameAccessor(tCmpFrameAccessor* accessor, const unsigned char* data, int numFrames)
{
    const unsigned char* p = data;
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
    int offset = (p - data) + qbSize + qb2Size;
    int qsPad = offset & 1;
    accessor->mDataQB = (unsigned char*)p;
    accessor->mDataQB2 = (unsigned char*)p + qbSize;
    accessor->mDataQS = (unsigned short*)(accessor->mDataQB2 + qb2Size + qsPad);
    accessor->mDataRaw = (float*)(accessor->mDataQB2 + qb2Size + qsSize + ((offset + qsSize + qsPad) & 3));
}
#endif

