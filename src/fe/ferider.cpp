#include "common.h"
#include "ai/rideranim.h"

INCLUDE_ASM("fe/ferider", func_0019E380);

INCLUDE_ASM("fe/ferider", func_0019E3A8);

INCLUDE_ASM("fe/ferider", func_0019E3D0);

INCLUDE_ASM("fe/ferider", func_0019E498);

INCLUDE_ASM("fe/ferider", func_0019E538__8cFERideri);

INCLUDE_ASM("fe/ferider", func_0019E588);

INCLUDE_ASM("fe/ferider", initBoneMap__8cFERider);
#ifdef SKIP_ASM
void cFERider::initBoneMap()
{
    mBoneMap[0] = mpAnimModel->getBoneSkelIndex(0, "head");
    mBoneMap[1] = mpAnimModel->getBoneSkelIndex(0, "hips");
    mBoneMap[2] = mpAnimModel->getBoneSkelIndex(0, "handleft");
    mBoneMap[3] = mpAnimModel->getBoneSkelIndex(0, "forearmleft");
    mBoneMap[4] = mpAnimModel->getBoneSkelIndex(0, "thighleft");
    mBoneMap[5] = mpAnimModel->getBoneSkelIndex(0, "shinleft");
    mBoneMap[6] = mpAnimModel->getBoneSkelIndex(0, "footleft");
    mBoneMap[7] = mpAnimModel->getBoneSkelIndex(0, "handright");
    mBoneMap[8] = mpAnimModel->getBoneSkelIndex(0, "forearmright");
    mBoneMap[9] = mpAnimModel->getBoneSkelIndex(0, "thighright");
    mBoneMap[10] = mpAnimModel->getBoneSkelIndex(0, "shinright");
    mBoneMap[11] = mpAnimModel->getBoneSkelIndex(0, "footright");
    mBoneMap[12] = mpAnimModel->getBoneSkelIndex(1, "board_rootg");
    mBoneMap[13] = mpAnimModel->getBoneSkelIndex(1, "board_childg");
}
#endif

INCLUDE_ASM("fe/ferider", func_0019E7F0);

INCLUDE_RODATA("fe/ferider", D_00460A00);

INCLUDE_RODATA("fe/ferider", D_00460A10);

INCLUDE_RODATA("fe/ferider", D_00460A20);

INCLUDE_RODATA("fe/ferider", D_00460A30);

INCLUDE_RODATA("fe/ferider", D_00460A40);

INCLUDE_RODATA("fe/ferider", D_00460A50);

INCLUDE_RODATA("fe/ferider", D_00460A60);

INCLUDE_RODATA("fe/ferider", D_00460A70);

INCLUDE_RODATA("fe/ferider", D_00460A80);

INCLUDE_RODATA("fe/ferider", D_00460A90);

INCLUDE_RODATA("fe/ferider", D_00460AA0);

INCLUDE_RODATA("fe/ferider", D_00460AB0);

INCLUDE_RODATA("fe/ferider", D_00460AC0);

INCLUDE_RODATA("fe/ferider", D_00460AD8);

INCLUDE_RODATA("fe/ferider", D_00460AF0);

INCLUDE_ASM("fe/ferider", func_0019E960__8cFERideriii);

INCLUDE_ASM("fe/ferider", func_0019EBA0__8cFERider);

INCLUDE_ASM("fe/ferider", func_0019EC68);

INCLUDE_ASM("fe/ferider", func_0019ED80);

INCLUDE_RODATA("fe/ferider", D_00460B28);

INCLUDE_ASM("fe/ferider", func_0019EE88);

