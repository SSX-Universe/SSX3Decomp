#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_003950C0", __as__Q215cPS2GraphicsMan14sViewportStackRCQ215cPS2GraphicsMan14sViewportStack);
#ifdef SKIP_ASM
// The compiler-generated assignment, out of line: every member in order.
cPS2GraphicsMan::sViewportStack& cPS2GraphicsMan::sViewportStack::operator=(const sViewportStack& other)
{
    Window.X = other.Window.X;
    Window.Y = other.Window.Y;
    Window.W = other.Window.W;
    Window.H = other.Window.H;
    NearZ = other.NearZ;
    FarZ = other.FarZ;
    FOV = other.FOV;
    Unknown01C = other.Unknown01C;
    Unknown020 = other.Unknown020;
    Unknown024 = other.Unknown024;
    Unknown028 = other.Unknown028;
    Unknown02C = other.Unknown02C;
    Unknown030 = other.Unknown030;
    Unknown040 = other.Unknown040;
    Unknown050 = other.Unknown050;
    Unknown060 = other.Unknown060;
    Unknown0A0 = other.Unknown0A0;
    Unknown0E0 = other.Unknown0E0;
    Unknown120 = other.Unknown120;
    Unknown160 = other.Unknown160;
    Unknown170 = other.Unknown170;
    Unknown180 = other.Unknown180;
    Unknown1C0 = other.Unknown1C0;
    Unknown200 = other.Unknown200;
    Unknown210 = other.Unknown210;
    Scissor = other.Scissor;
    ScissorIndex = other.ScissorIndex;
    return *this;
}
#endif
