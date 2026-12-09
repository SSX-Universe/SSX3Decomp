#ifndef VU0MICRO_H
#define VU0MICRO_H

#include "vector.h"

// VU0 microprogram calls (docs/style_guide.md, "VU0 microprogram calls").
//
// Retail calls VU0 micro subroutines with a fixed sequence GCC can't generate: the arguments go into fixed
// vf registers (lqc2), the subroutine's micro-memory address >> 3 goes into vi27 (ctc2), then vnop, vnop,
// vcallmsr vi27, and the results come back from vi registers (cfc2). Each subroutine gets one inline helper
// here, with that exact register interface; game code calls the helper and keeps everything else in C++.
//
// The entry symbols are VU0 micro-memory byte addresses, not EE data: their "address" is the micro address
// (D_570 = 0x570, D_6E0 = 0x6E0, D_828 = 0x828, from config/undefined_syms_auto.txt). Namespace-scope variables aren't
// mangled, so these declarations produce the same %hi/%lo relocations as retail. They keep their placeholder
// names until a build names them (docs/unnamed_symbols.md).

extern unsigned char D_570[]; // micro subroutine used by cPS2GraphicsMan::ClipBoundBox (vu0Micro570)
extern unsigned char D_6E0[]; // micro subroutine used by gIsPointInsideTri
extern unsigned char D_828[]; // micro subroutine used by cOcclusionMan::isSphereOccluded (vu0Micro828)
extern unsigned char D_948[]; // micro subroutine used by FrustumCallback (vu0Micro948)

// Helpers go below, one per micro subroutine, named after the address until it has a real name, e.g.
//   inline int vu0Micro6E0(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& d);
// Each one is a single asm volatile block: the lqc2 loads, ctc2 to vi27, vnop, vnop, vcallmsr, cfc2.
// Calls through an immediate (vcallms 0xEF0, as in FrustumIntersector) follow the same rule, with the
// address written in the helper and its name taken from it (vu0MicroEF0).

// Micro subroutine 0x570: clips the box min..max through the matrix rows (cPS2GraphicsMan::ClipBoundBox).
// In: vf15 = min, vf16 = max, vf10-vf13 = the matrix rows. Out: vi1 and vi2 (ClipBoundBox returns 1 when vi2
// is set, else 2 when vi1 is set, else 0).
inline void vu0Micro570(const t4Vector& min, const t4Vector& max, const t4Matrix& m, int& vi1, int& vi2)
{
    unsigned int entry = reinterpret_cast<unsigned int>(D_570) >> 3;
    int out1;
    int out2;
    asm volatile("lqc2 $vf15, %2
"
                 "lqc2 $vf16, %3
"
                 "lqc2 $vf10, %4
"
                 "lqc2 $vf11, %5
"
                 "lqc2 $vf12, %6
"
                 "lqc2 $vf13, %7
"
                 "ctc2.ni %8, $vi27
"
                 "vnop
"
                 "vnop
"
                 "vcallmsr $vi27
"
                 "cfc2.i %0, $vi1
"
                 "cfc2.ni %1, $vi2"
                 : "=r"(out1), "=r"(out2)
                 : "m"(min), "m"(max), "m"(m.Unknown00[0][0]), "m"(m.Unknown00[1][0]), "m"(m.Unknown00[2][0]),
                   "m"(m.Unknown00[3][0]), "r"(entry));
    vi1 = out1;
    vi2 = out2;
}

// Micro subroutine 0x6E0: the point-in-triangle test behind gIsPointInsideTri. In: vf10-vf12 = the corners,
// vf13 = the point. Out: vi2 (nonzero = inside).
inline int vu0Micro6E0(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point)
{
    int entry = reinterpret_cast<int>(D_6E0) >> 3;
    int result;
    asm volatile("lqc2 $vf10, %1\n"
                 "lqc2 $vf11, %2\n"
                 "lqc2 $vf12, %3\n"
                 "lqc2 $vf13, %4\n"
                 "ctc2.ni %5, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27\n"
                 "cfc2.i %0, $vi2"
                 : "=r"(result)
                 : "m"(a), "m"(b), "m"(c), "m"(point), "r"(entry));
    return result;
}

// Micro subroutine 0x828: tests a sphere against one vis curtain's planes (cOcclusionMan::isSphereOccluded).
// In: vf1-vf5 = the five quadwords at planes, vf6 = the sphere. Out: vi1 (1 = occluded).
inline int vu0Micro828(const t4Vector* planes, const t4Vector& sphere)
{
    int entry = reinterpret_cast<int>(D_828) >> 3;
    int result;
    asm volatile("lqc2 $vf1, %1\n"
                 "lqc2 $vf2, %2\n"
                 "lqc2 $vf3, %3\n"
                 "lqc2 $vf4, %4\n"
                 "lqc2 $vf5, %5\n"
                 "lqc2 $vf6, %6\n"
                 "ctc2.ni %7, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27\n"
                 "cfc2.i %0, $vi1"
                 : "=r"(result)
                 : "m"(planes[0]), "m"(planes[1]), "m"(planes[2]), "m"(planes[3]), "m"(planes[4]), "m"(sphere),
                   "r"(entry)
                 : "memory"); // isSphereOccluded's loop rereads m_iNumActive after each call, as retail does
    return result;
}

