#ifndef WORLD_WORLDINTERFACE_H
#define WORLD_WORLDINTERFACE_H

// Static accessors the world code uses to reach the rest of the game. Only the members used by decompiled
// code are declared.
class cWorldInterface {
public:
    static float getHaloRadius(int type);
    // Flushes the light manager's overlap cache and each rider's active lights (PSP name; see docs/unnamed_symbols.md).
    static void flushWorldLightCache();
};

#endif /* WORLD_WORLDINTERFACE_H */
