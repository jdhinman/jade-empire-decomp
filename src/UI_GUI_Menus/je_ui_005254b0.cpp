// Function: je_ui_005254b0
// Address:  0x005254b0 (410 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:27:33.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005254b0
/*
 * Notes:
 * Subsystem: UI / GUI Scrollbar Control Configuration (UI_GUI_Menus.cpp).
 * Role: Configures the five embedded child visual sub-elements of a scrollbar/slider GUI widget and applies its initial bounding rectangle.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CGuiScrollBar*` in `ecx`):
 *   - `+0x00`: vtable pointer (virtual `+0x04` = `SetExtent(const CGuiRect&)`).
 *   - `+0x100`: `CGuiPanelElement m_trackElement` (size `0xc4`, configured via `SetBorder`).
 *   - `+0x1c4`: `CGuiPanelElement m_upArrowElement` (size `0xc4`, configured via `SetBorder` and `SetArrowMode(nArrowParam, 1, 0)`).
 *   - `+0x28c`: `CGuiHighlightElement m_thumbElement` (configured via `SetHighlight(&pThumbStyle->m_highlightData)` from source offset `+0x5c`).
 *   - `+0x31c`: `CGuiPanelElement m_spacerElement` (configured with an empty/white default `CGuiBorderFill`).
 *   - `+0x3e0`: `CGuiPanelElement m_downArrowElement` (configured with an empty/white default `CGuiBorderFill` and `SetArrowMode(nArrowParam, 0, 1)`).
 * - `pThumbStyle`: style descriptor whose highlight payload begins at `+0x5c`.
 * - `pTrackStyle`, `pArrowStyle`: border style descriptors whose `0x58`-byte `CGuiBorderFill` begins at `+0x58`.
 * - `nWidth`, `nHeight`: target control dimensions passed in a temporary `CGuiRect(0, 0, nWidth, nHeight)` to virtual `SetExtent`.
 * - `nArrowParam`: arrow orientation/behavior parameter forwarded to both arrow elements with complementary `(1, 0)` and `(0, 1)` flags.
 * 
 * Algorithm & Codegen Notes:
 * The function is completely straight-line (`0` branches) and initializes each sub-element in order. Passing string literals `""` to `CGuiBorderFill(const CResRef&, const CResRef&, const CResRef&, int, int, float, const CVector3&, int)` triggers implicit `CResRef::CResRef(const char*)` conversions into temporary stack slots before pushing the remaining constructor arguments, avoiding `/GS` array-cookie emission and matching the exact `0x98`-byte frame layout. Caching `&m_downArrowElement` in a local pointer schedules `lea edi, [esi+0x3e0]` ahead of the second border-fill construction sequence. Modders customizing scrollbar textures can hook `SetBorder` or alter the default white `(1,1,1)` alpha `1.0` fill mode (`2`) constructed for the spacer and down-arrow panels.
 */

class CResRef {
public:
    char m_szResRef[16];
    CResRef(const char* szName);
};

struct CVector3 {
    float x;
    float y;
    float z;
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
    CGuiRect(int nLeft, int nTop, int nWidth, int nHeight)
        : m_nLeft(nLeft), m_nTop(nTop), m_nWidth(nWidth), m_nHeight(nHeight) {}
};

struct CGuiBorderFill {
    unsigned char m_pad[0x58];
    CGuiBorderFill(const CResRef& refCorner, const CResRef& refEdge, const CResRef& refFill,
                   int nMode, int nFlags, float fAlpha, const CVector3& vColor, int nLayer);
};

struct CGuiHighlightStyle {
    unsigned char m_pad[0x5c];
    unsigned char m_highlightData[4];
};

struct CGuiBorderStyle {
    unsigned char m_pad[0x58];
    CGuiBorderFill m_borderFill;
};

class CGuiPanelElement {
public:
    unsigned char m_pad[0xc4];
    void SetBorder(const CGuiBorderFill& border);
    void SetArrowMode(int nParam, int bFlagA, int bFlagB);
};

class CGuiHighlightElement {
public:
    unsigned char m_pad[0x90];
    void SetHighlight(void* pData);
};

class CGuiScrollBar {
public:
    unsigned char m_pad04[0xfc];
    CGuiPanelElement m_trackElement;      // +0x100
    CGuiPanelElement m_upArrowElement;    // +0x1c4
    unsigned char m_pad288[4];            // +0x288
    CGuiHighlightElement m_thumbElement;  // +0x28c
    CGuiPanelElement m_spacerElement;     // +0x31c
    CGuiPanelElement m_downArrowElement;  // +0x3e0

    virtual void VFunc00();
    virtual void SetExtent(const CGuiRect& rcExtent);

    void ConfigureElements(CGuiHighlightStyle* pThumbStyle,
                           CGuiBorderStyle* pTrackStyle,
                           CGuiBorderStyle* pArrowStyle,
                           int nWidth,
                           int nHeight,
                           int nArrowParam);
};

void CGuiScrollBar::ConfigureElements(CGuiHighlightStyle* pThumbStyle,
                                      CGuiBorderStyle* pTrackStyle,
                                      CGuiBorderStyle* pArrowStyle,
                                      int nWidth,
                                      int nHeight,
                                      int nArrowParam) {
    m_thumbElement.SetHighlight(&pThumbStyle->m_highlightData);
    m_trackElement.SetBorder(pTrackStyle->m_borderFill);
    m_upArrowElement.SetBorder(pArrowStyle->m_borderFill);
    m_upArrowElement.SetArrowMode(nArrowParam, 1, 0);
    m_spacerElement.SetBorder(
        CGuiBorderFill("", "", "", 2, 0, 1.0f, CVector3(1.0f, 1.0f, 1.0f), 0));
    CGuiPanelElement* pDown = &m_downArrowElement;
    pDown->SetBorder(
        CGuiBorderFill("", "", "", 2, 0, 1.0f, CVector3(1.0f, 1.0f, 1.0f), 0));
    pDown->SetArrowMode(nArrowParam, 0, 1);
    SetExtent(CGuiRect(0, 0, nWidth, nHeight));
}
