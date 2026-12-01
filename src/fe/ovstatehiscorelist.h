#ifndef FE_OVSTATEHISCORELIST_H
#define FE_OVSTATEHISCORELIST_H

#include "common.h"
#include "fe/ovstates.h"

// The high score list overlay. Only what decompiled code uses is declared.
class cOVStateHiScoreList : public cOVState {
public:
    cOVStateHiScoreList();
    cOVStateHiScoreList(cUIEngine* engine, tOVStateEnum id);
    virtual ~cOVStateHiScoreList();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
};

#endif /* FE_OVSTATEHISCORELIST_H */
