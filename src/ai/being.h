#ifndef AI_BEING_H
#define AI_BEING_H

class t4Vector;
struct tInstanceRecord;
struct t4Matrix;

// What riders (and other living things in the world) offer. cRider has it as a base at 0x6C0. Slot order
// from the rider's retail vtable (0x459C18) and the PSP build's method list; only the slots up to the last
// one called are declared.
class cBeing {
public:
    virtual ~cBeing() {} // inline: ~cRider only restores the vtable (no out-of-line copy in retail)
    virtual const t4Vector& getVelocity();
    virtual bool isIntersecting(tInstanceRecord* instance) const; // PSP signature
    virtual void applyBoost(const t4Vector& boost);
    virtual const t4Vector& getPosition();
    virtual const t4Matrix& getTransform();
    virtual int getAIIndex() const;
    virtual bool isHuman() const;
    virtual bool isComputer() const;
    // Names of slots 10 to 15 from the July 17 build's cBeing vtable.
    virtual void transport(const t4Matrix& mat);
    virtual void resetToPath();
    virtual void initForMission(const t4Matrix& mat);
    virtual void flagEventSpeedBoost(float seconds);
    virtual void flagEventTrickBoost(float seconds);
    virtual void flagEventTrickMultiplier(float multiplier);
};

#endif /* AI_BEING_H */
