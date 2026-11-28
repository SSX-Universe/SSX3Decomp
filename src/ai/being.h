#ifndef AI_BEING_H
#define AI_BEING_H

class t4Vector;
struct t4Matrix;

// What riders (and other living things in the world) offer. cRider has it as a base at 0x6C0. Slot order
// from the rider's retail vtable (0x459C18) and the PSP build's method list; only the slots up to the last
// one called are declared.
class cBeing {
public:
    virtual ~cBeing();
    virtual const t4Vector& getVelocity();
    virtual bool isIntersecting();
    virtual void applyBoost(const t4Vector& boost);
    virtual const t4Vector& getPosition();
    virtual const t4Matrix& getTransform();
    virtual int getAIIndex();
    virtual bool isHuman();
    virtual bool isComputer() const;
};

#endif /* AI_BEING_H */
