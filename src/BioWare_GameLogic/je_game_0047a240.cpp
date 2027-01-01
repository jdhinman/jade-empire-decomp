// Function: je_game_0047a240
// Address:  0x0047a240 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:35.162Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a240
/*
 * Notes:
 * Game-screen setter that copies a by-value 12-byte CExoString into the member at this+0xe8. The nearby matched screen code uses +0x74 for a sub-panel pointer, so +0xe8 is a later string field on a related object. The callee assigns the stack string, destroys the by-value argument, and returns with ret 0xc. EH state 0 covers the assignment. The listed caller constructs the temporary and expects the member to own the copy. Mods that move this string must update the add ecx,+0xe8. Thiscall, this in ECX. Keep the 12-byte CExoString layout.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString& operator=(const CExoString& other);
    ~CExoString();
};
struct Obj47a240 {
    char m_pad[0xe8];
    CExoString m_name;
    void SetName(CExoString s);
};
void Obj47a240::SetName(CExoString s) {
    m_name = s;
}
