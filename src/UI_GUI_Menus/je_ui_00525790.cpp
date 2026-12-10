// Function: je_ui_00525790
// Address:  0x00525790 (288 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:44:50.470Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525790
/*
 * Notes:
 * CGuiIconTextItem::SetExtent updates the bounding rectangle of an Aurora GUI icon-and-label list item and propagates derived sub-extents to its three icon state widgets, two text label widgets, and a combined overlay widget.
 * 
 * Parameters and struct layout:
 * - `this` (`CGuiIconTextItem*`, ECX): composite GUI control holding `SGuiExtent m_cExtent` (16 bytes: `m_nLeft`, `m_nTop`, `m_nWidth`, `m_nHeight`) at `+0x04`, `CGuiChildControl m_cPrimaryLabel` at `+0xA8`, `CGuiChildControl m_cSecondaryLabel` at `+0x16C`, `CGuiOverlayControl m_cOverlay` at `+0x230`, three icon controls `m_cIconNormal` (`+0x2C4`, storing `m_nFixedWidth` at `+0x2D0` and `m_nFixedHeight` at `+0x2D4`), `m_cIconHighlight` (`+0x388`), `m_cIconDisabled` (`+0x44C`), and `int32_t m_bUseFixedIconSize` at `+0x510`.
 * - `rExtent` (`const SGuiExtent&`, stack arg 1): new outer rectangle.
 * 
 * Algorithm and side effects:
 * 1. Copies `rExtent` into `m_cExtent`.
 * 2. Builds `cSubExtent` at `(m_nLeft, m_nTop)` with square size `(m_nHeight, m_nHeight)`, or overrides its `(width, height)` from `m_cIconNormal.m_nFixedWidth/Height` when `m_bUseFixedIconSize != 0`.
 * 3. Applies `cSubExtent` via virtual `SetExtent` (vtable `+0x04`) to `m_cIconNormal`, `m_cIconHighlight`, and `m_cIconDisabled`.
 * 4. Shifts `cSubExtent` right by the icon width (`m_nLeft += m_nWidth`, `m_nWidth = m_cExtent.m_nWidth - m_nWidth`, `m_nHeight = m_cExtent.m_nHeight`) and applies it to `m_cPrimaryLabel` and `m_cSecondaryLabel`.
 * 5. Queries `GetBounds()` (`0x526d20`) on both labels, merges them via `CombineGuiExtents` (`0x51b6b0`), and passes the combined extent to `m_cOverlay.SetExtent(...)`.
 * 
 * Compiler codegen notes:
 * - Giving `SGuiExtent` a user-declared default constructor `SGuiExtent() {}` causes MSVC 7.1 to bind the sret return value of `CombineGuiExtents` directly to `const SGuiExtent&` without copying into an extra temporary, keeping the local frame at exactly `sub esp, 0x40` (4 x 16 bytes) and caching `m_cOverlay`'s vtable in `ebp`.
 */

typedef signed int int32_t;

struct SGuiExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;

    SGuiExtent() {}
};

SGuiExtent __cdecl CombineGuiExtents(const SGuiExtent& rA, const SGuiExtent& rB);

class CGuiChildControl {
public:
    virtual void VFunc00();
    virtual void SetExtent(const SGuiExtent& rExtent);

    unsigned char m_pad04[0x08];
    int32_t m_nFixedWidth;
    int32_t m_nFixedHeight;
    unsigned char m_pad14[0xB0];

    SGuiExtent GetBounds();
};

class CGuiOverlayControl {
public:
    virtual void VFunc00();
    virtual void SetExtent(const SGuiExtent& rExtent);

    unsigned char m_pad04[0x90];
};

class CGuiIconTextItem {
public:
    unsigned char m_pad00[0x04];
    SGuiExtent m_cExtent;
    unsigned char m_pad14[0x94];
    CGuiChildControl m_cPrimaryLabel;
    CGuiChildControl m_cSecondaryLabel;
    CGuiOverlayControl m_cOverlay;
    CGuiChildControl m_cIconNormal;
    CGuiChildControl m_cIconHighlight;
    CGuiChildControl m_cIconDisabled;
    int32_t m_bUseFixedIconSize;

    void SetExtent(const SGuiExtent& rExtent);
};

void CGuiIconTextItem::SetExtent(const SGuiExtent& rExtent) {
    m_cExtent = rExtent;

    SGuiExtent cSubExtent;
    cSubExtent.m_nLeft = m_cExtent.m_nLeft;
    cSubExtent.m_nTop = m_cExtent.m_nTop;
    cSubExtent.m_nWidth = m_cExtent.m_nHeight;
    cSubExtent.m_nHeight = m_cExtent.m_nHeight;

    if (m_bUseFixedIconSize != 0) {
        cSubExtent.m_nWidth = m_cIconNormal.m_nFixedWidth;
        cSubExtent.m_nHeight = m_cIconNormal.m_nFixedHeight;
    }

    m_cIconNormal.SetExtent(cSubExtent);
    m_cIconHighlight.SetExtent(cSubExtent);
    m_cIconDisabled.SetExtent(cSubExtent);

    cSubExtent.m_nHeight = m_cExtent.m_nHeight;
    cSubExtent.m_nLeft += cSubExtent.m_nWidth;
    cSubExtent.m_nWidth = m_cExtent.m_nWidth - cSubExtent.m_nWidth;

    m_cPrimaryLabel.SetExtent(cSubExtent);
    m_cSecondaryLabel.SetExtent(cSubExtent);
    m_cOverlay.SetExtent(CombineGuiExtents(m_cPrimaryLabel.GetBounds(), m_cSecondaryLabel.GetBounds()));
}
