// Function: je_ui_00520060
// Address:  0x00520060 (216 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:17:38.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00520060
/*
 * Notes:
 * Initializes a three-layer UI bar/meter widget in `UI_GUI_Menus.cpp` (`CUIBarWidget::InitWidget`, `__thiscall`, `ret 0x10`), configuring its bounding rectangle, background panel, and two textured overlay layers before dispatching its virtual layout update.
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`): `CUIBarWidget` instance with vtable at `+0x00`, 16-byte `m_rcBounds` rectangle at `+0x04`, background panel at `+0xb4`, secondary overlay panel at `+0x178`, and primary overlay panel at `+0x210`.
 * - `rRect`: 16-byte bounding rectangle copied inline (four 32-bit loads/stores) into `m_rcBounds`.
 * - `rBackground`: 16-byte `CResRef` identifying the background texture/frame passed to `m_panelBackground.InitBackground` (`0x00528750`).
 * - `rPrimary`, `rSecondary`: 16-byte `CResRef` identifiers for the primary and secondary overlay fills.
 * 
 * Algorithm & side effects:
 * 1. Copies `rRect` into `this->m_rcBounds` and initializes `this->m_panelBackground` (`+0xb4`) with `(m_rcBounds, rBackground)`.
 * 2. Constructs a local 44-byte `CUIFill` (`0x00527130`) using a temporary default-constructed `CResRef` (`0x00654d20`), three zero integer flags, style/mode `0x12`, alpha `1.0f`, and a white RGB `Vector3(1.0f, 1.0f, 1.0f)`.
 * 3. Binds `rPrimary` onto the fill via `CUIFill::SetTexture(rPrimary, 0)` (`0x005271c0`) and initializes `m_panelPrimary` (`+0x210`, `0x00529070`), then rebinds `rSecondary` and initializes `m_panelSecondary` (`+0x178`).
 * 4. Invokes virtual slot 1 (`vtable+0x04`, `SetBounds(m_rcBounds)`) to apply geometry updates.
 * 
 * Compiler & ABI notes:
 * - The embedded 16-byte `CResRef` inside `CUIFill` (at frame `+0x1c`) and the temporary `CResRef` (at `+0x0c`) trigger MSVC 7.1 `/GS` cookie protection (`0x4c`-byte frame with cookie at `+0x48`), while the three-float `Vector3` sits at frame `+0x00`.
 */

#include "je_common.h"

struct UIRect {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;
};

struct CUIResRef {
    char m_resRef[16];
    CUIResRef();
};

struct CUIFill {
    CUIResRef m_resRef;    // +0x00..+0x0f
    int m_anFields[7];     // +0x10..+0x2b (total 0x2c bytes)

    CUIFill(const CUIResRef& rResRef, int nParam1, int nParam2, int nParam3, int nParam4, float fAlpha, const Vector3& vColor);
    void SetTexture(const CUIResRef& rResRef, int bForce);
};

struct CUIPanel {
    uint8_t m_aData[0x98];
    void InitBackground(const UIRect& rRect, const CUIResRef& rResRef);
    void InitOverlay(const UIRect& rRect, const CUIFill& rFill);
};

struct CUIBarWidget {
    UIRect m_rcBounds;           // +0x04..+0x13
    uint8_t m_aPad14[0xa0];      // +0x14..+0xb3
    CUIPanel m_panelBackground;  // +0xb4..+0x14b
    uint8_t m_aPad14C[0x2c];     // +0x14c..+0x177
    CUIPanel m_panelSecondary;   // +0x178..+0x20f
    CUIPanel m_panelPrimary;     // +0x210..+0x2a7

    virtual void OnDestroy();
    virtual void SetBounds(const UIRect& rRect);

    void InitWidget(const UIRect& rRect, const CUIResRef& rBackground, const CUIResRef& rPrimary, const CUIResRef& rSecondary);
};

void CUIBarWidget::InitWidget(
    const UIRect& rRect,
    const CUIResRef& rBackground,
    const CUIResRef& rPrimary,
    const CUIResRef& rSecondary)
{
    m_rcBounds = rRect;
    m_panelBackground.InitBackground(m_rcBounds, rBackground);

    Vector3 vColor;
    vColor.x = 1.0f;
    vColor.y = 1.0f;
    vColor.z = 1.0f;
    CUIFill fill(CUIResRef(), 0, 0, 0, 0x12, 1.0f, vColor);

    fill.SetTexture(rPrimary, 0);
    m_panelPrimary.InitOverlay(m_rcBounds, fill);

    fill.SetTexture(rSecondary, 0);
    m_panelSecondary.InitOverlay(m_rcBounds, fill);

    SetBounds(m_rcBounds);
}
