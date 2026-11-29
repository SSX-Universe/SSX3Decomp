#ifndef SND_H
#define SND_H

// EA's PS2 sound library (the SND* family and the unnamed C functions in its address range). One declaration per
// function, with the signature every call site agrees on; game headers include this instead of declaring their own.

#ifdef __cplusplus
extern "C" {
#endif

void func_003D6CA0(int bank); // ~cSpeechBank calls it with its bank handle (probably unloads it)
int func_003D7EC8(int value);

#ifdef __cplusplus
}
#endif

#endif /* SND_H */
