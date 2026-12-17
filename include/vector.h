#ifndef VECTOR_H
#define VECTOR_H

// EA's small vector types. The PSP build derives t2Vector from t2vect, which holds the components in an anonymous
// union (PSP names): Vector.X/Y, or Array.M[2]. No constructor, so t3vect and t4vect can hold it in theirs.
struct t2vect {
    union {
        /* 0x0 */ struct {
            float X;
            float Y;
        } Vector;
        /* 0x0 */ struct {
            float M[2];
        } Array;
    };

    // PSP names: the non-const ones return a reference to the component.
    float& x() { return Vector.X; }
    float x() const { return Vector.X; }
    float& y() { return Vector.Y; }
    float y() const { return Vector.Y; }
};

// A t2vect member initialised from a t2Vector is a slice: GCC builds the t2Vector in a temporary and copies it
// (tHUDPictureDB, built by the front end's static initialiser func_002127E8).
struct t2Vector : t2vect {
    t2Vector() {}
    t2Vector(float ix, float iy)
    {
        Vector.X = ix;
        Vector.Y = iy;
    }
    inline t2Vector(const struct t3Vector& a); // the x and y of v (t2Vector(const t3vect&) in the PSP build)
    inline t2Vector(const struct t4Vector& a); // the x and y components (PSP signature); defined after t4Vector
    inline float operator~() const;           // length (t2vect::operator~); defined in eamath.h
    inline t2Vector operator!() const;        // unit vector (t2vect::operator!); defined in eamath.h

    t2Vector operator+(const t2Vector& v) const { return t2Vector(Vector.X + v.Vector.X, Vector.Y + v.Vector.Y); }
    t2Vector operator-(const t2Vector& v) const { return t2Vector(Vector.X - v.Vector.X, Vector.Y - v.Vector.Y); }
    t2Vector operator-() const { return t2Vector(-Vector.X, -Vector.Y); }
    t2Vector operator*(float scale) const { return t2Vector(Vector.X * scale, Vector.Y * scale); }
    t2Vector& operator+=(const t2Vector& v)
    {
        Vector.X += v.Vector.X;
        Vector.Y += v.Vector.Y;
        return *this;
    }

    static const t2Vector Zero; // t2vect::Zero in the PSP build
    static const t2Vector XAxis; // (1, 0)
    static const t2Vector YAxis; // (0, 1)
};

inline t2Vector operator*(float scale, const t2Vector& v) { return t2Vector(v.Vector.X * scale, v.Vector.Y * scale); }

// Evaluates a four-point piecewise linear graph at x, clamped to its end values (PSP name).
inline float cfmGraphEval(const t2Vector* graph, float x)
{
    if (x > graph[1].Vector.X) {
        if (x > graph[2].Vector.X) {
            if (x > graph[3].Vector.X) {
                return graph[3].Vector.Y;
            }
            float x0 = graph[2].Vector.X;
            float y0 = graph[2].Vector.Y;
            float x1 = graph[3].Vector.X;
            float y1 = graph[3].Vector.Y;
            return y0 + (y1 - y0) * (x - x0) / (x1 - x0);
        }
        float x0 = graph[1].Vector.X;
        float y0 = graph[1].Vector.Y;
        float x1 = graph[2].Vector.X;
        float y1 = graph[2].Vector.Y;
        return y0 + (y1 - y0) * (x - x0) / (x1 - x0);
    }
    if (x < graph[0].Vector.X) {
        return graph[0].Vector.Y;
    }
    float x0 = graph[0].Vector.X;
    float y0 = graph[0].Vector.Y;
    float x1 = graph[1].Vector.X;
    float y1 = graph[1].Vector.Y;
    return y0 + (y1 - y0) * (x - x0) / (x1 - x0);
}

struct t4Vector;

// The components of a t3Vector (PSP name and layout): an anonymous union of Vector.X/Y/Z, Array.M[3] and the x and
// y as a t2vect (Vect2). The PSP build declares the operators and the Zero/XAxis/YAxis/ZAxis constants here; they
// are in t3Vector so far. No constructor, so t3Matrix's Rows and t4vect can hold it in a union. Size 0xC.
struct t3vect {
    union {
        /* 0x0 */ struct {
            float X;
            float Y;
            float Z;
        } Vector;
        /* 0x0 */ struct {
            float M[3];
        } Array;
        /* 0x0 */ t2vect Vect2;
    };
};

struct t3Vector : t3vect {
    t3Vector() {}
    t3Vector(float ix, float iy, float iz)
    {
        Vector.X = ix;
        Vector.Y = iy;
        Vector.Z = iz;
    }
    t3Vector operator+(const t3Vector& v) const { return t3Vector(Vector.X + v.Vector.X, Vector.Y + v.Vector.Y, Vector.Z + v.Vector.Z); }
    t3Vector operator-(const t3Vector& v) const { return t3Vector(Vector.X - v.Vector.X, Vector.Y - v.Vector.Y, Vector.Z - v.Vector.Z); }
    t3Vector operator*(float scale) const { return t3Vector(Vector.X * scale, Vector.Y * scale, Vector.Z * scale); } // t3vect::operator*(float)
    t3Vector operator-() const { return t3Vector(-Vector.X, -Vector.Y, -Vector.Z); } // t3vect::operator-()
    // t3vect::operator+=(const t3vect&) in the PSP build (0x257498).
    t3Vector& operator+=(const t3Vector& v)
    {
        Vector.X += v.Vector.X;
        Vector.Y += v.Vector.Y;
        Vector.Z += v.Vector.Z;
        return *this;
    }
    // t3vect::operator-=(const t3vect&) in the PSP build (0x2574E4).
    t3Vector& operator-=(const t3Vector& v)
    {
        Vector.X -= v.Vector.X;
        Vector.Y -= v.Vector.Y;
        Vector.Z -= v.Vector.Z;
        return *this;
    }
    // The dot product (t3vect::operator*(const t3vect&) in the PSP build).
    float operator*(const t3Vector& v) const { return Vector.X * v.Vector.X + Vector.Y * v.Vector.Y + Vector.Z * v.Vector.Z; }
    // The cross product (t3vect::operator% in the PSP build).
    t3Vector operator%(const t3Vector& v) const { return t3Vector(Vector.Y * v.Vector.Z - Vector.Z * v.Vector.Y, Vector.Z * v.Vector.X - Vector.X * v.Vector.Z, Vector.X * v.Vector.Y - Vector.Y * v.Vector.X); }
    bool operator==(const t3Vector& v) const { return Vector.X == v.Vector.X && Vector.Y == v.Vector.Y && Vector.Z == v.Vector.Z; } // t3vect::operator==
    float operator~() const; // length (t3vect::operator~ in the PSP build)
    t3Vector operator!() const; // unit vector, or the vector itself when its length is 0 (t3vect::operator!)
    // The x, y and z of a four-component vector (t3Vector(const t4vect&) in the PSP build); defined after t4Vector.
    explicit inline t3Vector(const struct t4Vector& a);
    // Takes x, y and z from a four-component vector (operator=(const t3vect&) in the PSP build).
    inline t3Vector& operator=(const t4Vector& a);

    static const t3Vector Zero; // (0, 0, 0); t3vect::Zero in the PSP build
    static const t3Vector XAxis; // (1, 0, 0)
    static const t3Vector YAxis; // (0, 1, 0)
    static const t3Vector ZAxis; // (0, 0, 1)
};

inline t2Vector::t2Vector(const t3Vector& a)
{
    Vector.X = a.Vector.X;
    Vector.Y = a.Vector.Y;
}

// A 128-bit EE quadword (lq/sq, MMI registers): t4Vector::clear and t4Matrix::transpose.
typedef int tQuadWord __attribute__((mode(TI)));

// The components of a t4Vector (PSP name and layout): an anonymous union of Vector.X/Y/Z/W, Array.M[4], and the
// leading components as a t2vect (Vect2) and a t3vect (Vect3). The PSP build declares the operators and the
// Zero/Origin/XAxis/YAxis/ZAxis constants here; they are in t4Vector so far. No constructor, so t4Matrix's Rows can
// hold it in a union. Size 0x10, 16-byte aligned (the PS2 build copies it with lq/sq).
struct __attribute__((aligned(16))) t4vect {
    union {
        /* 0x0 */ struct {
            float X;
            float Y;
            float Z;
            float W;
        } Vector;
        /* 0x0 */ struct {
            float M[4];
        } Array;
        /* 0x0 */ t2vect Vect2;
        /* 0x0 */ t3vect Vect3;
    };
};

struct __attribute__((aligned(16))) t4Vector : t4vect {
    t4Vector() {} // empty in the original too: arrays of vectors run a constructor loop

    t4Vector(const t2Vector& v, float z_, float w_)
    {
        Vector.X = v.Vector.X;
        Vector.Y = v.Vector.Y;
        Vector.Z = z_;
        Vector.W = w_;
    }

    // PSP t4Vector::t4Vector(const t3vect&, float)
    t4Vector(const t3Vector& v, float w_)
    {
        Vector.X = v.Vector.X;
        Vector.Y = v.Vector.Y;
        Vector.Z = v.Vector.Z;
        Vector.W = w_;
    }

