// Function: je_render_0055a000
// Address:  0x0055a000 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:51:48.890Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a000
/*
 * Notes:
 * Factory with no arguments, cdecl, returns the new object in EAX. Allocates 0x84 bytes, and if allocation succeeds constructs a 16-byte string temporary from a global character literal directly in the outgoing argument slot, then calls the object constructor with that string and flag 0. After construction, if the object pointer is still non-null, Init is invoked. EH state 0 covers the string temporary so a throwing constructor still destroys it. Callers 0x0055a8c0 and 0x0055b2b0 use the returned pointer. The 16-byte by-value size is the matching detail: a 12-byte CExoString under-allocates the stack slot. Mods that change the object size must keep the push 0x84 allocation and the constructor signature.
 */

extern const char g_szName55a000[];
struct ExoStr16 {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nTag;
    int m_nPad;
    ExoStr16(const char* s);
    ExoStr16(const ExoStr16& o);
    ~ExoStr16();
};
struct Obj55a000 {
    char data[0x84];
    Obj55a000(ExoStr16 s, int nFlag);
    void Init();
};
Obj55a000* Create55a000() {
    Obj55a000* p = new Obj55a000(g_szName55a000, 0);
    if (p) {
        p->Init();
    }
    return p;
}
