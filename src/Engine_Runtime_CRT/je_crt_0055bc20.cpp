// Function: je_crt_0055bc20
// Address:  0x0055bc20 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:30.986Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bc20
/*
 * Notes:
 * Path-controller setter that copies a by-value 12-byte parameter into the member at this+0xfc. The matched walkmesh agent at 0x00567960 copy-constructs this argument and calls this method, which is why the callee destroys the stack copy after operator=. EH state 0 covers the assignment. The three dwords are the same CExoString-sized payload used throughout the engine. Mods that intercept path parameters should hook this setter or the member at +0xfc. Changing the parameter to a reference would break the caller, which passes the value on the stack and expects ret 0xc. Thiscall, this in ECX.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString& operator=(const CExoString& other);
    ~CExoString();
};
struct Obj55bc20 {
    char m_pad[0xfc];
    CExoString m_name;
    void SetName(CExoString s);
};
void Obj55bc20::SetName(CExoString s) {
    m_name = s;
}
