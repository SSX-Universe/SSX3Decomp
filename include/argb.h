#ifndef ARGB_H
#define ARGB_H

struct tRGB;

// A colour with float channels in 0..1. Layout from the PSP debug info; the original header's name isn't
// known yet. Only the members used by decompiled code are declared.
struct tARGB {
    tARGB() {}
    // By value: retail builds temporaries with `sw zero` stores (cDebugFE::render, cFEStateUberTrick::onWidgetEvent,
    // the cfm_sav.h statics). cResetControl::gainFocus matches either way.
    tARGB(float a, float r, float g, float b) : A(a), R(r), G(g), B(b) {}
    inline tARGB(const tRGB& rgb); // alpha 1
    float& operator[](int i) { return (&A)[i]; }  // 0 alpha, 1 red, 2 green, 3 blue
    void set(float a, float r, float g, float b)
    {
        A = a;
        R = r;
        G = g;
        B = b;
    }
    float getIntensity() const { return R * 0.299f + G * 0.587f + B * 0.114f; }

    /* 0x0 */ float A;
    /* 0x4 */ float R;
    /* 0x8 */ float G;
    /* 0xC */ float B;
};

// A floating-point colour.
struct tRGB {
    tRGB() {}
    tRGB(float r, float g, float b) : R(r), G(g), B(b) {}
    inline tRGB(const tARGB& c); // drops the alpha

    // Named colours (PSP tRGB::k*).
    static const tRGB kRed;
    static const tRGB kBlue;
    static const tRGB kYellow;
    static const tRGB kPurple;
    static const tRGB kGreen;
    static const tRGB kOrange;
    static const tRGB kBlack;
    static const tRGB kWhite;
    static const tRGB kGray;

    /* 0x0 */ float R;
    /* 0x4 */ float G;
    /* 0x8 */ float B;
};

inline tARGB::tARGB(const tRGB& rgb)
{
    A = 1.0f;
    R = rgb.R;
    G = rgb.G;
    B = rgb.B;
}

// Channel-wise scale and sum (the PSP build's operators).
inline tARGB operator*(const tARGB& lhs, float s)
{
    return tARGB(lhs.A * s, lhs.R * s, lhs.G * s, lhs.B * s);
}

// Channel-wise product (the PSP build's operator*(const tARGB&, const tARGB&)).
inline tARGB operator*(const tARGB& lhs, const tARGB& rhs)
{
    return tARGB(lhs.A * rhs.A, lhs.R * rhs.R, lhs.G * rhs.G, lhs.B * rhs.B);
}

inline tARGB operator+(const tARGB& lhs, const tARGB& rhs)
{
    return tARGB(lhs.A + rhs.A, lhs.R + rhs.R, lhs.G + rhs.G, lhs.B + rhs.B);
}

inline tARGB operator-(const tARGB& lhs, const tARGB& rhs)
{
    return tARGB(lhs.A - rhs.A, lhs.R - rhs.R, lhs.G - rhs.G, lhs.B - rhs.B);
}

inline tRGB::tRGB(const tARGB& c)
{
    R = c.R;
    G = c.G;
    B = c.B;
}

#endif /* ARGB_H */
