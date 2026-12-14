// Function: je_crt_0055e4c0
// Address:  0x0055e4c0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:55:56.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e4c0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora GUI screen input event handler (`CGuiInventoryScreen::HandleInputEvent`). Routes input events depending on whether the screen's submode flag (`+0xA24`) is active: when active, intercepts event `0x23` to confirm the currently selected list item; otherwise refreshes the global list control if unlocked and non-empty before forwarding to the base screen handler.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CGuiInventoryScreen` (derived from `CGuiScreenBase`).
 *   - `+0xD4`: embedded `CGuiListBox m_listBox` (`GetSelectedItem` at `0x521C00`).
 *   - `+0x5C4`: `int m_nItemCount`.
 *   - `+0xA00`: `int m_nLocked`.
 *   - `+0xA24`: `int m_nSubmodeActive`.
 * - `nEventId` (`[esp+0x8]` after `push esi`), `nParam` (`[esp+0xC]`): input event ID and parameter (`ret 0x8`).
 * - `g_GlobalListControl` (`0x75B528`): global GUI list/selection control (`RefreshSelection` at `0x51C2E0`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nSubmodeActive != 0`:
 *    - If `nEventId == 0x23`, queries `m_listBox.GetSelectedItem()`. If non-null, calls `OnConfirmSelection(m_listBox.GetSelectedItem(), 1)` (`0x55C030`) and returns.
 *    - Otherwise delegates directly to `CGuiScreenBase::HandleInputEvent(nEventId, nParam)` (`0x51C430`) and returns.
 * 2. When `m_nSubmodeActive == 0`:
 *    - If `m_nLocked == 0 && m_nItemCount > 0`, invokes `g_GlobalListControl.RefreshSelection()`.
 *    - Delegates to `CGuiScreenBase::HandleInputEvent(nEventId, nParam)`.
 * 
 * Compiler Codegen Details:
 * - Calling `OnConfirmSelection(m_listBox.GetSelectedItem(), 1)` pushes `1` right-to-left before the second `GetSelectedItem()` call, matching `push 1; mov ecx, edi; call; push eax; mov ecx, esi; call`.
 */

class CGuiListBox {
public:
    void* GetSelectedItem();
};

class CGuiGlobalControl {
public:
    void RefreshSelection();
};

extern CGuiGlobalControl g_GlobalListControl;

class CGuiScreenBase {
public:
    void HandleInputEvent(int nEventId, int nParam);
};

class CGuiInventoryScreen : public CGuiScreenBase {
public:
    unsigned char m_pad00[0xD4];
    CGuiListBox m_listBox;
    unsigned char m_padD5[0x4EF];
    int m_nItemCount;
    unsigned char m_pad5C8[0x438];
    int m_nLocked;
    unsigned char m_padA04[0x20];
    int m_nSubmodeActive;

    void OnConfirmSelection(void* pItem, int nFlag);
    void HandleInputEvent(int nEventId, int nParam);
};

void CGuiInventoryScreen::HandleInputEvent(int nEventId, int nParam) {
    if (m_nSubmodeActive != 0) {
        if (nEventId == 0x23) {
            if (m_listBox.GetSelectedItem() != 0) {
                OnConfirmSelection(m_listBox.GetSelectedItem(), 1);
            }
            return;
        }
        CGuiScreenBase::HandleInputEvent(nEventId, nParam);
        return;
    }
    if (m_nLocked == 0 && m_nItemCount > 0) {
        g_GlobalListControl.RefreshSelection();
    }
    CGuiScreenBase::HandleInputEvent(nEventId, nParam);
}
