// Function: je_crt_005799f0
// Address:  0x005799f0 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:15:50.662Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005799f0
/*
 * Notes:
 * CGuiDualListPanel::OnFocusTransfer handles lateral navigation between the left and right synchronized multi-column list boxes in a dual-pane GUI panel (such as inventory/store or party/technique screens), clamping the target row index to the destination list size, synchronizing all columns on the destination side, clearing selection on the source side, transferring panel focus, and clearing the pending-focus flag.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CGuiDualListPanel*`, `ecx`):
 *   - `vtable+0x08`: `SetFocusedControl(CGuiListBox* pList, int32_t bForce)`.
 *   - `+0x48`: `uint32_t m_nPanelFlags` (bit `0x400` / byte `+0x49` mask `~0x04` cleared on exit).
 *   - `+0x6a8` (`m_LeftListA`), `+0xbf4` (`m_LeftListB`), `+0x1140` (`m_RightListA`), `+0x168c` (`m_RightListB`), `+0x1bd8` (`m_RightListC`): five contiguous `CGuiListBox` members of size `0x54c` bytes each, where each `CGuiListBox` holds `int32_t m_nItemCount` at `+0x4f0` (`0x10e4` for `m_LeftListB`, `0x20c8` for `m_RightListC`) and `int16_t m_nSelectedRow` at `+0x51e`.
 *   - `+0x23e8`: `int32_t m_nActiveDragIndex`, `+0x23ec`: `int32_t m_nPendingTransferIndex`.
 * - `pControl` (`CGuiControl*`, `[esp+0x4]`): focused widget (or child whose `m_pParent` at `+0x28` is a `CGuiListBox` via `AsListBox()` at `vtable+0x10`).
 * - `nDirection` (`int32_t`, `[esp+0x8]`): returns immediately unless `nDirection == -1`.
 * 
 * Algorithm and codegen notes:
 * - Resolves `pList` from `pControl->AsListBox()`, falling back to `pControl->m_pParent->AsListBox()`.
 * - Only transfers selection when both `m_nActiveDragIndex < 0` and `m_nPendingTransferIndex < 0`, otherwise skips straight to clearing `m_nPanelFlags &= ~0x400` (`and BYTE PTR [esi+0x49], 0xfb`).
 * - If `pList` is one of the left columns (`&m_LeftListA` or `&m_LeftListB`), clamps `nRow` to `m_RightListC.m_nItemCount - 1`, selects `nRow` across `m_RightListC`/`A`/`B`, deselects (`-1`) `m_LeftListA`/`B`, and focuses `&m_RightListB`; otherwise performs the mirror transfer to the left columns and focuses `&m_LeftListB`.
 */

#include "je_common.h"

class CGuiListBox;

class CGuiControl {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual CGuiListBox* AsListBox() { return 0; }

    uint8_t m_pad04[0x24];
    CGuiControl* m_pParent;
};

class CGuiListBox {
public:
    uint8_t m_pad00[0x4f0];
    int32_t m_nItemCount;
    uint8_t m_pad4F4[0x2a];
    int16_t m_nSelectedRow;
    uint8_t m_pad520[0x2c];

    void SetSelectedRow(int32_t nRow, int32_t bNotify);
};

class CGuiDualListPanel {
public:
    virtual void V00() {}
    virtual void V01() {}
    virtual void SetFocusedControl(CGuiListBox* pList, int32_t bForce) {}

    uint8_t m_pad04[0x44];
    uint32_t m_nPanelFlags;
    uint8_t m_pad4C[0x65c];
    CGuiListBox m_LeftListA;
    CGuiListBox m_LeftListB;
    CGuiListBox m_RightListA;
    CGuiListBox m_RightListB;
    CGuiListBox m_RightListC;
    uint8_t m_pad2124[0x2c4];
    int32_t m_nActiveDragIndex;
    int32_t m_nPendingTransferIndex;

    void OnFocusTransfer(CGuiControl* pControl, int32_t nDirection);
};

void CGuiDualListPanel::OnFocusTransfer(CGuiControl* pControl, int32_t nDirection) {
    if (nDirection != -1) {
        return;
    }

    CGuiListBox* pList = pControl->AsListBox();
    if (!pList) {
        pList = pControl->m_pParent->AsListBox();
        if (!pList) {
            return;
        }
    }

    if (m_nActiveDragIndex < 0 && m_nPendingTransferIndex < 0) {
        int32_t nRow = pList->m_nSelectedRow;
        if (pList == &m_LeftListA || pList == &m_LeftListB) {
            if (nRow >= m_RightListC.m_nItemCount) {
                nRow = m_RightListC.m_nItemCount - 1;
            }
            m_RightListC.SetSelectedRow(nRow, 0);
            m_RightListA.SetSelectedRow(nRow, 0);
            m_RightListB.SetSelectedRow(nRow, 0);
            m_LeftListA.SetSelectedRow(-1, 0);
            m_LeftListB.SetSelectedRow(-1, 0);
            SetFocusedControl(&m_RightListB, 0);
        } else {
            if (nRow >= m_LeftListB.m_nItemCount) {
                nRow = m_LeftListB.m_nItemCount - 1;
            }
            m_LeftListA.SetSelectedRow(nRow, 0);
            m_LeftListB.SetSelectedRow(nRow, 0);
            m_RightListC.SetSelectedRow(-1, 0);
            m_RightListA.SetSelectedRow(-1, 0);
            m_RightListB.SetSelectedRow(-1, 0);
            SetFocusedControl(&m_LeftListB, 0);
        }
    }

    m_nPanelFlags &= ~0x400;
}
