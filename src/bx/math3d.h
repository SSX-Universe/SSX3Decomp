#ifndef BX_MATH3D_H
#define BX_MATH3D_H

// 3D math helpers.

struct t4Matrix;
struct tquat;

// The plain float form of a 4x4 matrix, row by row (the PSP build derives t4Matrix from it). Size 0x40.
struct t4mat {
    void invert(); // in place: the adjoint over the determinant

    /* 0x00 */ float Rows[4][4];
};

float det2x2(float a, float b, float c, float d);
float det3x3(float a1, float a2, float a3, float b1, float b2, float b3, float c1, float c2, float c3);
float det4x4(t4mat* m);
void adjoint(t4mat* mat);
// The rotation of a transform matrix as a quaternion (0x31B7A8; see docs/unnamed_symbols.md).
tquat matrixToQuat(const t4Matrix& m); // descriptive name

#endif /* BX_MATH3D_H */