// Micro subroutine 0x948: sorts a sphere against one vis curtain's planes (FrustumCallback). In: vf1-vf5 = the five
// quadwords at planes, vf6 = the sphere. Out: vi1 (0 = hidden by the curtain, 2 = crossing it, else clear of it).
inline int vu0Micro948(const t4Vector* planes, const t4Vector& sphere)
{
    int entry = reinterpret_cast<int>(D_948) >> 3;
    int result;
    asm volatile("lqc2 $vf1, %1\n"
                 "lqc2 $vf2, %2\n"
                 "lqc2 $vf3, %3\n"
                 "lqc2 $vf4, %4\n"
                 "lqc2 $vf5, %5\n"
                 "lqc2 $vf6, %6\n"
                 "ctc2.ni %7, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27\n"
                 "cfc2.i %0, $vi1"
                 : "=r"(result)
                 : "m"(planes[0]), "m"(planes[1]), "m"(planes[2]), "m"(planes[3]), "m"(planes[4]), "m"(sphere),
                   "r"(entry)
                 : "memory");
    return result;
}

// Micro subroutine 0x570 (vu0Micro570's box clip) started through the immediate (vcallms) on a nash cell: VU0
// turns the cell key's x, y and z into floats and builds the box itself, min = (key + corners[0]) * size and
// max = (key + corners[1]) * size, with the cell size (a float) in key[3]. The micro program runs while the EE
// goes on; vu0Micro570Result picks up its codes.
inline void vu0Micro570Cell(const int* key, const t4Vector* corners, const t4Matrix& m)
{
    asm volatile("lqc2 $vf1, 0x0(%0)\n"
                 "lqc2 $vf2, 0x0(%1)\n"
                 "lqc2 $vf3, 0x10(%1)\n"
                 "vitof0.xyz $vf1, $vf1\n"
                 "lqc2 $vf10, 0x0(%2)\n"
                 "lqc2 $vf11, 0x10(%2)\n"
                 "lqc2 $vf12, 0x20(%2)\n"
                 "lqc2 $vf13, 0x30(%2)\n"
                 "vmulaw.xyz ACC, $vf1, $vf1w\n"
                 "vmaddw.xyz $vf15, $vf2, $vf1w\n"
                 "vmulaw.xyz ACC, $vf1, $vf1w\n"
                 "vmaddw.xyz $vf16, $vf3, $vf1w\n"
                 "vcallms 0x570"
                 :
                 : "r"(key), "r"(corners), "r"(&m)
                 : "memory");
}

// The codes the last vu0Micro570Cell test left in vi1 and vi2.
inline void vu0Micro570Result(int& vi1, int& vi2)
{
    int out1;
    int out2;
    asm volatile("cfc2.i %0, $vi1\n"
                 "cfc2.ni %1, $vi2"
                 : "=r"(out1), "=r"(out2));
    vi1 = out1;
    vi2 = out2;
}

// Micro subroutine 0xEF0, called through the immediate (vcallms): tests the bounding sphere against the frustum
// planes in visMask (the PSP calls cOcclusionMan::isSphereOccluded here). In: vf22 = the sphere, vi14 = visMask.
// Out: vi1 (2 = outside).
// Two asm statements, not one (the approved exception in docs/style_guide.md): with the cfc2 in the same block
// GCC puts the result in v0 (or adds a move), where retail reads it into v1.
inline int vu0MicroEF0(const t4Vector& sphere, unsigned int visMask)
{
    int result;
    asm volatile("lqc2 $vf22, 0(%0)\n"
                 "ctc2.ni %1, $vi14\n"
                 "vcallms 0xEF0"
                 :
                 : "r"(&sphere), "r"(visMask));
    asm volatile("cfc2.i %0, $vi1" : "=r"(result));
    return result;
}

// Micro subroutine 0xDB8, called through the immediate (vcallms): starts the frustum test of a box and its bounding
// sphere against the planes in visMask. The micro program runs while the EE goes on, so the caller picks the code
// up later with vu0MicroDB8Result (FrustumIntersector's crossing functions sort each item one call late).
// In: vf20 = min, vf21 = max, vf22 = the sphere, vi14 = visMask. Out: vi1.
inline void vu0MicroDB8(const t4Vector& min, const t4Vector& max, const t4Vector& sphere, unsigned int visMask)
{
    asm volatile("lqc2 $vf20, 0(%0)\n"
                 "lqc2 $vf21, 0(%1)\n"
                 "lqc2 $vf22, 0(%2)\n"
                 "ctc2.ni %3, $vi14\n"
                 "vcallms 0xDB8"
                 :
                 : "r"(&min), "r"(&max), "r"(&sphere), "r"(visMask));
}

// The code the last vu0MicroDB8 test left in vi1: 0 or 3 = inside, 4 = crossing, anything else = not visible.
inline int vu0MicroDB8Result()
{
    int result;
    asm volatile("cfc2.i %0, $vi1" : "=r"(result));
    return result;
}

#endif /* VU0MICRO_H */
