// Function: je_render_0055a080
// Address:  0x0055a080 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:51:50.171Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a080
/*
 * Notes:
 * Second copy of the 0x84-byte object factory. cdecl, no args, returns EAX. Allocates the object, builds a 16-byte string temporary from a global name in the outgoing parameter area, constructs with flag 0, then calls Init when the pointer is non-null. EH protects the temporary string. Caller 0x0055b1b0 consumes the result. Instruction listing matches 0x0055a000 aside from the string literal and callees. Changing the allocated size or the by-value string width will desync the SEH frame and the constructor call. Init is skipped when new returns null, and the function still returns that null pointer.
 */

extern const char g_szName55a080[];
struct ExoStr16 {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nTag;
    int m_nPad;
    ExoStr16(const char* s);
    ExoStr16(const ExoStr16& o);
    ~ExoStr16();
};
struct Obj55a080 {
    char data[0x84];
    Obj55a080(ExoStr16 s, int nFlag);
    void Init();
};
Obj55a080* Create55a080() {
    Obj55a080* p = new Obj55a080(g_szName55a080, 0);
    if (p) {
        p->Init();
    }
    return p;
}
