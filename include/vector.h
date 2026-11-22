#ifndef VECTOR_H
#define VECTOR_H

// EA's small vector types. The PSP build derives t2Vector from t2vect, which holds the components in an
// anonymous union; only the plain components are declared here so far.
struct t2Vector {
    t2Vector() {}
    t2Vector(float x_, float y_)
    {
        x = x_;
        y = y_;
    }

    /* 0x0 */ float x;
    /* 0x4 */ float y;
};

// Only the components are declared so far.
struct t3Vector {
    /* 0x0 */ float x;
    /* 0x4 */ float y;
    /* 0x8 */ float z;
};

#endif /* VECTOR_H */
