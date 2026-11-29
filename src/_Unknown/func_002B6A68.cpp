#include "common.h"
#include "sound/icepick/worldtriggermanager.h"

INCLUDE_ASM("_Unknown/func_002B6A68", TouchAllUsed__20cWorldTriggerManager);
#ifdef SKIP_ASM
// Marks every instance in use as touched.
void cWorldTriggerManager::TouchAllUsed()
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true) {
            m_aWorldTriggerInstances[i].Touch(true);
        }
    }
}
#endif
