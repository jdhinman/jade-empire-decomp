// Function: je_crt_00532180
// Address:  0x00532180 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:51:33.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532180
/*
 * Notes:
 * Constructor for a small engine object returned in EAX. this is ECX, no stack args. Layout is int id at +0 (initialized to -1), int at +4 (0), 12-byte BioStr at +8, int at +0x14 (0), second BioStr at +0x18. Both strings are default-constructed first so a throw during the later Set calls can unwind them; EH state 0 covers the first string, state 1 covers the second. The two Set callees load global string literals, so the object starts with those default labels. Callers such as 0x00532a50 rely on id beginning at -1. Mods that change BioStr size must keep +0x14 and +0x18 aligned with the second string.
 */

extern const char g_szA532180[];
extern const char g_szB532180[];
struct BioStr {
    char* m_s;
    unsigned m_n;
    unsigned m_tag;
    BioStr();
    ~BioStr();
    void Set(const char* s);
};
struct Obj532180 {
    int m_nId;
    int m_nA;
    BioStr m_sA;
    int m_nB;
    BioStr m_sB;
    Obj532180();
};
Obj532180::Obj532180() {
    m_nId = -1;
    m_nA = 0;
    m_sA.Set(g_szA532180);
    m_nB = 0;
    m_sB.Set(g_szB532180);
}
