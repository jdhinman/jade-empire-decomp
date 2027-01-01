// Function: je_game_0044d2b0
// Address:  0x0044d2b0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:00.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044d2b0
/*
 * Notes:
 * Complete destructor for a game-logic object with a CExoString at +0x00, 16 bytes of POD or non-destructor fields, and a second CExoString at +0x1c. Empty body, so the compiler destroys +0x1c first and +0x00 second under EH states 0 and -1. The 0x1c gap is part of the live layout: those middle bytes are not touched here, which means they are either POD or owned by some other teardown path. Mods that grow the first string or insert a destructor-bearing field in the gap will change the EH state count and the lea offset. Both strings use the 12-byte pointer/length/capacity layout and the shared free helper. Thiscall, this in ECX, plain ret. Keep reverse destruction order if you rewrite this in a higher-level language; destroying +0 first would leak or double-free depending on aliasing.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    ~CExoString();
};
struct Obj44d2b0 {
    CExoString m_a;
    char m_gap[0x10];
    CExoString m_b;
    ~Obj44d2b0();
};
Obj44d2b0::~Obj44d2b0() {}
