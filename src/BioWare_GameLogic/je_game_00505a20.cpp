// Function: je_game_00505a20
// Address:  0x00505a20 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:56.331Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505a20
/*
 * Notes:
 * This setter copies a by-value 12-byte CExoString into the member at this+0x3c. Control flow matches the +0x20 twin: EH frame, operator= on the member, destroy the stack argument, ret 0xc. The larger prefix means this object carries more header fields before the string, so mods that relocate the name must keep the 0x3c offset or every caller that lea/add ecx to the member will write the wrong slot. The by-value ABI means the callee destroys the temporary even if assignment throws, which is why the EH state is 0 across operator=. Do not change the parameter to a reference without also changing every caller; the stack cleanup and destructor of the argument are part of the contract. Thiscall with this in ECX.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString& operator=(const CExoString& other);
    ~CExoString();
};
struct Obj {
    char m_pad[0x3c];
    CExoString m_name;
    void SetName(CExoString s);
};
void Obj::SetName(CExoString s) {
    m_name = s;
}