    t4Vector(float x_, float y_, float z_, float w_)
    {
        Vector.X = x_;
        Vector.Y = y_;
        Vector.Z = z_;
        Vector.W = w_;
    }

    inline void makeLength(float length); // PSP name: scales to the given length; defined after operator~
    // Zeroes all four components with one 128-bit store (t4vect::clear in the PSP build).
    void clear()
    {
        *reinterpret_cast<tQuadWord*>(this) = 0;
    }

    static const t4Vector Origin; // (0, 0, 0, 1); t4vect::Origin in the PSP build
    static const t4Vector Zero;   // (0, 0, 0, 0)
    static const t4Vector XAxis;  // (1, 0, 0, 0)
    static const t4Vector YAxis;  // (0, 1, 0, 0)
    static const t4Vector ZAxis;  // (0, 0, 1, 0)

    // PSP t4vect::operator==
    bool operator==(const t4Vector& v) const { return Vector.X == v.Vector.X && Vector.Y == v.Vector.Y && Vector.Z == v.Vector.Z && Vector.W == v.Vector.W; }
    // PSP t4vect::operator!=
    bool operator!=(const t4Vector& v) const { return Vector.X != v.Vector.X || Vector.Y != v.Vector.Y || Vector.Z != v.Vector.Z || Vector.W != v.Vector.W; }

    // Component i: 0-3 for x, y, z, w (PSP t4vect::operator[](int) const, which returns a copy). Returned by
    // reference: retail adds the index to the base as a pointer sum (base register first).
    const float& operator[](int i) const { return (&Vector.X)[i]; }

    // The component-wise product (t4vect::scale(const t4vect&) const in the PSP build).
    t4Vector scale(const t4Vector& s) const { return t4Vector(Vector.X * s.Vector.X, Vector.Y * s.Vector.Y, Vector.Z * s.Vector.Z, Vector.W * s.Vector.W); }

    inline void normalizeInPlace(); // PSP name; defined with the VU0 operators below
    inline t4Vector projectedOnto(const t4Vector& onto) const; // PSP name; defined after the dot product
};

inline t2Vector::t2Vector(const t4Vector& a)
{
    Vector.X = a.Vector.X;
    Vector.Y = a.Vector.Y;
}

// A quaternion (PSP name). setAxisAngle is defined in animation/animmodel.h.
struct t4Matrix;
struct tQuaternion;

struct tquat : public t4Vector {
    static const struct tQuaternion Identity; // (0, 0, 0, 1); PSP name and type
    tquat() {}
    void setAxisAngle(const t4Vector& axis, float angle);
    inline void setrotation(const t4Vector& axis, float angle); // PSP name; defined in eamath.h
    inline void rotate(const t4Vector& axis, float angle); // PSP name; defined in animation/animmodel.h
    tquat operator*(const t4Vector& b) const;
    inline tquat deriv(const t4Vector& w) const; // PSP name; the rate of change under angVel (VU0, below)
    t4Vector xform(const t4Vector& ip) const;
    inline t4Vector invxform(const t4Vector& ip) const; // PSP name; the inverse rotation (VU0, below)
    inline tquat invert() const; // PSP name; the inverse rotation (defined after tQuaternion)
    inline void getAngleAxis(float& angle, t4Vector& axis) const; // PSP name; defined after operator/
    void rotateto(const t4Vector& from, const t4Vector& to);    // PSP names; defined in bx/math3d.cpp
    void prerotateto(const t4Vector& r, const t4Vector& t);
    tquat slerp(float t, const tquat& other) const;
    inline void prerotate(const t4Vector& axis, float angle); // defined in animation/animmodel.h
    inline void normalize(); // PSP name; scales to unit length in place (VU0, below)
    inline void matrix(t4Matrix& mat) const; // PSP name; the rotation as a matrix (VU0, below)
    // The rotated x axis (PSP tquat::getXAxis).
    t4Vector getXAxis() const
    {
        return t4Vector(1.0f - 2.0f * (Vector.Y * Vector.Y + Vector.Z * Vector.Z), 2.0f * (Vector.X * Vector.Y + Vector.W * Vector.Z), 2.0f * (Vector.X * Vector.Z - Vector.W * Vector.Y), 0.0f);
    }
    // The rotated y axis (PSP tquat::getYAxis).
    t4Vector getYAxis() const
    {
        return t4Vector(2.0f * (Vector.Y * Vector.X - Vector.W * Vector.Z), 1.0f - 2.0f * (Vector.Z * Vector.Z + Vector.X * Vector.X), 2.0f * (Vector.Y * Vector.Z + Vector.W * Vector.X), 0.0f);
    }
    // The rotated z axis (PSP tquat::getZAxis).
    t4Vector getZAxis() const
    {
        return t4Vector(2.0f * (Vector.Z * Vector.X + Vector.W * Vector.Y), 2.0f * (Vector.Z * Vector.Y - Vector.W * Vector.X), 1.0f - 2.0f * (Vector.X * Vector.X + Vector.Y * Vector.Y), 0.0f);
    }
};

// A quaternion with its own constructors (PSP name; derives from tquat there too).
struct tQuaternion : public tquat {
    tQuaternion() {}
    tQuaternion(const tquat& a) { *static_cast<tquat*>(this) = a; } // PSP signature
    tQuaternion(float is, const t3Vector& v) // PSP signature and order
    {
        Vector.W = is;
        Vector.X = v.Vector.X;
        Vector.Y = v.Vector.Y;
        Vector.Z = v.Vector.Z;
    }
    tQuaternion(float is, float ix, float iy, float iz) // PSP signature: w first
    {
        Vector.W = is;
        Vector.X = ix;
        Vector.Y = iy;
        Vector.Z = iz;
    }
};

// The inverse rotation (PSP tquat::invert): x, y and z negated. The PSP returns a tQuaternion; a tquat filled w
// first matches better here (cWipeoutControl::updateLaunch, cHandplantMotion::init).
inline tquat tquat::invert() const
{
    tquat result;
    result.Vector.W = Vector.W;
    result.Vector.X = -Vector.X;
    result.Vector.Y = -Vector.Y;
    result.Vector.Z = -Vector.Z;
    return result;
}

// The quaternion product, in VU0 macro code.
inline tquat tquat::operator*(const t4Vector& b) const
{
    tquat result;
    asm("lqc2 $vf4, %1
"
                 "lqc2 $vf5, %2
"
                 "vmul.xyzw $vf7, $vf4, $vf5
"
                 "vopmula.xyz ACC, $vf4, $vf5
"
                 "vopmsub.xyz $vf6, $vf5, $vf4
"
                 "vmulaw.xyz ACC, $vf4, $vf5w
"
                 "vmaddaw.xyz ACC, $vf5, $vf4w
"
                 "vsubax.w ACC, $vf7, $vf7x
"
                 "vmsubay.w ACC, $vf0, $vf7y
"
                 "vmsubz.w $vf8, $vf0, $vf7z
"
                 "vmaddw.xyz $vf8, $vf6, $vf0w
"
                 "sqc2 $vf8, %0"
                 : "=m"(result)
                 : "m"(*this), "m"(b)
        : "memory");
    return result;
}

// The rate of change of the rotation under the angular velocity angVel (tquat::deriv in the PSP build), in VU0 macro
// code: 0.5 * angVel * q, with angVel taken as a pure quaternion. vf1.x holds the 0.5, passed as its bits
// (0x3F000000) so that it is built in an integer register, as retail does.
inline tquat tquat::deriv(const t4Vector& w) const
{
    tquat result;
    asm("qmtc2.ni %3, $vf1\n"
        "lqc2 $vf4, %1\n"
        "lqc2 $vf5, %2\n"
        "vsuba.w ACC, $vf0, $vf0\n"
        "vmsubx.w $vf2, $vf0, $vf1x\n"
        "vmul.xyz $vf7, $vf4, $vf5\n"
        "vmulw.xyz $vf3, $vf5, $vf4w\n"
        "vopmula.xyz ACC, $vf5, $vf4\n"
        "vopmsub.xyz $vf6, $vf4, $vf5\n"
        "vmulax.w ACC, $vf2, $vf7x\n"
        "vmadday.w ACC, $vf2, $vf7y\n"
        "vmaddz.w $vf8, $vf2, $vf7z\n"
        "vmulax.xyz ACC, $vf3, $vf1x\n"
        "vmaddx.xyz $vf8, $vf6, $vf1x\n"
        "sqc2 $vf8, %0"
        : "=m"(result)
        : "m"(*this), "m"(w), "r"(0x3F000000)
        : "memory");
    return result;
}

