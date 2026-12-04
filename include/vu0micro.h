#ifndef VU0MICRO_H
#define VU0MICRO_H

// VU0 microprogram calls (docs/style_guide.md, "VU0 microprogram calls").
//
// Retail calls VU0 micro subroutines with a fixed sequence GCC can't generate: the arguments go into fixed
// vf registers (lqc2), the subroutine's micro-memory address >> 3 goes into vi27 (ctc2), then vnop, vnop,
// vcallmsr vi27, and the results come back from vi registers (cfc2). Each subroutine gets one inline helper
// here, with that exact register interface; game code calls the helper and keeps everything else in C++.
//
// The entry symbols are VU0 micro-memory byte addresses, not EE data: their "address" is the micro address
// (D_570 = 0x570, D_6E0 = 0x6E0, from config/undefined_syms_auto.txt). Namespace-scope variables aren't
// mangled, so these declarations produce the same %hi/%lo relocations as retail. They keep their placeholder
// names until a build names them (docs/unnamed_symbols.md).

extern unsigned char D_570[]; // micro subroutine used by cPS2GraphicsMan::func_0037DE88 (ClipBoundBox)
extern unsigned char D_6E0[]; // micro subroutine used by gIsPointInsideTri

// Helpers go below, one per micro subroutine, named after the address until it has a real name, e.g.
//   inline int vu0Micro6E0(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& d);
// Each one is a single asm volatile block: the lqc2 loads, ctc2 to vi27, vnop, vnop, vcallmsr, cfc2.
// Calls through an immediate (vcallms 0xEF0, as in FrustumIntersector) follow the same rule, with the
// address written in the helper and its name taken from it (vu0MicroEF0).

#endif /* VU0MICRO_H */
