// Function: je_crt_00531cd0
// Address:  0x00531cd0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:47.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00531cd0
/*
 * Notes:
 * Complete destructor for a CRT/UI helper object with an 8-byte header, a CExoString at +0x08, a 4-byte POD field, and a second CExoString at +0x18. The destructor body is empty, so MSVC destroys the +0x18 string first under EH state 0 and the +0x08 string second under state -1. The header and the 4-byte gap are not released here. The listed caller is the matching cleanup wrapper. Mods that pack the two strings without the 4-byte gap will move the second destructor to +0x14 and miss. Both strings use the 12-byte pointer/length/capacity layout. Thiscall, this in ECX, plain ret. Keep reverse order if rewriting; the first string must outlive the second during teardown only in the sense that +0x18 is destroyed first.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    ~CExoString();
};
struct Obj531cd0 {
    char m_lead[8];
    CExoString m_a;
    char m_gap[4];
    CExoString m_b;
    ~Obj531cd0();
};
Obj531cd0::~Obj531cd0() {}