// Rotates a vector by the quaternion, in VU0 macro code (tquat::xform in the PSP build).
inline t4Vector tquat::xform(const t4Vector& ip) const
{
    t4Vector result;
    asm("lqc2 $vf4, %1\n"
                 "lqc2 $vf5, %2\n"
                 "vsub.w $vf8, $vf8, $vf8\n"
                 "vopmula.xyz ACC, $vf4, $vf5\n"
                 "vopmsub.xyz $vf6, $vf5, $vf4\n"
                 "vopmula.xyz ACC, $vf4, $vf6\n"
                 "vopmsub.xyz $vf7, $vf6, $vf4\n"
                 "vmulaw.xyz ACC, $vf5, $vf0w\n"
                 "vmaddaw.xyz ACC, $vf6, $vf4w\n"
                 "vmaddaw.xyz ACC, $vf6, $vf4w\n"
                 "vmaddaw.xyz ACC, $vf7, $vf0w\n"
                 "vmaddw.xyz $vf8, $vf7, $vf0w\n"
                 "sqc2 $vf8, %0"
                 : "=m"(result)
                 : "m"(*this), "m"(ip)
                 : "memory");
    return result;
}

// Rotates a vector by the inverse of the quaternion, in VU0 macro code (tquat::invxform in the PSP build): xform with
// the two w terms subtracted.
inline t4Vector tquat::invxform(const t4Vector& ip) const
{
    t4Vector result;
    asm("lqc2 $vf4, %1\n"
        "lqc2 $vf5, %2\n"
        "vsub.w $vf8, $vf8, $vf8\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf4\n"
        "vopmula.xyz ACC, $vf4, $vf6\n"
        "vopmsub.xyz $vf7, $vf6, $vf4\n"
        "vmulaw.xyz ACC, $vf5, $vf0w\n"
        "vmsubaw.xyz ACC, $vf6, $vf4w\n"
        "vmsubaw.xyz ACC, $vf6, $vf4w\n"
        "vmaddaw.xyz ACC, $vf7, $vf0w\n"
        "vmaddw.xyz $vf8, $vf7, $vf0w\n"
        "sqc2 $vf8, %0"
        : "=m"(result)
        : "m"(*this), "m"(ip)
        : "memory");
    return result;
}

inline t3Vector::t3Vector(const t4Vector& a)
{
    Vector.X = a.Vector.X;
    Vector.Y = a.Vector.Y;
    Vector.Z = a.Vector.Z;
}

inline t3Vector& t3Vector::operator=(const t4Vector& a)
{
    Vector.X = a.Vector.X;
    Vector.Y = a.Vector.Y;
    Vector.Z = a.Vector.Z;
    return *this;
}

// VU0 vector math: like the EA::Math helpers, these are inline asm in the original.
// Not volatile, with a "memory" clobber like operator+: retail schedules independent float work between the
// subtract and the copy of its result (cLookAtChaseAlgorithm::updateRotation, cAI::teleportRiderToEnd).
inline t4Vector operator-(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
                 "lqc2 $vf4, %2\n"
                 "vsub.xyzw $vf5, $vf3, $vf4\n"
                 "sqc2 $vf5, %0"
                 : "=m"(result)
                 : "o"(a), "o"(b)
                 : "memory");
    return result;
}

// The "memory" clobber is retail's, as on operator*(t4Vector, float): cAnimModel::applyOffset reloads its matrix
// pointer after the add.
inline t4Vector operator+(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vadd.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "o"(a), "o"(b)
        : "memory");
    return result;
}

// The "memory" clobber is retail's: code after a scale re-reads memory it could have kept in a register
// (cWipeoutMotion::throwRider reloads its cRider pointer). DevvyDont's decomp uses the same clobber. Adding it to
// operator- as well changed nothing and made initSpringNodes worse, so it is on this operator only. Unconfirmed
// like the rest of this file's asm (docs/problematic_functions.md).
inline t4Vector operator*(const t4Vector& a, float scale)
{
    t4Vector result;
    int bits;
    asm("mfc1 %1, %3\n"
        "lqc2 $vf4, %2\n"
        "qmtc2.ni %1, $vf3\n"
        "vmulx.xyzw $vf5, $vf4, $vf3x\n"
        "sqc2 $vf5, %0"
        : "=m"(result), "=&r"(bits)
        : "o"(a), "f"(scale)
        : "memory");
    return result;
}

// The same scale with the factor first (operator*(float, const t4vect&) in the PSP build).
inline t4Vector operator*(float a, const t4Vector& b) { return b * a; }

// The negated vector (t4vect::operator-() const in the PSP build): retail scales by -1 on VU0.
inline t4Vector operator-(const t4Vector& a) { return a * -1.0f; }

inline t4Vector operator/(const t4Vector& a, float divisor)
{
    t4Vector result;
    int bits; // a compiler-chosen scratch, as in operator*(t4Vector, float) (was a fixed $4)
    asm("mfc1 %1, %3\n"
                 "qmtc2.ni %1, $vf3\n"
                 "vdiv Q, $vf0w, $vf3x\n"
                 "lqc2 $vf4, %2\n"
                 "vwaitq\n"
                 "vmulq.xyzw $vf4, $vf4, Q\n"
                 "sqc2 $vf4, %0"
                 : "=m"(result), "=&r"(bits)
                 : "o"(a), "f"(divisor)
                 : "memory");
    return result;
}

// The cross product of the x, y and z components, with w set to 0 (t4vect::operator% in the PSP build).
inline t4Vector operator%(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf4, %1\n"
        "lqc2 $vf5, %2\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf4\n"
        "vsub.w $vf6, $vf6, $vf6\n"
        "sqc2 $vf6, %0"
        : "=m"(result)
        : "o"(a), "o"(b)
        : "memory");
    return result;
}

inline t4Vector& operator+=(t4Vector& a, const t4Vector& b)
{
    // noreorder inside the block: retail never lets the assembler move the sqc2 into a following delay slot.
    asm(".set push
"
        ".set noreorder
"
        "lqc2 $vf3, %1
"
                 "lqc2 $vf4, %2
"
                 "vadd.xyzw $vf5, $vf3, $vf4
"
                 "sqc2 $vf5, %0
"
        ".set pop"
                 : "=m"(a)
                 : "o"(a), "o"(b)
                 : "memory");
    return a;
}

inline t4Vector& operator-=(t4Vector& a, const t4Vector& b)
{
    // noreorder around the store only: retail keeps the sqc2 out of a following delay slot, and a block-wide
    // (cLookAtChaseAlgorithm::updateDropWithSpeed).
    asm(".set push\n"
        ".set noreorder\n"
        "lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vsub.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0\n"
        ".set pop"
        : "=m"(a)
        : "o"(a), "o"(b)
        : "memory");
    return a;
}

// noreorder around the store only, as in operator-=: retail keeps the sqc2 out of a following delay slot
// (tAvalancheNode::calculate, before fixVelocity).
inline t4Vector& operator*=(t4Vector& a, float scale)
{
    int bits;
    asm("mfc1 %1, %3
"
        "lqc2 $vf4, %2
"
        "qmtc2.ni %1, $vf3
"
        "vmulx.xyzw $vf5, $vf4, $vf3x
"
        ".set push\n"
        ".set noreorder\n"
        "sqc2 $vf5, %0\n"
        ".set pop"
        : "=m"(a), "=&r"(bits)
        : "o"(a), "f"(scale)
        : "memory");
    return a;
}

// Divides all four components by divisor in place (t4vect::operator/= in the PSP build): VU0 vdiv, as in operator/,
// with the result in vf5.
inline t4Vector& operator/=(t4Vector& a, float divisor)
{
    int bits;
    asm("mfc1 %1, %3\n"
                 "qmtc2.ni %1, $vf3\n"
                 "vdiv Q, $vf0w, $vf3x\n"
                 "lqc2 $vf4, %2\n"
                 "vwaitq\n"
                 "vmulq.xyzw $vf5, $vf4, Q\n"
                 "sqc2 $vf5, %0"
                 : "=m"(a), "=&r"(bits)
                 : "o"(a), "f"(divisor)
                 : "memory");
    return a;
}

// The length of the vector (t4vect::operator~ in the PSP build).
inline float operator~(const t4Vector& a)
{
    float result;
    int bits;
    asm("lqc2 $vf3, %2\n"
                 "vaddw.x $vf6, $vf0, $vf0w\n"
                 "vmul.xyzw $vf4, $vf3, $vf3\n"
                 "vadday.x ACC, $vf4, $vf4y\n"
                 "vmaddaz.x ACC, $vf6, $vf4z\n"
                 "vmaddw.x $vf4, $vf6, $vf4w\n"
                 "vsqrt Q, $vf4x\n"
                 "vwaitq\n"
                 "cfc2.ni %1, $vi22\n"
                 "mtc1 %1, %0"
                 : "=f"(result), "=r"(bits)
                 : "m"(a));
    return result;
}

// Scales the vector to the given length (t4vect::makeLength in the PSP build; its assert that the length is above 0
// is compiled out here).
inline void t4Vector::makeLength(float length) { *this *= length / ~*this; }

// Scales the quaternion to unit length in place (tquat::normalize in the PSP build; same VU0 code as operator!).
inline void tquat::normalize()
{
    asm("lqc2 $vf3, %0\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf3\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "vrsqrt Q, $vf0w, $vf4x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf3, Q\n"
        "sqc2 $vf5, %0"
        : "+m"(*this)
        :
        : "memory");
}

