// Function: je_crt_00533670
// Address:  0x00533670 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:58:00.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00533670
/*
 * Notes:
 * Positions the OK and Cancel buttons below a GUI dialog box's message area, spacing both buttons evenly into thirds when the two-button flag is set or centering the OK button when single-button mode is active.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI dialog panel layout (`CGuiDialogBox::LayoutDialogButtons`). Recomputes button coordinates from the dialog's outer width and message text extent, then applies the updated extents via virtual `SetExtent`.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiDialogBox*` containing:
 *   - `+0x04`: `SGuiExtent m_extent` (dialog outer bounds; width at `+0x0c`)
 *   - `+0xd8`: `SGuiExtent m_messageExtent` (message top at `+0xdc`, height at `+0xe4`)
 *   - `+0x2c4`: `CGuiChildButton m_okButton` (`+0x2c4` vtable, `+0x2c8` `SGuiExtent m_extent`)
 *   - `+0x588`: `CGuiChildButton m_cancelButton` (`+0x588` vtable, `+0x58c` `SGuiExtent m_extent`)
 *   - `+0x5c0`: `unsigned int m_nDialogFlags` (bit `0x2` = two-button layout)
 * 
 * Algorithm & Side Effects:
 * 1. Copies `m_okButton.m_extent` and `m_cancelButton.m_extent` to stack locals `okExt` and `cancelExt`.
 * 2. Sets `okExt.m_nTop = m_messageExtent.m_nTop + m_messageExtent.m_nHeight + 10` and `cancelExt.m_nTop = okExt.m_nTop`.
 * 3. If `m_nDialogFlags & 2`, computes `nGap = (m_extent.m_nWidth - okExt.m_nWidth - cancelExt.m_nWidth) / 3`, placing `okExt.m_nLeft = nGap` and `cancelExt.m_nLeft = okExt.m_nWidth + nGap * 2`. Otherwise centers `okExt.m_nLeft = (m_extent.m_nWidth - okExt.m_nWidth) / 2`.
 * 4. Calls virtual `SetExtent` (`vtable+0x04`) on both `m_okButton` and `m_cancelButton`.
 * 
 * Edge Cases & Invariants:
 * - Both `SetExtent` calls execute unconditionally in single- and two-button modes.
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates a 0x20-byte stack frame for both 16-byte extents, lowers signed `/ 3` to magic-multiplier `imul 0x55555556` and `/ 2` to `cdq; sub eax, edx; sar eax, 1`, and assigns `okExt.m_nTop` directly before `cancelExt.m_nTop = okExt.m_nTop`.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiChildButton {
public:
    virtual void V00();
    virtual void SetExtent(SGuiExtent* pExtent);

    SGuiExtent m_extent;
};

class CGuiDialogBox {
public:
    unsigned char m_pad00[0x4];
    SGuiExtent m_extent;
    unsigned char m_pad14[0xc4];
    SGuiExtent m_messageExtent;
    unsigned char m_padE8[0x1dc];
    CGuiChildButton m_okButton;
    unsigned char m_pad2D8[0x2b0];
    CGuiChildButton m_cancelButton;
    unsigned char m_pad59C[0x24];
    unsigned int m_nDialogFlags;

    void LayoutDialogButtons();
};

void CGuiDialogBox::LayoutDialogButtons() {
    SGuiExtent okExt = m_okButton.m_extent;
    SGuiExtent cancelExt = m_cancelButton.m_extent;
    okExt.m_nTop = m_messageExtent.m_nTop + m_messageExtent.m_nHeight + 10;
    cancelExt.m_nTop = okExt.m_nTop;

    if (m_nDialogFlags & 2) {
        int nGap = (m_extent.m_nWidth - okExt.m_nWidth - cancelExt.m_nWidth) / 3;
        okExt.m_nLeft = nGap;
        cancelExt.m_nLeft = okExt.m_nWidth + nGap * 2;
    } else {
        okExt.m_nLeft = (m_extent.m_nWidth - okExt.m_nWidth) / 2;
    }

    m_okButton.SetExtent(&okExt);
    m_cancelButton.SetExtent(&cancelExt);
}
