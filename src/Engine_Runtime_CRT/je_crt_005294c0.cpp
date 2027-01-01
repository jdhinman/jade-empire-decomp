// Function: je_crt_005294c0
// Address:  0x005294c0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:53.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005294c0
/*
 * Notes:
 * Constructor for a GUI element / text owner in Engine_Runtime_CRT.cpp. The 0x58-byte polymorphic base writes its vtable, zeroes a CRect at +0x04 in reverse field order (height, width, y, x), and constructs the 0x44-byte subobject at +0x14 through je_ui_00529fa0. After the base is live, EH state 0 is recorded and the derived constructor builds the text-style / text-block member at +0x5C via je_ui_005275f0, which is the matched default constructor for the 0x38-byte GUI text style. The derived vtable is then written, the render-text pointer at +0x58 is cleared, EH state advances to 1, and je_crt_00529420 binds this element to the text block (CGuiTextBlock::BindElement). The constructor returns this in EAX. Callers include je_game_00513d20 and several later GUI panels. Modders changing the bind step must keep +0x58 as the render-text slot expected by BindElement; leaving it uninitialized would skip lazy CreateRenderText. The reverse CRect clear and the +0x14 subobject offset are shared with other widgets constructed through je_ui_00528630. Because both +0x14 and +0x5C have destructors, a throw during BindElement unwinds the text style first and then the base subobject.
 */

class CSub14_294c0 {
public:
    CSub14_294c0();
    ~CSub14_294c0();
    unsigned char m_data[0x44];
};
class CRect294c0 {
public:
    int m_x;
    int m_y;
    int m_w;
    int m_h;
    CRect294c0() {
        m_h = 0;
        m_w = 0;
        m_y = 0;
        m_x = 0;
    }
};
class CGuiBase294c0 {
public:
    virtual ~CGuiBase294c0();
    CRect294c0 m_rect;
    CSub14_294c0 m_sub;
    CGuiBase294c0() {}
};
class CGuiTextStyle294c0 {
public:
    CGuiTextStyle294c0();
    ~CGuiTextStyle294c0();
    void BindElement(void* pElem);
};
class CGuiElem294c0 : public CGuiBase294c0 {
public:
    void* m_pRenderText;
    CGuiTextStyle294c0 m_style;
    CGuiElem294c0();
};
CGuiElem294c0::CGuiElem294c0() {
    m_pRenderText = 0;
    m_style.BindElement(this);
}
