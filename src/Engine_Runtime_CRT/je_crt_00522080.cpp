// Function: je_crt_00522080
// Address:  0x00522080 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:11.083Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00522080
/*
 * Notes:
 * Constructor for a derived GUI panel in Engine_Runtime_CRT.cpp. It calls the out-of-line base constructor je_crt_00521e70, writes the derived vtable, then constructs a 0xC4-byte widget at +0xA4 and a trailing widget at +0x168 through je_ui_00528630. EH state 0 covers the first widget and state 1 covers the second. In the constructor body it sets bit 0 of the flags dword at +0xA0 and clears the two dwords at +0x98 and +0x9C, then returns this in EAX. The base layout places those three fields immediately before the first derived widget, matching other panels built on the 0xA4-byte GUI base. Callers include je_ui_00533e30, je_crt_0053ac50, je_crt_0053e560, je_crt_00540190, je_crt_005499e0, and je_ui_0054aee0. Modders should treat bit 0 of +0xA0 as an initialized/visible flag set at construction; clearing it later would desynchronize panel setup. The two zeroed fields at +0x98/+0x9C are likely child pointers or counters and must stay adjacent to the flags dword. Widget size 0xC4 is required so the second widget starts at +0x168.
 */

class CGuiBase522080 {
public:
    CGuiBase522080();
    virtual ~CGuiBase522080();
    unsigned char m_pad04[0x98 - 4];
    int m_n98;
    int m_n9c;
    unsigned int m_nFlagsA0;
};
class CGuiWidget522080 {
public:
    CGuiWidget522080();
    ~CGuiWidget522080();
    unsigned char m_pad[0x168 - 0xa4];
};
class CGuiTail522080 {
public:
    CGuiTail522080();
    ~CGuiTail522080();
};
class CGuiPanel522080 : public CGuiBase522080 {
public:
    CGuiWidget522080 m_a;
    CGuiTail522080 m_b;
    CGuiPanel522080();
};
CGuiPanel522080::CGuiPanel522080() {
    m_nFlagsA0 |= 1;
    m_n98 = 0;
    m_n9c = 0;
}
