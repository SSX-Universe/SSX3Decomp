#include "common.h"
#include "ai/rideranim.h"
#include "ai/rider.h"

INCLUDE_ASM("ai/rideranim", func_00103BE0);

INCLUDE_ASM("ai/rideranim", func_00103CC8);

INCLUDE_ASM("ai/rideranim", func_00103E28);

INCLUDE_ASM("ai/rideranim", func_00103FF8);

INCLUDE_ASM("ai/rideranim", func_00104110);

INCLUDE_ASM("ai/rideranim", func_00104178);

INCLUDE_ASM("ai/rideranim", func_00104238);

INCLUDE_ASM("ai/rideranim", func_001042A8);

INCLUDE_ASM("ai/rideranim", func_001042E0);

INCLUDE_ASM("ai/rideranim", func_00104358);

INCLUDE_ASM("ai/rideranim", func_001043F8);

INCLUDE_ASM("ai/rideranim", func_001045B8);

INCLUDE_ASM("ai/rideranim", func_001045D8);

INCLUDE_ASM("ai/rideranim", func_00104660);

INCLUDE_ASM("ai/rideranim", func_001046B0);

INCLUDE_ASM("ai/rideranim", func_00104728);

INCLUDE_ASM("ai/rideranim", func_001047F0);

INCLUDE_ASM("ai/rideranim", func_001048C0);

INCLUDE_ASM("ai/rideranim", func_00104940);

INCLUDE_ASM("ai/rideranim", func_001049C0);

INCLUDE_ASM("ai/rideranim", func_00104A40);

INCLUDE_ASM("ai/rideranim", func_00104A60);

INCLUDE_ASM("ai/rideranim", func_00104B48);

INCLUDE_ASM("ai/rideranim", func_00104B78);

INCLUDE_ASM("ai/rideranim", func_00104B98);

INCLUDE_ASM("ai/rideranim", func_00104BB8);

INCLUDE_ASM("ai/rideranim", func_00104BD8);

INCLUDE_ASM("ai/rideranim", func_00104C18);

INCLUDE_ASM("ai/rideranim", func_00104C38);

INCLUDE_ASM("ai/rideranim", func_00104C80);

INCLUDE_ASM("ai/rideranim", func_00104CA0);

INCLUDE_ASM("ai/rideranim", func_00104CC8);

INCLUDE_ASM("ai/rideranim", func_00104CF8);

INCLUDE_ASM("ai/rideranim", linkToRider__10cRiderAnimP6cRider);
#ifdef SKIP_ASM
void cRiderAnim::linkToRider(cRider* rider)
{
    FERider = 0;
    Rider = rider;
    AnimModel = rider->getAnimModel();
}
#endif

