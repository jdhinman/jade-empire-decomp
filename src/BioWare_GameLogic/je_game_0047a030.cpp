// Function: je_game_0047a030
// Address:  0x0047a030 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:02.891Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a030
/*
 * Notes:
 * This is the same two-string destructor shape as je_game_0044d2b0, used from a different game-logic caller. Object layout is CExoString at +0x00, 16 bytes of non-destructor payload, CExoString at +0x1c. The empty destructor body lets MSVC emit EH-guarded reverse member destruction: free the +0x1c string under state 0, then the +0x00 string under state -1. Because the two functions share a layout, a mod that changes CExoString size must update both. The middle 16 bytes are not released here; if they hold owned pointers, some other method is responsible. Thiscall complete destructor, this in ECX, plain ret. The listed caller is the owning cleanup site that invokes this before the object storage is reused or freed.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    ~CExoString();
};
struct Obj47a030 {
    CExoString m_a;
    char m_gap[0x10];
    CExoString m_b;
    ~Obj47a030();
};
Obj47a030::~Obj47a030() {}