// The vector scaled to unit length (t4vect::operator! in the PSP build).
inline t4Vector operator!(const t4Vector& a)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf3\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "vrsqrt Q, $vf0w, $vf4x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf3, Q\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "m"(a)
        : "memory");
    return result;
}

// Divides all four components by the length.
inline void t4Vector::normalizeInPlace()
{
    float length = ~*this;
    int bits;
    // noreorder around the store only: retail keeps the sqc2 out of a following delay slot, and a block-wide
    // noreorder adds a hazard nop after the caller's mtc1 (cRider::applyJumpPop).
    asm("mfc1 %1, %2\n"
        "qmtc2.ni %1, $vf3\n"
        "vdiv Q, $vf0w, $vf3x\n"
        "lqc2 $vf4, %0\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf4, Q\n"
        ".set push\n"
        ".set noreorder\n"
        "sqc2 $vf5, %0\n"
        ".set pop"
        : "=m"(*this), "=&r"(bits)
        : "f"(length), "m"(*this));
}

// The dot product of all four components (t4vect::operator* in the PSP build).
inline float operator*(const t4Vector& a, const t4Vector& b)
{
    float result;
    int bits;
    asm("lqc2 $vf3, %2
"
        "lqc2 $vf5, %3
"
        "vaddw.x $vf6, $vf0, $vf0w
"
        "vmul.xyzw $vf4, $vf3, $vf5
"
        "vadday.x ACC, $vf4, $vf4y
"
        "vmaddaz.x ACC, $vf6, $vf4z
"
        "vmaddw.x $vf4, $vf6, $vf4w
"
        "qmfc2.ni %1, $vf4
"
        "mtc1 %1, %0"
        : "=f"(result), "=r"(bits)
        : "o"(a), "o"(b));
    return result;
}

// The component of the vector along onto (t4vect::projectedOnto in the PSP build).
inline t4Vector t4Vector::projectedOnto(const t4Vector& onto) const { return onto * ((*this * onto) / (onto * onto)); }

// An axis-aligned bounding box (names from the PSP debug info). Size 0x20.
struct tBoundBox {
    tBoundBox() {}
    // The box between two corners, with both w components 1. The 1.0f is one local, loaded before the corners
    // (cPS2ChunkResolve::resolve keeps it in its own register for all six boxes).
    tBoundBox(const t3Vector& min, const t3Vector& max)
    {
        float one = 1.0f;
        MinPoint.Vector.X = min.Vector.X;
        MinPoint.Vector.Y = min.Vector.Y;
        MinPoint.Vector.Z = min.Vector.Z;
        MinPoint.Vector.W = one;
        MaxPoint.Vector.X = max.Vector.X;
        MaxPoint.Vector.Y = max.Vector.Y;
        MaxPoint.Vector.Z = max.Vector.Z;
        MaxPoint.Vector.W = one;
    }
    // The box between two corners (PSP signature).
    tBoundBox(const t4Vector& min, const t4Vector& max) : MinPoint(min), MaxPoint(max) {}
    tBoundBox(const t4Vector& degeneratePoint)
    {
        MinPoint = degeneratePoint;
        MaxPoint = degeneratePoint;
    }
    t4Vector getCenter() { return (MinPoint + MaxPoint) * 0.5f; } // PSP name
    // True when the box between min and max overlaps this one, touching included (PSP name and spelling).
    bool isOverlaping(const t3Vector& imin, const t3Vector& imax) const
    {
        return MinPoint.Vector.X <= imax.Vector.X && MaxPoint.Vector.X >= imin.Vector.X && MinPoint.Vector.Y <= imax.Vector.Y && MaxPoint.Vector.Y >= imin.Vector.Y
            && MinPoint.Vector.Z <= imax.Vector.Z && MaxPoint.Vector.Z >= imin.Vector.Z;
    }
    // True when the boxes overlap, touching included (PSP name and spelling).
    bool isOverlaping(const tBoundBox& b) const
    {
        return MinPoint.Vector.X <= b.MaxPoint.Vector.X && MaxPoint.Vector.X >= b.MinPoint.Vector.X && MinPoint.Vector.Y <= b.MaxPoint.Vector.Y
            && MaxPoint.Vector.Y >= b.MinPoint.Vector.Y && MinPoint.Vector.Z <= b.MaxPoint.Vector.Z && MaxPoint.Vector.Z >= b.MinPoint.Vector.Z;
    }
    // Grows the box by amount on every side.
    // Grows the box to take in the point (PSP tBoundBox::add(const t4vect&)).
    void add(const t4Vector& p)
    {
        if (p.Vector.X < MinPoint.Vector.X) {
            MinPoint.Vector.X = p.Vector.X;
        }
        if (p.Vector.Y < MinPoint.Vector.Y) {
            MinPoint.Vector.Y = p.Vector.Y;
        }
        if (p.Vector.Z < MinPoint.Vector.Z) {
            MinPoint.Vector.Z = p.Vector.Z;
        }
        if (p.Vector.X > MaxPoint.Vector.X) {
            MaxPoint.Vector.X = p.Vector.X;
        }
        if (p.Vector.Y > MaxPoint.Vector.Y) {
            MaxPoint.Vector.Y = p.Vector.Y;
        }
        if (p.Vector.Z > MaxPoint.Vector.Z) {
            MaxPoint.Vector.Z = p.Vector.Z;
        }
    }
    void expand(float d)
    {
        t4Vector delta;
        delta.Vector.X = d;
        delta.Vector.Y = d;
        delta.Vector.Z = d;
        delta.Vector.W = 0.0f;
        MinPoint -= delta;
        MaxPoint += delta;
    }

    /* 0x00 */ t4Vector MinPoint;
    /* 0x10 */ t4Vector MaxPoint;
};

