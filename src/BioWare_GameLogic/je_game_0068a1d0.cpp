// Function: je_game_0068a1d0
// Address:  0x0068a1d0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:51:34.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a1d0
/*
 * Notes:
 * Constructor of a polymorphic game object with a base subobject of 0xf4 bytes and one unwindable member at +0xf4. this in ECX, returns this in EAX. After the base constructor, the derived vtable is written at +0, EH state 0 covers the member construction, then several base fields are cleared: dword +0xd4, dword +0x34, byte +0xdc, dword +0xd8, and dwords +0xe0 through +0xf0. The store order in the listing is the compiler schedule of those independent clears, not source order. Five callers construct this type, so the zeroed flags are part of the spawn invariant. Mods that add fields before +0xf4 must keep the member offset or the EH unwind of that member will target the wrong address.
 */

class Base68a1d0 {
public:
    virtual ~Base68a1d0();
    char pad0[0x30];
    int m_n34;
    char pad1[0xd4 - 0x38];
    int m_nD4;
    int m_nD8;
    char m_bDc;
    char pad2[3];
    int m_nE0;
    int m_nE4;
    int m_nE8;
    int m_nEc;
    int m_nF0;
    Base68a1d0();
};
class Mem68a1d0 {
public:
    char data[4];
    Mem68a1d0();
    ~Mem68a1d0();
};
class Obj68a1d0 : public Base68a1d0 {
public:
    Mem68a1d0 m_mem;
    Obj68a1d0();
};
Obj68a1d0::Obj68a1d0() {
    m_nD4 = 0;
    m_n34 = 0;
    m_bDc = 0;
    m_nD8 = 0;
    m_nE0 = 0;
    m_nE4 = 0;
    m_nE8 = 0;
    m_nEc = 0;
    m_nF0 = 0;
}
