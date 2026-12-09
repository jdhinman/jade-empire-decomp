// Function: je_ui_0056fbf0
// Address:  0x0056fbf0 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:38:29.079Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056fbf0
/*
 * Notes:
 * CGuiSettingsListScreen::OnToggleOption handles toggling a boolean option entry in the settings list screen or opening a sub-option dialog for special row types.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiSettingsListScreen`, holding `void* m_pFocusedControl` at `+0x2c`, `CGuiToggleList m_ToggleItems` at `+0xef0`, and `CGuiToggleList m_OptionList` at `+0x143c` (with `short m_nSelectedIndex` at `+0x195a`, offset `+0x51e` inside `CGuiToggleList`).
 * - `CGuiBaseControl` exposes virtual `GetRowMeta()` at vtable `+0x44` (slot 17), returning `CGuiRowMeta*` with `int m_nItemType` at `+0x1c4`.
 * - `CGuiToggleItem` embeds `CGuiTextLabel m_StatusLabel` at `+0x28c` and a 1-bit `unsigned int m_bEnabled : 1` bitfield at `+0x2c8`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `CGuiBaseControl* pControl`, `void* pAction`.
 * 
 * Algorithm & Side Effects:
 * - Returns immediately unless `pAction` equals `(void*)-1` or `&g_sGuiConfirmAction` (`0x75b528`).
 * - Resolves `pTarget = (m_pFocusedControl == &m_OptionList) ? m_OptionList.GetSelectedControl() : pControl`.
 * - Queries `pTarget->GetRowMeta()`; if non-null, checks `m_nItemType`: `0xab` invokes `OpenSubOptionDialog(3)` and returns, `0xa9` returns without toggling, and all other types look up `pItem = m_ToggleItems.GetItemAt(m_OptionList.m_nSelectedIndex)`.
 * - If `pItem != 0`, flips `pItem->m_bEnabled = ~pItem->m_bEnabled` and updates `pItem->m_StatusLabel.SetStrRef(pItem->m_bEnabled ? 0x93 : 0x94)`.
 * 
 * Compiler Codegen:
 * - Bitwise inversion of a 1-bit `unsigned int` bitfield emits `not / xor / and 1 / xor`, followed by `and cl, 1; neg cl; sbb ecx, ecx; add ecx, 0x94` for the ternary StrRef selection (`57/57`).
 */

#include "je_common.h"

struct SGuiActionToken {
    int m_nCode;
};

extern SGuiActionToken g_sGuiConfirmAction;

class CGuiTextLabel {
public:
    void SetStrRef(int nStrRef);
};

class CGuiToggleItem {
public:
    unsigned char m_padA[0x28c];
    CGuiTextLabel m_StatusLabel;
    unsigned char m_padB[0x3b];
    unsigned int m_bEnabled : 1;
};

class CGuiRowMeta {
public:
    unsigned char m_pad[0x1c4];
    int m_nItemType;
};

class CGuiBaseControl {
public:
    virtual ~CGuiBaseControl();
    virtual void OnInit();
    virtual void OnDestroy();
    virtual void OnUpdate();
    virtual void OnRender();
    virtual void OnShow();
    virtual void OnHide();
    virtual void OnFocus();
    virtual void OnBlur();
    virtual void OnKeyDown();
    virtual void OnKeyUp();
    virtual void OnMouseMove();
    virtual void OnMouseDown();
    virtual void OnMouseUp();
    virtual void OnEnable();
    virtual void OnDisable();
    virtual void SetBounds();
    virtual CGuiRowMeta* GetRowMeta();
};

class CGuiToggleList {
public:
    CGuiToggleItem* GetItemAt(int nIndex);
    CGuiBaseControl* GetSelectedControl();

    unsigned char m_padA[0x51e];
    short m_nSelectedIndex;
    unsigned char m_padB[0x2c];
};

class CGuiSettingsListScreen {
public:
    void OpenSubOptionDialog(int nMode);
    void OnToggleOption(CGuiBaseControl* pControl, void* pAction);

    unsigned char m_padA[0x2c];
    void* m_pFocusedControl;
    unsigned char m_padB[0xec0];
    CGuiToggleList m_ToggleItems;
    CGuiToggleList m_OptionList;
};

void CGuiSettingsListScreen::OnToggleOption(CGuiBaseControl* pControl, void* pAction) {
    if (pAction == (void*)-1 || pAction == (void*)&g_sGuiConfirmAction) {
        CGuiBaseControl* pTarget;
        if (m_pFocusedControl == &m_OptionList) {
            pTarget = m_OptionList.GetSelectedControl();
        } else {
            pTarget = pControl;
        }

        if (pTarget->GetRowMeta() != 0) {
            int nType = pTarget->GetRowMeta()->m_nItemType;
            if (nType == 0xab) {
                OpenSubOptionDialog(3);
                return;
            }
            if (nType != 0xa9) {
                CGuiToggleItem* pItem = m_ToggleItems.GetItemAt(m_OptionList.m_nSelectedIndex);
                if (pItem != 0) {
                    pItem->m_bEnabled = ~pItem->m_bEnabled;
                    pItem->m_StatusLabel.SetStrRef(pItem->m_bEnabled ? 0x93 : 0x94);
                }
            }
        }
    }
}
