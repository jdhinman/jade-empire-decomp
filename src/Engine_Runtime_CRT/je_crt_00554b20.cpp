// Function: je_crt_00554b20
// Address:  0x00554b20 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:07:35.247Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554b20
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiTabbedPanel::UpdateTabLayout` (0x00554b20, 246 bytes) is a `__thiscall` UI layout method in `Engine_Runtime_CRT.cpp` / tabbed GUI panel subsystem (called from 0x005551f0 and 0x00555250). When the panel's page count changes, it shows or hides four tab-navigation child widgets and dynamically resizes two list controls to either sit below the visible tab bar or expand upward into the reclaimed header space.
 * 
 * Parameters & Key Struct Offsets (`CGuiTabbedPanel`):
 * - `this` (`ECX` -> `ESI`): `CGuiTabbedPanel*`:
 *   - `+0x850` (`m_cPrimaryList`): `CGuiListControl` (`+0x04` `CGuiRect m_rcBounds`, vtable `+0x04` `SetBounds(const CGuiRect*)`).
 *   - `+0xd9c` (`m_cSecondaryList`): `CGuiListControl` (`+0x04` `CGuiRect m_rcBounds`, vtable `+0x04` `SetBounds`).
 *   - Four `CGuiTabWidget` controls (stride `0x1f0`, `m_rcBounds` at `+0x04`, `m_bVisible` bit 1 at `+0x38`):
 *     - `+0x12e8` (`m_cHeaderWidget`: `m_rcBounds.m_nTop` at `+0x12f0`, flags at `+0x1320`).
 *     - `+0x14d8` (`m_cPrevButton`: flags at `+0x1510`).
 *     - `+0x16c8` (`m_cNextButton`: flags at `+0x1700`).
 *     - `+0x1c98` (`m_cTabBarWidget`: `m_rcBounds.m_nTop` at `+0x1ca0`, `m_rcBounds.m_nHeight` at `+0x1ca8`, flags at `+0x1cd0`).
 *   - `+0x1e88` (`m_nPageCount`, `int32_t`): Total number of pages/tabs.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `bShowTabs = (m_nPageCount > 1)` and sets `m_bVisible` (bit 1 of the flags dword) on `m_cPrevButton`, `m_cNextButton`, `m_cHeaderWidget`, and `m_cTabBarWidget`.
 * 2. Copies both list controls' `CGuiRect` bounds (`m_nLeft, m_nTop, m_nWidth, m_nHeight`) into local 16-byte structs (`sub esp, 0x20`).
 * 3. Computes `nBottom = rcPrimary.m_nTop + rcPrimary.m_nHeight`.
 * 4. Computes `nTop`: if `m_cTabBarWidget.IsVisible()` is non-zero, `m_cTabBarWidget.m_rcBounds.m_nTop + m_cTabBarWidget.m_rcBounds.m_nHeight + 4`; otherwise `m_cHeaderWidget.m_rcBounds.m_nTop + 4`.
 * 5. Sets both lists' `m_nTop = nTop` and `m_nHeight = nBottom - nTop`, then commits via virtual `SetBounds(&rcPrimary)` and `SetBounds(&rcSecondary)`.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Both list controls share `rcPrimary`'s original bottom edge (`nBottom`), preserving alignment across resize events.
 * - Using trivial inline bitfield accessors `SetVisible(int32_t)` and `IsVisible()` prevents MSVC 7.1 `/O2` from keeping the last flags dword live in `al` across the rect copies (which would otherwise spill into `ebx`), yielding an exact 69/69 match (`stack_delta = 0`).
 */

struct CGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CGuiListControl {
public:
    CGuiRect m_rcBounds;

    virtual void Slot00();
    virtual void SetBounds(const CGuiRect* pBounds);
};

class CGuiTabWidget {
public:
    uint8_t  m_pad00[0x4];
    CGuiRect m_rcBounds;
    uint8_t  m_pad14[0x24];
    uint32_t m_bFlag0 : 1;
    uint32_t m_bVisible : 1;
    uint8_t  m_pad3c[0x1b4];

    void SetVisible(int32_t bVis) { m_bVisible = bVis; }
    int32_t IsVisible() const { return m_bVisible; }
};

class CGuiTabbedPanel {
public:
    uint8_t         m_pad00[0x850];
    CGuiListControl m_cPrimaryList;
    uint8_t         m_pad864[0x538];
    CGuiListControl m_cSecondaryList;
    uint8_t         m_padDb0[0x538];
    CGuiTabWidget   m_cHeaderWidget;
    CGuiTabWidget   m_cPrevButton;
    CGuiTabWidget   m_cNextButton;
    uint8_t         m_pad18b8[0x3e0];
    CGuiTabWidget   m_cTabBarWidget;
    int32_t         m_nPageCount;

    void UpdateTabLayout();
};

void CGuiTabbedPanel::UpdateTabLayout() {
    int32_t bShowTabs = (m_nPageCount > 1);
    m_cPrevButton.SetVisible(bShowTabs);
    m_cNextButton.SetVisible(bShowTabs);
    m_cHeaderWidget.SetVisible(bShowTabs);
    m_cTabBarWidget.SetVisible(bShowTabs);

    CGuiRect rcPrimary = m_cPrimaryList.m_rcBounds;
    CGuiRect rcSecondary = m_cSecondaryList.m_rcBounds;

    int32_t nBottom = rcPrimary.m_nTop + rcPrimary.m_nHeight;
    int32_t nTop;
    if (m_cTabBarWidget.IsVisible()) {
        nTop = m_cTabBarWidget.m_rcBounds.m_nTop + m_cTabBarWidget.m_rcBounds.m_nHeight;
    } else {
        nTop = m_cHeaderWidget.m_rcBounds.m_nTop;
    }
    nTop += 4;

    int32_t nHeight = nBottom - nTop;
    rcPrimary.m_nHeight = nHeight;
    rcSecondary.m_nHeight = nHeight;
    rcPrimary.m_nTop = nTop;
    rcSecondary.m_nTop = nTop;

    m_cPrimaryList.SetBounds(&rcPrimary);
    m_cSecondaryList.SetBounds(&rcSecondary);
}
