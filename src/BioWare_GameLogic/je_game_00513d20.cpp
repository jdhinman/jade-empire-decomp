// Function: je_game_00513d20
// Address:  0x00513d20 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:56.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513d20
/*
 * Notes:
 * This constructor builds a derived GUI object. It first runs the shared base constructor, then installs the derived vtable and constructs the widget at +0x98 followed by the member at +0x15c. EH states advance from 0 to 1 as those members become live. Finally it updates the flag dword at +0x38 by clearing bits 3, 4 and 5 and setting bit 2, which the compiler emits as and al,0xc7 / or al,4. The function returns this in EAX. Modders changing default control flags must preserve that mask, because later GUI code reads the same +0x38 bitfield.
 */

struct Base00521e70 {
    virtual ~Base00521e70();
    unsigned char m_pad04[0x34];
    unsigned int m_nFlags38;
    unsigned char m_pad3c[0x98 - 0x3c];
    Base00521e70();
};
struct Widget00528630 {
    unsigned char m_data[0x15c - 0x98];
    Widget00528630();
    ~Widget00528630();
};
struct Member005294c0 {
    unsigned char m_data[4];
    Member005294c0();
    ~Member005294c0();
};
struct Obj00513d20 : public Base00521e70 {
    Widget00528630 m_widget;
    Member005294c0 m_member;
    Obj00513d20();
};
Obj00513d20::Obj00513d20() {
    m_nFlags38 = (m_nFlags38 & ~0x38) | 4;
}
