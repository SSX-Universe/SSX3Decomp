#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6960", func_003F6960);
#ifdef SKIP_ASM
extern unsigned char D_004A5B14;
extern int D_00526080[];
extern char D_00526100[];

int sceSifCheckStatRpc(void* client);
int func_00426D18(void* client, int number, int mode, void* send, int sendSize, int receive, int receiveSize,
                  void* endFunction, void* endParameter);

void func_003F6960(int number, int first, int second, int receive, int receiveSize)
{
    int* send = D_00526080;
    if (D_004A5B14) {
        while (sceSifCheckStatRpc(D_00526100) > 0) {
        }
        send[0] = first;
        send[1] = second;
        while (func_00426D18(D_00526100, number, 0, D_00526080, 0x80, receive, receiveSize, 0, 0) < 0) {
        }
    }
}
#endif
