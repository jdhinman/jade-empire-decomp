// Function: je_game_00408ed0
// Address:  0x00408ed0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:33.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408ed0
/*
 * Notes:
 * Setter that copies a by-value 12-byte CExoString into the member at this+0xa0. It sits next to the +0x98 setter in the same game-logic neighborhood and uses the same ABI: thiscall, 12-byte by-value argument, ret 0xc, destroy the stack copy after operator=. EH state 0 covers the assignment. The extra 8 bytes versus +0x98 are part of the parent layout, so these are distinct members, not aliases. Mods should not collapse the two setters. The listed caller builds the temporary string and expects the member at +0xa0 to own a copy afterwards. This in ECX.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString& operator=(const CExoString& other);
    ~CExoString();
};
struct Obj408ed0 {
    char m_pad[0xa0];
    CExoString m_name;
    void SetName(CExoString s);
};
void Obj408ed0::SetName(CExoString s) {
    m_name = s;
}
