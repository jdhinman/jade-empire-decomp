// Function: je_game_00423f10
// Address:  0x00423f10 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:50.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423f10
/*
 * Notes:
 * Complete destructor for a game-logic object with a 16-byte header and two packed CExoString members at +0x10 and +0x1c. Empty body, reverse destruction order, EH states 0 then -1. The header is not released here. The listed caller is an AI/game cleanup path that destroys this object as part of a larger teardown. Mods that treat the header as a string would double-free; the first string really starts at +0x10. Both strings are 12-byte CExoString values. Thiscall, this in ECX, plain ret. Keep the 0x10 prefix if you overlay this structure on live objects.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    ~CExoString();
};
struct Obj423f10 {
    char m_lead[0x10];
    CExoString m_a;
    CExoString m_b;
    ~Obj423f10();
};
Obj423f10::~Obj423f10() {}
