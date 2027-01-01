// Function: je_game_00408bd0
// Address:  0x00408bd0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:31.965Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408bd0
/*
 * Notes:
 * Setter that copies a by-value 12-byte CExoString into a field at this+0x2aad4. That offset sits deep inside a large game-logic object, so this is a late member rather than a header field. The callee assigns the stack string into the member and then destroys the by-value argument, cleaning 12 bytes with ret 0xc. EH state 0 covers the assignment. The listed caller is the CRT/game path that builds the temporary string. Mods that re-layout the parent object must keep this string at +0x2aad4. Thiscall, this in ECX. The member is a full 12-byte CExoString, not a raw char pointer.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString& operator=(const CExoString& other);
    ~CExoString();
};
struct Obj408bd0 {
    char m_pad[0x2aad4];
    CExoString m_name;
    void SetName(CExoString s);
};
void Obj408bd0::SetName(CExoString s) {
    m_name = s;
}
