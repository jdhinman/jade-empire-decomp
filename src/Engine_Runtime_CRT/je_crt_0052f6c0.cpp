// Function: je_crt_0052f6c0
// Address:  0x0052f6c0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:29.898Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052f6c0
/*
 * Notes:
 * Setter that copies a by-value 12-byte CExoString into the member at this+0xe3f0. The huge offset means this is a field near the end of a large game or GUI object. The callee owns the by-value argument: operator= updates the member, then ~CExoString runs on the stack copy, and the function returns with ret 0xc. EH state 0 covers the assignment. Callers listed construct the temporary string before the call. Mods that shrink the parent object must keep the string at +0xe3f0 or this setter will write off the end or into the wrong field. Thiscall, this in ECX. Do not change the parameter to a const reference without updating every caller; the 12-byte stack cleanup is part of the ABI.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString& operator=(const CExoString& other);
    ~CExoString();
};
struct Obj52f6c0 {
    char m_pad[0xe3f0];
    CExoString m_name;
    void SetName(CExoString s);
};
void Obj52f6c0::SetName(CExoString s) {
    m_name = s;
}
