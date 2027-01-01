// Function: je_game_00693ee0
// Address:  0x00693ee0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:48.156Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693ee0
/*
 * Notes:
 * This constructor initializes a game object whose CExoString name sits at offset +0x18. The string is default-constructed first, which registers EH state 0, then assigned from a global literal. After the assignment the constructor zeros dwords at +0x00 through +0x14 and the dword at +0x24. The function is thiscall with no stack arguments and returns this in EAX. Modders changing the default name must keep the 12-byte string layout at +0x18 and the trailing field at +0x24, because later teardown destroys the string member through the same offset.
 */

extern const char g_szInitName[];
struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    CExoString();
    CExoString& operator=(const char* s);
    ~CExoString();
};
struct Obj00693ee0 {
    int m_n00, m_n04, m_n08, m_n0c, m_n10, m_n14;
    CExoString m_sName;
    int m_n24;
    Obj00693ee0();
};
Obj00693ee0::Obj00693ee0() {
    m_sName = g_szInitName;
    m_n00 = 0;
    m_n04 = 0;
    m_n08 = 0;
    m_n0c = 0;
    m_n10 = 0;
    m_n14 = 0;
    m_n24 = 0;
}