// A 3x3 matrix (PSP t3Matrix / t3mat). Size 0x24.
struct t3Matrix {
    static const t3Matrix Identity; // PSP name (t3mat::Identity)
    t3Matrix() {}
    // The nine elements column by column, matching t4Matrix's constructor.
    t3Matrix(float c00, float c01, float c02, float c10, float c11, float c12, float c20, float c21, float c22)
    {
        Matrix.M[0][0] = c00;
        Matrix.M[1][0] = c01;
        Matrix.M[2][0] = c02;
        Matrix.M[0][1] = c10;
        Matrix.M[1][1] = c11;
        Matrix.M[2][1] = c12;
        Matrix.M[0][2] = c20;
        Matrix.M[1][2] = c21;
        Matrix.M[2][2] = c22;
    }
    // A copy of Identity (PSP name).
    void setIdentity() { *this = Identity; }
    float* operator[](int row) { return Matrix.M[row]; }
    const float* operator[](int row) const { return Matrix.M[row]; }
    // The matrix times the x, y and z of v; w is passed through (PSP: t3mat::operator*(const t4vect&)).
    t4Vector operator*(const t4Vector& v) const
    {
        t4Vector r;
        r.Vector.X = Matrix.M[0][0] * v.Vector.X + Matrix.M[1][0] * v.Vector.Y + Matrix.M[2][0] * v.Vector.Z;
        r.Vector.Y = Matrix.M[0][1] * v.Vector.X + Matrix.M[1][1] * v.Vector.Y + Matrix.M[2][1] * v.Vector.Z;
        r.Vector.Z = Matrix.M[0][2] * v.Vector.X + Matrix.M[1][2] * v.Vector.Y + Matrix.M[2][2] * v.Vector.Z;
        r.Vector.W = v.Vector.W;
        return r;
    }
    // The matrix times v (PSP: t3mat::operator*(const t3vect&), inline there).
    t3Vector operator*(const t3Vector& v) const
    {
        t3Vector r;
        r.Vector.X = Matrix.M[0][0] * v.Vector.X + Matrix.M[1][0] * v.Vector.Y + Matrix.M[2][0] * v.Vector.Z;
        r.Vector.Y = Matrix.M[0][1] * v.Vector.X + Matrix.M[1][1] * v.Vector.Y + Matrix.M[2][1] * v.Vector.Z;
        r.Vector.Z = Matrix.M[0][2] * v.Vector.X + Matrix.M[1][2] * v.Vector.Y + Matrix.M[2][2] * v.Vector.Z;
        return r;
    }
    t3Matrix operator*(float scale) const
    {
        t3Matrix r;
        r.Matrix.M[0][0] = Matrix.M[0][0] * scale;
        r.Matrix.M[0][1] = Matrix.M[0][1] * scale;
        r.Matrix.M[0][2] = Matrix.M[0][2] * scale;
        r.Matrix.M[1][0] = Matrix.M[1][0] * scale;
        r.Matrix.M[1][1] = Matrix.M[1][1] * scale;
        r.Matrix.M[1][2] = Matrix.M[1][2] * scale;
        r.Matrix.M[2][0] = Matrix.M[2][0] * scale;
        r.Matrix.M[2][1] = Matrix.M[2][1] * scale;
        r.Matrix.M[2][2] = Matrix.M[2][2] * scale;
        return r;
    }
    // Replaces the matrix with its inverse: the adjugate over the determinant (PSP name).
    // The product in the order the vector product uses: (a * b) * v = b * (a * v) (PSP: t3mat::operator*(const t3mat&)).
    t3Matrix operator*(const t3Matrix& o) const
    {
        t3Matrix r;
        r.Matrix.M[0][0] = Matrix.M[0][0] * o.Matrix.M[0][0] + Matrix.M[1][0] * o.Matrix.M[0][1]
            + Matrix.M[2][0] * o.Matrix.M[0][2];
        r.Matrix.M[1][0] = Matrix.M[0][0] * o.Matrix.M[1][0] + Matrix.M[1][0] * o.Matrix.M[1][1]
            + Matrix.M[2][0] * o.Matrix.M[1][2];
        r.Matrix.M[2][0] = Matrix.M[0][0] * o.Matrix.M[2][0] + Matrix.M[1][0] * o.Matrix.M[2][1]
            + Matrix.M[2][0] * o.Matrix.M[2][2];
        r.Matrix.M[0][1] = Matrix.M[0][1] * o.Matrix.M[0][0] + Matrix.M[1][1] * o.Matrix.M[0][1]
            + Matrix.M[2][1] * o.Matrix.M[0][2];
        r.Matrix.M[1][1] = Matrix.M[0][1] * o.Matrix.M[1][0] + Matrix.M[1][1] * o.Matrix.M[1][1]
            + Matrix.M[2][1] * o.Matrix.M[1][2];
        r.Matrix.M[2][1] = Matrix.M[0][1] * o.Matrix.M[2][0] + Matrix.M[1][1] * o.Matrix.M[2][1]
            + Matrix.M[2][1] * o.Matrix.M[2][2];
        r.Matrix.M[0][2] = Matrix.M[0][2] * o.Matrix.M[0][0] + Matrix.M[1][2] * o.Matrix.M[0][1]
            + Matrix.M[2][2] * o.Matrix.M[0][2];
        r.Matrix.M[1][2] = Matrix.M[0][2] * o.Matrix.M[1][0] + Matrix.M[1][2] * o.Matrix.M[1][1]
            + Matrix.M[2][2] * o.Matrix.M[1][2];
        r.Matrix.M[2][2] = Matrix.M[0][2] * o.Matrix.M[2][0] + Matrix.M[1][2] * o.Matrix.M[2][1]
            + Matrix.M[2][2] * o.Matrix.M[2][2];
        return r;
    }
    // Scales every element (PSP: t3mat::operator*=(float)).
    t3Matrix& operator*=(float scale)
    {
        Matrix.M[0][0] *= scale;
        Matrix.M[0][1] *= scale;
        Matrix.M[0][2] *= scale;
        Matrix.M[1][0] *= scale;
        Matrix.M[1][1] *= scale;
        Matrix.M[1][2] *= scale;
        Matrix.M[2][0] *= scale;
        Matrix.M[2][1] *= scale;
        Matrix.M[2][2] *= scale;
        return *this;
    }
    // Multiplies in place: *this = *this * o (PSP: t3mat::operator*=(const t3mat&)).
    t3Matrix& operator*=(const t3Matrix& o)
    {
        t3Matrix t = *this;
        Matrix.M[0][0] = t.Matrix.M[0][0] * o.Matrix.M[0][0] + t.Matrix.M[1][0] * o.Matrix.M[0][1]
            + t.Matrix.M[2][0] * o.Matrix.M[0][2];
        Matrix.M[1][0] = t.Matrix.M[0][0] * o.Matrix.M[1][0] + t.Matrix.M[1][0] * o.Matrix.M[1][1]
            + t.Matrix.M[2][0] * o.Matrix.M[1][2];
        Matrix.M[2][0] = t.Matrix.M[0][0] * o.Matrix.M[2][0] + t.Matrix.M[1][0] * o.Matrix.M[2][1]
            + t.Matrix.M[2][0] * o.Matrix.M[2][2];
        Matrix.M[0][1] = t.Matrix.M[0][1] * o.Matrix.M[0][0] + t.Matrix.M[1][1] * o.Matrix.M[0][1]
            + t.Matrix.M[2][1] * o.Matrix.M[0][2];
        Matrix.M[1][1] = t.Matrix.M[0][1] * o.Matrix.M[1][0] + t.Matrix.M[1][1] * o.Matrix.M[1][1]
            + t.Matrix.M[2][1] * o.Matrix.M[1][2];
        Matrix.M[2][1] = t.Matrix.M[0][1] * o.Matrix.M[2][0] + t.Matrix.M[1][1] * o.Matrix.M[2][1]
            + t.Matrix.M[2][1] * o.Matrix.M[2][2];
        Matrix.M[0][2] = t.Matrix.M[0][2] * o.Matrix.M[0][0] + t.Matrix.M[1][2] * o.Matrix.M[0][1]
            + t.Matrix.M[2][2] * o.Matrix.M[0][2];
        Matrix.M[1][2] = t.Matrix.M[0][2] * o.Matrix.M[1][0] + t.Matrix.M[1][2] * o.Matrix.M[1][1]
            + t.Matrix.M[2][2] * o.Matrix.M[1][2];
        Matrix.M[2][2] = t.Matrix.M[0][2] * o.Matrix.M[2][0] + t.Matrix.M[1][2] * o.Matrix.M[2][1]
            + t.Matrix.M[2][2] * o.Matrix.M[2][2];
        return *this;
    }
    // Rotation by angle radians about axis (PSP names: t3mat::setRotation and t3mat::rotate). Defined in eamath.h.
    inline void setRotation(const t3Vector& axis, float angle);
    inline void rotate(const t3Vector& axis, float angle);
    // Swaps rows and columns (PSP name).
    void transpose()
    {
        float t = Matrix.M[0][1];
        Matrix.M[0][1] = Matrix.M[1][0];
        Matrix.M[1][0] = t;
        t = Matrix.M[0][2];
        Matrix.M[0][2] = Matrix.M[2][0];
        Matrix.M[2][0] = t;
        t = Matrix.M[1][2];
        Matrix.M[1][2] = Matrix.M[2][1];
        Matrix.M[2][1] = t;
    }
    void invert()
    {
        t3Matrix adj;
        adj.Matrix.M[0][0] = Matrix.M[1][1] * Matrix.M[2][2] - Matrix.M[1][2] * Matrix.M[2][1];
        adj.Matrix.M[0][1] = Matrix.M[2][1] * Matrix.M[0][2] - Matrix.M[2][2] * Matrix.M[0][1];
        adj.Matrix.M[0][2] = Matrix.M[0][1] * Matrix.M[1][2] - Matrix.M[0][2] * Matrix.M[1][1];
        adj.Matrix.M[1][0] = Matrix.M[2][0] * Matrix.M[1][2] - Matrix.M[2][2] * Matrix.M[1][0];
        adj.Matrix.M[1][1] = Matrix.M[0][0] * Matrix.M[2][2] - Matrix.M[0][2] * Matrix.M[2][0];
        adj.Matrix.M[1][2] = Matrix.M[1][0] * Matrix.M[0][2] - Matrix.M[1][2] * Matrix.M[0][0];
        adj.Matrix.M[2][0] = Matrix.M[1][0] * Matrix.M[2][1] - Matrix.M[1][1] * Matrix.M[2][0];
        adj.Matrix.M[2][1] = Matrix.M[2][0] * Matrix.M[0][1] - Matrix.M[2][1] * Matrix.M[0][0];
        adj.Matrix.M[2][2] = Matrix.M[0][0] * Matrix.M[1][1] - Matrix.M[0][1] * Matrix.M[1][0];
        float det = Matrix.M[0][0] * adj.Matrix.M[0][0] + Matrix.M[1][0] * adj.Matrix.M[0][1]
            + Matrix.M[2][0] * adj.Matrix.M[0][2];
        det = 1.0f / det;
        *this = adj * det;
    }

    // PSP names (t3mat's anonymous union): the elements by row and column, the 9 elements in a row, and the rows
    // as vectors.
    union {
        /* 0x00 */ struct {
            float M[3][3];
        } Matrix;
        /* 0x00 */ struct {
            float M[9];
        } Array;
        /* 0x00 */ struct {
            t3vect XAxis;
            t3vect YAxis;
            t3vect ZAxis;
        } Rows;
    };
};

