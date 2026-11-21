#ifndef OBJECT_OBJNODE_H
#define OBJECT_OBJNODE_H

#include "common.h"

class cBxReplayFrame;
class t4Matrix;

class cObjNode {
public:
    void apply();
    void readFromReplayFrame(cBxReplayFrame *);
    void renderModel(const t4Matrix *, int);
    void writeToReplayFrame(cBxReplayFrame *);
};

#endif /* OBJECT_OBJNODE_H */
