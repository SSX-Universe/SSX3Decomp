#ifndef VECTOR_H
#define VECTOR_H

// EA's small vector types. The PSP build derives t2Vector from t2vect, which holds the components in an
// anonymous union; only the plain components are declared here so far.
struct t2Vector {
    /* 0x0 */ float x;
    /* 0x4 */ float y;
};

#endif /* VECTOR_H */