// The PSP build derives t4Matrix from t4mat, which holds the elements in an anonymous union (below) and declares
// the operators; here they are all in t4Matrix. Size 0x40, 16-byte aligned. The rows are t4vects, which have no
// constructor: retail constructs matrices without the loop that four t4Vectors would need.
struct __attribute__((aligned(16))) t4Matrix {
    t4Matrix() {} // empty, like t4Vector's: arrays of matrices run a constructor loop
    // PSP name (t4Matrix::t4Matrix(float x16)): the arguments fill the matrix a column at a time, the order of the
    // PSP constructor's stores.
    t4Matrix(float m00, float m10, float m20, float m30, float m01, float m11, float m21, float m31, float m02,
             float m12, float m22, float m32, float m03, float m13, float m23, float m33)
    {
        Matrix.M[0][0] = m00;
        Matrix.M[1][0] = m10;
        Matrix.M[2][0] = m20;
        Matrix.M[3][0] = m30;
        Matrix.M[0][1] = m01;
        Matrix.M[1][1] = m11;
        Matrix.M[2][1] = m21;
        Matrix.M[3][1] = m31;
        Matrix.M[0][2] = m02;
        Matrix.M[1][2] = m12;
        Matrix.M[2][2] = m22;
        Matrix.M[3][2] = m32;
        Matrix.M[0][3] = m03;
        Matrix.M[1][3] = m13;
        Matrix.M[2][3] = m23;
        Matrix.M[3][3] = m33;
    }
    // VU0 copy, like operator=: retail copies a returned matrix with lqc2/sqc2, not lq/sq. noreorder as in
    // operator=: retail never has the last sqc2 in a jr's delay slot (cRider::getRoot ends with jr ra; nop).
    t4Matrix(const t4Matrix& other)
    {
        asm volatile(".set push\n"
                     ".set noreorder\n"
                     "lqc2 $vf1, 0x0(%1)\n"
                     "lqc2 $vf2, 0x10(%1)\n"
                     "lqc2 $vf3, 0x20(%1)\n"
                     "lqc2 $vf4, 0x30(%1)\n"
                     "sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)\n"
                     ".set pop"
                     :
                     : "r"(this), "r"(&other)
                     : "memory");
    }

    // PSP names (t4mat's anonymous union): the elements by row and column, the 16 elements in a row, and the rows
    // as vectors (the axes and the translation).
    union {
        /* 0x00 */ struct {
            float M[4][4];
        } Matrix;
        /* 0x00 */ struct {
            float M[16];
        } Array;
        /* 0x00 */ struct {
            t4vect XAxis;
            t4vect YAxis;
            t4vect ZAxis;
            t4vect Offset;
        } Rows;
    };

    static const t4Matrix Zero;
    static const t4Matrix Identity;

    // VU0 copy of all four rows (t4Matrix::operator= in the PSP build).
    t4Matrix& operator=(const t4Matrix& other)
    {
        // noreorder only inside this block: the assembler must not move the last sqc2 into a following
        // jr's delay slot (cMeshAnimFrame::init ends with jr ra; nop in retail).
        asm volatile(".set push\n"
                     ".set noreorder\n"
                     "lqc2 $vf1, 0x0(%1)\n"
                     "lqc2 $vf2, 0x10(%1)\n"
                     "lqc2 $vf3, 0x20(%1)\n"
                     "lqc2 $vf4, 0x30(%1)\n"
                     "sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)\n"
                     ".set pop"
                     :
                     : "r"(this), "r"(&other)
                     : "memory");
        return *this;
    }

    // VU0 scale of every row (t4mat::operator*= in the PSP build).
    void operator*=(float scale)
    {
        int temp;
        asm volatile("mfc1 %0, %2\n"
                     "lqc2 $vf4, 0x0(%1)\n"
                     "qmtc2.ni %0, $vf3\n"
                     "lqc2 $vf5, 0x10(%1)\n"
                     "lqc2 $vf6, 0x20(%1)\n"
                     "lqc2 $vf7, 0x30(%1)\n"
                     "vmulx.xyzw $vf8, $vf4, $vf3x\n"
                     "vmulx.xyzw $vf9, $vf5, $vf3x\n"
                     "vmulx.xyzw $vf10, $vf6, $vf3x\n"
                     "vmulx.xyzw $vf11, $vf7, $vf3x\n"
                     "sqc2 $vf8, 0x0(%1)\n"
                     "sqc2 $vf9, 0x10(%1)\n"
                     "sqc2 $vf10, 0x20(%1)\n"
                     "sqc2 $vf11, 0x30(%1)"
                     : "=&r"(temp)
                     : "r"(this), "f"(scale)
                     : "memory");
    }

    // Each row scaled by one component of s: row 0 by s.Vector.X, row 1 by s.Vector.Y, row 2 by s.Vector.Z, row 3 by s.Vector.W
    // (t4mat::scale(const t4vect&) const in the PSP build; VU0 as in retail cSnowBox::cSnowBox).
    t4Matrix scale(const t4Vector& s) const
    {
        t4Matrix result;
        asm volatile("lqc2 $vf1, %0\n"
                     "lqc2 $vf4, 0x0(%1)\n"
                     "lqc2 $vf5, 0x10(%1)\n"
                     "lqc2 $vf6, 0x20(%1)\n"
                     "lqc2 $vf7, 0x30(%1)\n"
                     "vmulx.xyzw $vf8, $vf4, $vf1x\n"
                     "vmuly.xyzw $vf9, $vf5, $vf1y\n"
                     "vmulz.xyzw $vf10, $vf6, $vf1z\n"
                     "vmulw.xyzw $vf11, $vf7, $vf1w\n"
                     "sqc2 $vf8, 0x0(%2)\n"
                     "sqc2 $vf9, 0x10(%2)\n"
                     "sqc2 $vf10, 0x20(%2)\n"
                     "sqc2 $vf11, 0x30(%2)"
                     :
                     : "o"(s), "r"(this), "r"(&result)
                     : "memory");
        return result;
    }

    // The same scaling, written straight into out (retail cAnimModel::transform scales into its matrix table
    // without a temporary; the PSP build has no such overload).
    void scale(const t4Vector& s, t4Matrix& out) const
    {
        // noreorder only inside this block, like operator= above: retail ends the function with jr ra; nop.
        asm volatile(".set push\n"
                     ".set noreorder\n"
                     "lqc2 $vf1, %0\n"
                     "lqc2 $vf4, 0x0(%1)\n"
                     "lqc2 $vf5, 0x10(%1)\n"
                     "lqc2 $vf6, 0x20(%1)\n"
                     "lqc2 $vf7, 0x30(%1)\n"
                     "vmulx.xyzw $vf8, $vf4, $vf1x\n"
                     "vmuly.xyzw $vf9, $vf5, $vf1y\n"
                     "vmulz.xyzw $vf10, $vf6, $vf1z\n"
                     "vmulw.xyzw $vf11, $vf7, $vf1w\n"
                     "sqc2 $vf8, 0x0(%2)\n"
                     "sqc2 $vf9, 0x10(%2)\n"
                     "sqc2 $vf10, 0x20(%2)\n"
                     "sqc2 $vf11, 0x30(%2)\n"
                     ".set pop"
                     :
                     : "o"(s), "r"(this), "r"(&out)
                     : "memory");
    }

    // VU0 matrix product, rows of this times other (t4mat::operator*(const t4mat&) const in the PSP build):
    // row i of the result is this[i].Vector.X * other[0] + this[i].Vector.Y * other[1] + this[i].Vector.Z * other[2] +
    // this[i].Vector.W * other[3]. noreorder around the last store: retail keeps it out of a following branch's delay
    // slot (cDeadFadeNode's constructor).
    t4Matrix operator*(const t4Matrix& other) const
    {
        t4Matrix result;
        asm volatile("lqc2 $vf4, 0x0(%1)\n"
                     "lqc2 $vf5, 0x10(%1)\n"
                     "lqc2 $vf6, 0x20(%1)\n"
                     "lqc2 $vf7, 0x30(%1)\n"
                     "lqc2 $vf8, 0x0(%2)\n"
                     "lqc2 $vf9, 0x10(%2)\n"
                     "lqc2 $vf10, 0x20(%2)\n"
                     "lqc2 $vf11, 0x30(%2)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "vmulax.xyzw ACC, $vf4, $vf9x\n"
                     "vmadday.xyzw ACC, $vf5, $vf9y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
                     "vmaddw.xyzw $vf13, $vf7, $vf9w\n"
                     "vmulax.xyzw ACC, $vf4, $vf10x\n"
                     "vmadday.xyzw ACC, $vf5, $vf10y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
                     "vmaddw.xyzw $vf14, $vf7, $vf10w\n"
                     "vmulax.xyzw ACC, $vf4, $vf11x\n"
                     "vmadday.xyzw ACC, $vf5, $vf11y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
                     "vmaddw.xyzw $vf15, $vf7, $vf11w\n"
                     "sqc2 $vf12, 0x0(%0)\n"
                     "sqc2 $vf13, 0x10(%0)\n"
                     "sqc2 $vf14, 0x20(%0)\n"
                     ".set push\n"
                     ".set noreorder\n"
                     "sqc2 $vf15, 0x30(%0)\n"
                     ".set pop"
                     :
                     : "r"(&result), "r"(&other), "r"(this)
                     : "memory");
        return result;
    }

