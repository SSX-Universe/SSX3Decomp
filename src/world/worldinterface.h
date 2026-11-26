#ifndef WORLD_WORLDINTERFACE_H
#define WORLD_WORLDINTERFACE_H

// Static accessors the world code uses to reach the rest of the game. Only the members used by decompiled
// code are declared.
class cWorldInterface {
public:
    static float getHaloRadius(int type);
};

#endif /* WORLD_WORLDINTERFACE_H */
