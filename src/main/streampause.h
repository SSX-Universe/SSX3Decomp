#ifndef MAIN_STREAMPAUSE_H
#define MAIN_STREAMPAUSE_H

// ~cStreamPause's out-of-line copy (retail 0x00245F00, vtable 0x0047DB28) is emitted by the #pragma
// implementation in src/inline/loadscreens_245228.cpp.
#pragma interface

// Pauses gameplay while streaming catches up. The game only ever creates the generic one.
class cStreamPause {
public:
    cStreamPause() {}
    virtual ~cStreamPause() {}
    virtual bool StreamFocusRender(bool render) = 0;
    virtual bool Flush() = 0;

    static cStreamPause* construct();
};

class cGenericStreamPause : public cStreamPause {
public:
    cGenericStreamPause() {}
    // Retail emits these and the vtable (0x0047D0E8) with main/gamerender (the end of the original game.cpp
    // unit), so they're defined there.
    virtual ~cGenericStreamPause();
    virtual bool StreamFocusRender(bool bStreamReady);
    virtual bool Flush();
};


// Out-of-line copies in inline/game_244240 (#pragma implementation).

// cStreamPause::construct makes the only one (vtable 0x0047D0E8; the base's is 0x0047DB28).
inline cGenericStreamPause::~cGenericStreamPause()
{
}

inline bool cGenericStreamPause::StreamFocusRender(bool bStreamReady)
{
    return bStreamReady;
}

inline bool cGenericStreamPause::Flush()
{
    return true;
}

#endif /* MAIN_STREAMPAUSE_H */