    // Rotation by the Euler angles in rot (x, then y, then z) with pos as the offset row (t4mat::makeAnimMat in the
    // PSP build). Defined in eamath.h.
    inline void makeAnimMat(const t3Vector& pos, const t3Vector& rot);
    // The derivative rotation for the Euler angles in rot, from y and z only (t4mat::makeAnimDerivMat in the PSP
    // build). Defined in eamath.h.
    inline void makeAnimDerivMat(const t3Vector& rot);
    // Rotation by angle radians about axis (unit length, w 0), with no offset (t4mat::setRotation in the PSP
    // build). Defined in eamath.h.
    inline void setRotation(const t4Vector& axis, float angle);
    // Rotates the matrix about axis by angle, keeping its offset (t4mat::preRotate in the PSP build). Defined in
    // eamath.h.
    inline void preRotate(const t4Vector& axis, float angle);

    // Moves the offset row to this * v, on VU0 (t4mat::translate in the PSP build; v.Vector.W is 1).
    // The rows are read and written through one base register, as retail does (cSimpleCamera::updateCamMat).
    void translate(const t4Vector& v)
    {
        asm volatile("lqc2 $vf4, 0x0(%0)\n"
                     "lqc2 $vf5, 0x10(%0)\n"
                     "lqc2 $vf6, 0x20(%0)\n"
                     "lqc2 $vf7, 0x30(%0)\n"
                     "lqc2 $vf8, %1\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "sqc2 $vf12, 0x30(%0)"
                     :
                     : "r"(this), "m"(v)
                     : "memory");
    }
    // Rotates by angle about axis (t4mat::rotate in the PSP build). Defined in eamath.h.
    inline void rotate(const t4Vector& axis, float angle);

    // VU0 product in place: row i becomes other[i].Vector.X * this[0] + other[i].Vector.Y * this[1] + other[i].Vector.Z * this[2] +
    // other[i].Vector.W * this[3] (t4mat::operator*=(const t4mat&) in the PSP build).
    void operator*=(const t4Matrix& other)
    {
        asm volatile("lqc2 $vf4, 0x0(%0)\n"
                     "lqc2 $vf5, 0x10(%0)\n"
                     "lqc2 $vf6, 0x20(%0)\n"
                     "lqc2 $vf7, 0x30(%0)\n"
                     "lqc2 $vf8, 0x0(%1)\n"
                     "lqc2 $vf9, 0x10(%1)\n"
                     "lqc2 $vf10, 0x20(%1)\n"
                     "lqc2 $vf11, 0x30(%1)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                     "vmulax.xyzw ACC, $vf4, $vf9x\n"
                     "vmadday.xyzw ACC, $vf5, $vf9y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
                     "vmaddw.xyzw $vf13, $vf7, $vf9w\n"
                     "vmulax.xyzw ACC, $vf4, $vf10x\n"
                     "vmadday.xyzw ACC, $vf5, $vf10y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
                     "vmaddw.xyzw $vf14, $vf7, $vf10w\n"
                     "vmulax.xyzw ACC, $vf4, $vf11x\n"
                     "vmadday.xyzw ACC, $vf5, $vf11y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
                     "vmaddw.xyzw $vf15, $vf7, $vf11w\n"
                     "sqc2 $vf12, 0x0(%0)\n"
                     "sqc2 $vf13, 0x10(%0)\n"
                     "sqc2 $vf14, 0x20(%0)\n"
                     "sqc2 $vf15, 0x30(%0)"
                     :
                     : "r"(this), "r"(&other)
                     : "memory");
    }

    // The first three rows (t4mat::getXAxis, getYAxis and getZAxis in the PSP build).
    t4Vector getXAxis() const { return static_cast<const t4Vector&>(Rows.XAxis); }
    t4Vector getYAxis() const { return static_cast<const t4Vector&>(Rows.YAxis); }
    t4Vector getZAxis() const { return static_cast<const t4Vector&>(Rows.ZAxis); }

    // The translation row (t4mat::getOffset in the PSP build).
    t4Vector getOffset() const { return static_cast<const t4Vector&>(Rows.Offset); }
    // The rotation part (PSP name).
    t3Matrix as3Matrix() const
    {
        t3Matrix r;
        r.Matrix.M[0][0] = Matrix.M[0][0];
        r.Matrix.M[0][1] = Matrix.M[0][1];
        r.Matrix.M[0][2] = Matrix.M[0][2];
        r.Matrix.M[1][0] = Matrix.M[1][0];
        r.Matrix.M[1][1] = Matrix.M[1][1];
        r.Matrix.M[1][2] = Matrix.M[1][2];
        r.Matrix.M[2][0] = Matrix.M[2][0];
        r.Matrix.M[2][1] = Matrix.M[2][1];
        r.Matrix.M[2][2] = Matrix.M[2][2];
        return r;
    }

    // Sets the translation row (t4mat::setOffset in the PSP build).
    void setOffset(const t4Vector& offset) { Rows.Offset = offset; }

    // Set the first three rows (t4mat::setXAxis, setYAxis and setZAxis in the PSP build).
    void setXAxis(const t4Vector& axis) { Rows.XAxis = axis; }
    void setYAxis(const t4Vector& axis) { Rows.YAxis = axis; }
    void setZAxis(const t4Vector& axis) { Rows.ZAxis = axis; }

    // Transposes the matrix in place with the EE's 128-bit MMI word interleaves (t4mat::transpose in the PSP
    // build). The rows go through operands, so GCC picks the registers per call site as retail does.
    void transpose()
    {
        tQuadWord row0, row1, row2, row3, lo01, hi01, lo23, hi23;
        asm volatile("lq %0, 0x0(%8)\n"
                     "lq %1, 0x10(%8)\n"
                     "lq %2, 0x20(%8)\n"
                     "lq %3, 0x30(%8)\n"
                     "pextlw %4, %1, %0\n"
                     "pextuw %5, %1, %0\n"
                     "pextlw %6, %3, %2\n"
                     "pextuw %7, %3, %2\n"
                     "pcpyld %0, %6, %4\n"
                     "pcpyud %1, %4, %6\n"
                     "pcpyld %2, %7, %5\n"
                     "pcpyud %3, %5, %7\n"
                     "sq %0, 0x0(%8)\n"
                     "sq %1, 0x10(%8)\n"
                     "sq %2, 0x20(%8)\n"
                     "sq %3, 0x30(%8)"
                     : "=&r"(row0), "=&r"(row1), "=&r"(row2), "=&r"(row3), "=&r"(lo01), "=&r"(hi01), "=&r"(lo23),
                       "=&r"(hi23)
                     : "r"(this)
                     : "memory");
    }

    // Inverts the matrix in place, assuming its first three rows are a rotation (t4mat::transposeInverse in the
    // PSP build). Defined after operator*(const t4Matrix&, const t4Vector&).
    inline void transposeInverse();

    // Takes v back through the matrix, assuming its first three rows are a rotation: removes the offset
    // (scaled by v.Vector.W) and multiplies by the transposed rotation (t4mat::invMult in the PSP build).
    t4Vector invMult(const t4Vector& v) const
    {
        t4Vector result;
        t4Vector d = v - v.Vector.W * getOffset();
        result.Vector.X = Matrix.M[0][0] * d.Vector.X + Matrix.M[0][1] * d.Vector.Y + Matrix.M[0][2] * d.Vector.Z;
        result.Vector.Y = Matrix.M[1][0] * d.Vector.X + Matrix.M[1][1] * d.Vector.Y + Matrix.M[1][2] * d.Vector.Z;
        result.Vector.Z = Matrix.M[2][0] * d.Vector.X + Matrix.M[2][1] * d.Vector.Y + Matrix.M[2][2] * d.Vector.Z;
        result.Vector.W = v.Vector.W;
        return result;
    }

    // VU0 copy of the identity matrix (t4mat::setIdentity in the PSP build).
    void setIdentity()
    {
        asm volatile("lqc2 $vf1, 0x0(%1)\n"
                     "lqc2 $vf2, 0x10(%1)\n"
                     "lqc2 $vf3, 0x20(%1)\n"
                     "lqc2 $vf4, 0x30(%1)\n"
                     "sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)"
                     :
                     : "r"(this), "r"(&Identity)
                     : "memory");
    }
};

// Transforms a vector by a matrix, on VU0 (t4mat::operator*(const t4vect&) in the PSP build).
inline t4Vector operator*(const t4Matrix& m, const t4Vector& v)
{
    t4Vector result;
    asm("lqc2 $vf8, %2
"
                 "lqc2 $vf4, 0x0(%1)
"
                 "lqc2 $vf5, 0x10(%1)
"
                 "lqc2 $vf6, 0x20(%1)
"
                 "lqc2 $vf7, 0x30(%1)
"
                 "vmulax.xyzw ACC, $vf4, $vf8x
"
                 "vmadday.xyzw ACC, $vf5, $vf8y
"
                 "vmaddaz.xyzw ACC, $vf6, $vf8z
"
                 "vmaddw.xyzw $vf12, $vf7, $vf8w
"
                 "sqc2 $vf12, %0"
                 : "=m"(result)
                 : "r"(&m), "o"(v)
                 : "memory");
    return result;
}

