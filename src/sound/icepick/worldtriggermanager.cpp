#include "common.h"
#include "bx/memman.h"
#include "sound/icepick/worldtriggermanager.h"

INCLUDE_ASM("sound/icepick/worldtriggermanager", WORLDTRIGGERMANAGER_Init__Fv);
#ifdef SKIP_ASM
void WORLDTRIGGERMANAGER_Init()
{
    if (gWorldTriggerManager == 0) {
        gWorldTriggerManager = new ("WorldTriggerManager", 0, 0) cWorldTriggerManager;
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B4B48);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B4B70);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B4BE0);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B4C08);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B4C38);

INCLUDE_ASM("sound/icepick/worldtriggermanager", Stop__21cWorldTriggerInstance);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5818);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5838);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5878);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5898);

INCLUDE_ASM("sound/icepick/worldtriggermanager", __20cWorldTriggerManager);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5988);

INCLUDE_ASM("sound/icepick/worldtriggermanager", cWorldTriggerManager_LoadTriggerInfo);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5B40);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5B90);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5BC0);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5C68);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5D78);

INCLUDE_ASM("sound/icepick/worldtriggermanager", StopAllTriggers__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::StopAllTriggers()
{
    for (int i = 0; i < 40; i++)
    {
        if (m_aWorldTriggerInstances[i].InUse() == true)
        {
            m_aWorldTriggerInstances[i].SetInUse(false);
            m_aWorldTriggerInstances[i].Stop();
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5ED8);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B5F60);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B63D0);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6550);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B65B0);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6628);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6630);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B66E8);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6740);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B67D8);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6808);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6868);

INCLUDE_ASM("sound/icepick/worldtriggermanager", Reset__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::Reset()
{
    StopAllTriggers();
    ResetStates();
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", ResetStates__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::ResetStates()
{
    mNumHitObjects = 0;
    mLastHitObject = -1;
    mLastHitObjectChecked = -1;
    mLastHitObjectResult = false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6918);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6950);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B6988);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_002B69B8);

