// Function: je_ui_005242d0
// Address:  0x005242d0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:18.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005242d0
/*
 * Notes:
 * Constructor of the GUI panel whose empty destructor is 0x00524370. The class derives from a 0x2cc-byte polymorphic base and then embeds two 0xc4-byte members at +0x2cc and +0x390. After the base constructor and derived vtable store, MSVC constructs those two members under EH states 0 and 1. The constructor body then clears the low bit of the dword at +0x2c8, writes 5 to +0x2c4, and clears the byte at +0x48. The function is __thiscall, returns this in EAX, and uses a plain ret. Mods that change either member size will desynchronize this constructor from the matching destructor. The three field writes are the only body side effects and are the values other panel methods later read when deciding the initial page or selection state.
 */

class Base_005242d0 {
public:
    Base_005242d0();
    virtual ~Base_005242d0();
    unsigned char pad00[0x48 - 4];
    unsigned char m_b48;
    unsigned char pad49[0x2c4 - 0x49];
    unsigned int m_n2c4;
    unsigned int m_n2c8;
};
class Mid_005242d0 {
public:
    Mid_005242d0();
    ~Mid_005242d0();
    unsigned char pad[0xc4];
};
class Cls_005242d0 : public Base_005242d0 {
public:
    Mid_005242d0 m_a;
    Mid_005242d0 m_b;
    Cls_005242d0();
};
Cls_005242d0::Cls_005242d0() {
    m_n2c8 &= 0xfffffffe;
    m_n2c4 = 5;
    m_b48 = 0;
}
