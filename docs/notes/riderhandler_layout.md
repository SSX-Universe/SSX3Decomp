# cRiderHandler and its motion and control classes

`cRiderHandler` (src/ai/riderhandler.h) is the rider's physics state machine. As in the PSP build, it doesn't
hold its motion and control objects as members: it **derives from them**, and every one of them derives from
`cRider` **virtually**. `cPlayer` and `cComputer` derive from `cRiderHandler`, so the shared `cRider` sits at
the end of the whole object.

## What that means for the code

- Each motion and control class has its own pointer to the shared `cRider`, placed right after its own state
  (GCC 2.95 puts the virtual-base pointer after the non-virtual bases). cGroundMotion's is at 0x18 of
  cRiderHandler, which is the "Rider at 0x18" the asm loads everywhere.
- Inside a motion, control or handler method, use `cRider`'s members directly (`Velocity`, `Orientation.P`).
  `cRider* rider = this;` gives the pointer when one is needed. Both compile to the same load of that pointer
  the old `Rider->` member access did.
- From outside, `handler->isSafeToDelete()` works the same way. Converting a handler pointer that might be
  null (`static_cast<cRider*>(computer)`) adds a null check.

## PS2 layout (from the gain/loseMotionState and gain/loseControlState switches)

| Offset | Base | Offset | Base |
|---|---|---|---|
| 0x000 | cGroundMotion (state 0x18, cRider pointer at 0x18) | 0x1C0 | cCruiseControl |
| 0x020 | cAirMotion | 0x1D0 | cBoardPressControl |
| 0x030 | cWipeoutMotion | 0x1F0 | cPrewindControl |
| 0x0A0 | cStaticMotion | 0x200 | cBumpControl |
| 0x0B0 | cRailslideMotion | 0x210 | cNaturalAirControl |
| 0x110 | cHandplantMotion | 0x230 | cSpinControl |
| | | 0x290 | cGateControl |
| | | 0x2B0 | cRailslideControl |
| | | 0x2C0 | cWipeoutControl |
| | | 0x350 | cResetControl |
| | | 0x360 | cFinishLineControl |
| | | 0x370 | cHandplantControl |
| | | 0x390 | cUberGrindControl |
| | | 0x3A0 | cVoidControl |

Then come the eleven effect bases, each also deriving from cRider virtually, with its cRider pointer at its
offset 0 (the ctor calls their in-charge-0 ctors in this order):

| Offset | Base | Offset | Base |
|---|---|---|---|
| 0x3B0 | cBoardWakeFX | 0xAF0 | cAngerFX |
| 0x470 | cBoardSparkFX | 0xB00 | cPlayerIndicatorFX |
| 0x520 | cBoardTrailFX | 0xB40 | cDynamicSprayFX |
| 0x610 | cSpeedBoostFX | 0xC70 | cPunchFX |
| 0x9C0 | cTrickBoostFX | 0xD20 | cCheatFX |
| 0xAD0 | cAirStreamerFX | 0xD30 | cPlayerLights (no cRider) |

The PSP has only six effect bases (cBoardWakeFX, cBoardSparkFX, cPlayerIndicatorFX, cPunchFX, cCheatFX,
cPlayerLights) and holds the trail, speed boost, trick boost and air streamer effects as members; cAngerFX and
cDynamicSprayFX are PS2 only (July 17 names; its `_vt$<Class>$6cRider` sections confirm each one derives from
cRider). MotionState is at 0xDE0, ControlState 0xDE4, the vtable pointer at 0xDE8; cPlayer's and cComputer's
own members start at 0xDF0.

The control states' contents (`c*ControlState`) are opaque except where decompiled code needed a member;
their sizes are what makes each control the size above. The PSP versions are larger (1-byte bools, and some
members the PS2 dropped), so map them from the PS2 asm, not the PSP.

## Empty focus functions

The PSP has gainFocus/loseFocus for every motion and control class. On the PS2 some have no out-of-line copy
(cStaticMotion's, cBumpControl's and cVoidControl's, and loseFocus of cGateControl, cResetControl,
cFinishLineControl and cUberGrindControl). They are declared as empty inline functions, and the switches still
call them: retail's jump tables have an entry for every state, which only comes out that way.
