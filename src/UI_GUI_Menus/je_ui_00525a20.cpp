// Function: je_ui_00525a20
// Address:  0x00525a20 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:09.300Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525a20
/*
 * Notes:
 * Constructor for the GUI panel whose destructor is je_ui_00525960. It first calls the out-of-line base constructor je_crt_00517ef0, writes the derived vtable, then default-constructs three 0xC4-byte widget members at +0x2C4, +0x388, and +0x44C through je_ui_00528630. EH states advance 0, 1, 2 as each widget is built so a throw unwinds already-constructed children. After the members are live the constructor stores zero at +0x510 and returns this in EAX. The 0xC4 widget size matches the matched CUIWidget528630 layout (base 0x58 plus a 0x58 subobject and trailing fields). Callers include je_ui_00534600, je_crt_00554cb0, je_crt_00555a70, je_ui_0057bac0, je_crt_00580610, and je_crt_00584440, so this panel is reused across several menus. Modders changing widget size must keep +0x510 immediately after the third widget; that field is cleared here and is likely a panel state or child pointer. Because construction is implicit, adding a fourth widget requires a matching destructor update in je_ui_00525960.
 */

class CGuiBase525a20 {
public:
    CGuiBase525a20();
    virtual ~CGuiBase525a20();
    unsigned char m_pad[0x2c4 - 4];
};
class CGuiWidget525a20 {
public:
    CGuiWidget525a20();
    ~CGuiWidget525a20();
    unsigned char m_pad[0xc4];
};
class CGuiTail525a20 {
public:
    CGuiTail525a20();
    ~CGuiTail525a20();
    unsigned char m_pad[0xc4];
};
class CGuiPanel525a20 : public CGuiBase525a20 {
public:
    CGuiWidget525a20 m_a;
    CGuiWidget525a20 m_b;
    CGuiTail525a20 m_c;
    int m_n510;
    CGuiPanel525a20();
};
CGuiPanel525a20::CGuiPanel525a20() {
    m_n510 = 0;
}
