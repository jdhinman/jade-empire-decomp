// Function: je_game_0046f100
// Address:  0x0046f100 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:55.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f100
/*
 * Notes:
 * Obj::SetName copies a 12-byte CExoString into the member at this+0x20. The string is passed by value, so the caller copy-constructs the argument and this callee owns destruction: after operator= writes the member, the compiler runs ~CExoString on the stack argument at [esp+0x10] relative to the EH frame. The three stack dwords are the string pointer, length, and allocated size. EH state 0 is live during the assignment so a throw still frees the temporary. Callers that currently pass a live string must keep the 12-byte layout; shrinking CExoString would desynchronize ret 0xc. Because the parameter is by value, mutating the argument inside SetName does not affect the caller, but the member at +0x20 is replaced. Thiscall, this in ECX, callee cleans 12 bytes.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString& operator=(const CExoString& other);
    ~CExoString();
};
struct Obj {
    char m_pad[0x20];
    CExoString m_name;
    void SetName(CExoString s);
};
void Obj::SetName(CExoString s) {
    m_name = s;
}
