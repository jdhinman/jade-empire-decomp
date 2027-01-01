// Function: je_game_00408e10
// Address:  0x00408e10 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:32.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408e10
/*
 * Notes:
 * Widely called setter that copies a by-value 12-byte CExoString into the member at this+0x98. Several CRT and game callers use it, so the offset and by-value ABI are part of a shared object layout. The function assigns into the member, destroys the stack argument, and returns with ret 0xc. EH state 0 covers the assignment. The 0x98 prefix is untouched. Mods that add fields before +0x98 must update this setter and every caller that relies on the member location. Thiscall, this in ECX. Keep CExoString at 12 bytes: pointer, length, allocated.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString& operator=(const CExoString& other);
    ~CExoString();
};
struct Obj408e10 {
    char m_pad[0x98];
    CExoString m_name;
    void SetName(CExoString s);
};
void Obj408e10::SetName(CExoString s) {
    m_name = s;
}
