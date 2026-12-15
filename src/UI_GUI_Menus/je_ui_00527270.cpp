// Function: je_ui_00527270
// Address:  0x00527270 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:05:08.169Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527270
/*
 * Notes:
 * Constructor for the GUI text element class (`CGuiTextElement`, vtable `0x006F7D90`) in `UI_GUI_Menus.cpp`, deriving from `CGuiElement` (vtable `0x006F7D58`).
 * 
 * Layout & initialization:
 * - Base `CGuiElement` (+0x00): sets base vtable, zeroes bounding `CGuiRect m_rect` (+0x04..+0x13 in bottom..left order), and constructs `CGuiElementData` at +0x14 (0x44 bytes, registering EH state 0 for its destructor).
 * - Derived `CGuiTextElement`: installs derived vtable, zeroes `CGuiRect m_textRect` (+0x58..+0x67), and constructs `CGuiTextStyle m_style` (+0x6C, 0x2C bytes) with default `CResRef()`, shadow=0, alignment=0, leading=0, fontSize=18 (`0x12`), scale=1.0f, and `CGuiColor(1.0f, 1.0f, 1.0f)`.
 * - Body: clears `m_pFont` (+0x68) to null, binds `m_style.m_pOwner` (+0x28 relative to `m_style`) to `this`, calls `SetFontResRef` with force-reload=1, and performs two layout refresh passes that update the packed bitfield at `m_style+0x24` and invoke virtual `SetRect(&m_rect)` (vtable +0x04) if `m_pOwner != 0`.
 * 
 * Codegen: MSVC 7.1 lowers the guarded bitfield update with constant 0 into a preserved read-modify-write (`mov eax, [edi+0x24]; mov [edi+0x24], eax`) interleaved after loading and testing `m_pOwner` (`[edi+0x28]`), matching the 0x20-byte SEH frame and register allocation exactly.
 */

struct CGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nRight;
    int32_t m_nBottom;

    CGuiRect() {
        m_nBottom = 0;
        m_nRight = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

struct CGuiColor {
    float m_fRed;
    float m_fGreen;
    float m_fBlue;

    CGuiColor(float fRed, float fGreen, float fBlue)
        : m_fRed(fRed), m_fGreen(fGreen), m_fBlue(fBlue) {}
};

class CResRef {
public:
    uint32_t m_nData[4];
    CResRef();
};

class CGuiElementData {
public:
    uint8_t m_pad[0x44];
    CGuiElementData();
    ~CGuiElementData();
};

class CGuiElement {
public:
    CGuiRect m_rect;
    CGuiElementData m_data;

    virtual ~CGuiElement();
    virtual void SetRect(const CGuiRect* pRect);

    CGuiElement() {}
};

class CGuiTextStyle {
public:
    uint8_t m_pad00[0x24];
    uint32_t m_bWordWrap : 1;
    uint32_t m_bShadow : 1;
    uint32_t m_nAlignment : 4;
    uint32_t m_nFontSize : 6;
    CGuiElement* m_pOwner;

    CGuiTextStyle(
        const CResRef& resFont,
        int32_t bShadow,
        int32_t nAlignment,
        int32_t nLeading,
        int32_t nFontSize,
        float fScale,
        const CGuiColor& color);

    void SetFontResRef(const CResRef& resFont, int32_t bForceReload);

    void BindOwner(CGuiElement* pOwner) {
        m_pOwner = pOwner;
        SetFontResRef(*(const CResRef*)this, 1);
    }

    void RefreshLayout(int32_t bEnableWrap) {
        m_bWordWrap = (bEnableWrap != 0) ? 1 : m_bWordWrap;
        if (m_pOwner != 0) {
            m_pOwner->SetRect(&m_pOwner->m_rect);
        }
    }
};

class CGuiTextElement : public CGuiElement {
public:
    CGuiRect m_textRect;
    void* m_pFont;
    CGuiTextStyle m_style;

    CGuiTextElement();
};

CGuiTextElement::CGuiTextElement()
    : m_style(CResRef(), 0, 0, 0, 0x12, 1.0f, CGuiColor(1.0f, 1.0f, 1.0f))
{
    m_pFont = 0;
    m_style.BindOwner(this);
    m_style.RefreshLayout(0);
    m_style.RefreshLayout(0);
}
