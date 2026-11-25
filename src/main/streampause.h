#ifndef MAIN_STREAMPAUSE_H
#define MAIN_STREAMPAUSE_H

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
    virtual ~cGenericStreamPause() {}
    virtual bool StreamFocusRender(bool render) { return render; }
    virtual bool Flush() { return true; }
};

#endif /* MAIN_STREAMPAUSE_H */