inline void t4Matrix::transposeInverse()
{
    float swap;
    swap = Matrix.M[0][1];
    Matrix.M[0][1] = Matrix.M[1][0];
    Matrix.M[1][0] = swap;
    swap = Matrix.M[0][2];
    Matrix.M[0][2] = Matrix.M[2][0];
    Matrix.M[2][0] = swap;
    swap = Matrix.M[1][2];
    Matrix.M[1][2] = Matrix.M[2][1];
    Matrix.M[2][1] = swap;
    t4Vector offset = -getOffset();
    offset.Vector.W = 0.0f;
    offset = *this * offset;
    offset.Vector.W = 1.0f;
    setOffset(offset);
}

// local * parent (local in parent space), with the translation of local scaled first (a global helper in the PSP
// build).
inline t4Matrix animscalemult(const t4Matrix& r, const t4Matrix& l, const t4Vector& s)
{
    t4Matrix scaled;
    scaled.Rows.XAxis = l.getXAxis();
    scaled.Rows.YAxis = l.getYAxis();
    scaled.Rows.ZAxis = l.getZAxis();
    t4Vector scaledOffset;
    t4Vector offset = l.getOffset();
    scaledOffset.Vector.X = offset.Vector.X * s.Vector.X;
    scaledOffset.Vector.Y = offset.Vector.Y * s.Vector.Y;
    scaledOffset.Vector.Z = offset.Vector.Z * s.Vector.Z;
    scaledOffset.Vector.W = offset.Vector.W * s.Vector.W;
    scaled.setOffset(scaledOffset);
    return scaled * r;
}

// The rotation as a matrix: three rows from the quaternion (which must be unit length), then (0, 0, 0, 1)
// (VU0; tquat::matrix(t4mat&) const in the PSP build). The same block as tPose::matrix without the position.
inline void tquat::matrix(t4Matrix& mat) const
{
    asm(".set push\n"
        ".set noreorder\n"
        "lqc2 $vf4, %0\n"
        "vaddw.xyz $vf1, $vf0, $vf0w\n"
        "vadd.xyz $vf5, $vf4, $vf4\n"
        "vsub.w $vf10, $vf10, $vf10\n"
        "vsub.w $vf11, $vf11, $vf11\n"
        "vsub.w $vf12, $vf12, $vf12\n"
        "vmul.xyz $vf6, $vf5, $vf4\n"
        "vmulw.xyz $vf7, $vf5, $vf4w\n"
        "vopmula.xyz ACC, $vf5, $vf4\n"
        "vmadd.xyz $vf8, $vf0, $vf0\n"
        "vsubay.x ACC, $vf1, $vf6y\n"
        "vmsubz.x $vf10, $vf1, $vf6z\n"
        "vsubaz.y ACC, $vf1, $vf6z\n"
        "vmsubx.y $vf11, $vf1, $vf6x\n"
        "vsubax.z ACC, $vf1, $vf6x\n"
        "vmsuby.z $vf12, $vf1, $vf6y\n"
        "vaddaz.y ACC, $vf0, $vf8z\n"
        "vmaddz.y $vf10, $vf1, $vf7z\n"
        "vaddax.z ACC, $vf0, $vf8x\n"
        "vmaddx.z $vf11, $vf1, $vf7x\n"
        "vaddax.y ACC, $vf0, $vf8x\n"
        "vmsubx.y $vf12, $vf1, $vf7x\n"
        "vadday.z ACC, $vf0, $vf8y\n"
        "vmsuby.z $vf10, $vf1, $vf7y\n"
        "vaddaz.x ACC, $vf0, $vf8z\n"
        "vmsubz.x $vf11, $vf1, $vf7z\n"
        "vadday.x ACC, $vf0, $vf8y\n"
        "vmaddy.x $vf12, $vf1, $vf7y\n"
        "sqc2 $vf0, 0x30(%1)\n"
        "sqc2 $vf10, 0x0(%1)\n"
        "sqc2 $vf11, 0x10(%1)\n"
        "sqc2 $vf12, 0x20(%1)\n"
        ".set pop"
        :
        : "m"(*this), "r"(&mat)
        : "memory");
}

// A bone's pose: position, then rotation (a quaternion, not declared yet). Size 0x20.
// Four floats read as a vector or a quaternion (PSP names; cAnimModel::compile reads its bones' rest pose so).
inline const t4Vector& as4Vector(const float* a) { return *reinterpret_cast<const t4Vector*>(a); }
inline const tQuaternion& asQuaternion(const float* a) { return *reinterpret_cast<const tQuaternion*>(a); }

struct tPose {
    /* 0x00 */ t4Vector P;
    /* 0x10 */ t4Vector Q;

    static const tPose Identity;

    tPose() {}
    // The pose with a transform matrix's position and rotation (in bx/math3d).
    tPose(const t4Matrix& m);
    // PSP signature.
    tPose(const t4Vector& p, const tQuaternion& q)
    {
        P = p;
        Q = q;
    }

    // No rotation, at the origin (PSP tPose::setIdentity).
    void setIdentity()
    {
        Q = tQuaternion(1.0f, 0.0f, 0.0f, 0.0f);
        P = t4Vector::Origin;
    }
    // v turned by Q and, for a point (w not 0), moved by P (PSP tPose::xform).
    t4Vector xform(const t4Vector& p) const
    {
        if (p.Vector.W == 0.0f) {
            return static_cast<const tquat&>(Q).xform(p);
        }
        return static_cast<const tquat&>(Q).xform(p - t4Vector::Origin) + P;
    }
    // Moves P by v turned by Q (PSP tPose::translate).
    void translate(const t4Vector& v) { P += static_cast<const tquat&>(Q).xform(v); }
    inline void rotate(const t4Vector& r, float a); // defined in animation/animmodel.h
    // The inverse pose (PSP tPose::invert): the inverse rotation, and the position turned back by it and negated.
    tPose invert() const
    {
        tPose inv;
        inv.Q = static_cast<const tquat&>(Q).invert();
        inv.P = -static_cast<const tquat&>(inv.Q).xform(P - t4Vector::Origin) + t4Vector::Origin;
        return inv;
    }
    // PSP tPose::operator==: the rotation, then the position.
    bool operator==(const tPose& b) const { return Q == b.Q && P == b.P; }

    // The pose as a matrix: the rotation rows from Q (which must be unit length), then P as the offset row
    // (VU0; tPose::matrix(t4Matrix&) const in the PSP build). noreorder inside the block: retail never lets the
    // assembler move the last sqc2 into a following delay slot.
    void matrix(t4Matrix& mat) const
    {
        asm(".set push\n"
            ".set noreorder\n"
            "lqc2 $vf4, %1\n"
            "lqc2 $vf3, %0\n"
            "vaddw.xyz $vf1, $vf0, $vf0w\n"
            "vadd.xyz $vf5, $vf4, $vf4\n"
            "vsub.w $vf10, $vf10, $vf10\n"
            "vsub.w $vf11, $vf11, $vf11\n"
            "vsub.w $vf12, $vf12, $vf12\n"
            "vmul.xyz $vf6, $vf5, $vf4\n"
            "vmulw.xyz $vf7, $vf5, $vf4w\n"
            "vopmula.xyz ACC, $vf5, $vf4\n"
            "vmadd.xyz $vf8, $vf0, $vf0\n"
            "vsubay.x ACC, $vf1, $vf6y\n"
            "vmsubz.x $vf10, $vf1, $vf6z\n"
            "vsubaz.y ACC, $vf1, $vf6z\n"
            "vmsubx.y $vf11, $vf1, $vf6x\n"
            "vsubax.z ACC, $vf1, $vf6x\n"
            "vmsuby.z $vf12, $vf1, $vf6y\n"
            "vaddaz.y ACC, $vf0, $vf8z\n"
            "vmaddz.y $vf10, $vf1, $vf7z\n"
            "vaddax.z ACC, $vf0, $vf8x\n"
            "vmaddx.z $vf11, $vf1, $vf7x\n"
            "vaddax.y ACC, $vf0, $vf8x\n"
            "vmsubx.y $vf12, $vf1, $vf7x\n"
            "vadday.z ACC, $vf0, $vf8y\n"
            "vmsuby.z $vf10, $vf1, $vf7y\n"
            "vaddaz.x ACC, $vf0, $vf8z\n"
            "vmsubz.x $vf11, $vf1, $vf7z\n"
            "vadday.x ACC, $vf0, $vf8y\n"
            "vmaddy.x $vf12, $vf1, $vf7y\n"
            "sqc2 $vf3, 0x30(%2)\n"
            "sqc2 $vf10, 0x0(%2)\n"
            "sqc2 $vf11, 0x10(%2)\n"
            "sqc2 $vf12, 0x20(%2)\n"
            ".set pop"
            :
            : "m"(P), "m"(Q), "r"(&mat)
            : "memory");
    }
};

// b's pose placed in a's frame (operator*(const tPose&, const tPose&) in the PSP build).
inline tPose operator*(const tPose& a, const tPose& b)
{
    tPose r;
    r.Q = static_cast<const tquat&>(a.Q) * b.Q;
    r.P = static_cast<const tquat&>(a.Q).xform(b.P - t4Vector::Origin) + a.P;
    return r;
}

#endif /* VECTOR_H */
