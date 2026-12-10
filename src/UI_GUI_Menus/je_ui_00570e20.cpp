// Function: je_ui_00570e20
// Address:  0x00570e20 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:03:14.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570e20
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiOptionsPanel::OnIncrementOption` (0x00570e20, 244 bytes) is a `__thiscall` UI input callback in `UI_GUI_Menus.cpp`. It handles right/increment press (`nEvent == 1`) and hold-repeat (`nEvent == 3`) events for the options list panel, toggling a special binary Yes/No option (StrRef `0x1fbff`) on single press and throttling hold-repeat increments for all other options before delegating to `ApplyOptionDelta`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX` -> `ESI`): `CGuiOptionsPanel*`:
 *   - `+0x2c` (`m_pScreen`): Active `CGuiScreen*` (vtable `+0x5c` / slot 23 `IsActive()`).
 *   - `+0x2c4` (`m_cOptionList`): Embedded option-name list (`GetSelectedItem()` at 0x00521c00; item vtable `+0x40` / slot 16 `GetLabel()`).
 *   - `+0x7e2` (`m_nSelectedIndex`, `int16_t`): Currently highlighted option row index.
 *   - `+0x810` (`m_cValueList`): Parallel option-value list (`GetItemByIndex(int32_t)` at 0x00521bd0).
 * - `pSender` (`void*`, `[esp+0x4]`): Unused UI sender control (`ret 0x8`).
 * - `nEvent` (`int32_t`, `[esp+0x8]` -> `EBX`): Event code; only `1` (press) and `3` (repeat) are processed.
 * - `CGuiOptionLabel`: `+0x1b8` embedded `CGuiTextField` (`+0x0c` `m_nStrRef` = `+0x1c4` from label base, `SetTextStrRef` at 0x005292f0).
 * - `g_nOptionRepeatCounter` (0x0076cc88): Global repeat throttle counter incremented up to 5 before triggering a repeat step.
 * 
 * Algorithm & Side Effects:
 * 1. Returns early if `m_pScreen == 0`, `!m_pScreen->IsActive()`, or `nEvent` is neither `1` nor `3`.
 * 2. Retrieves `pLabel = m_cOptionList.GetSelectedItem()->GetLabel()`; returns early if NULL.
 * 3. If `pLabel->m_cTextField.m_nStrRef == 0x1fbff`: on `nEvent == 1`, looks up the matching value entry at `m_nSelectedIndex` and toggles its text field StrRef between `0x93` and `0x94`; returns either way (ignoring hold-repeat `nEvent == 3`).
 * 4. For all other options, if `nEvent == 3`, checks `g_nOptionRepeatCounter >= 5`; if less than 5, increments the counter and returns, otherwise resets it to `0`.
 * 5. Calls `ApplyOptionDelta(1, m_cOptionList.GetSelectedItem(), m_cValueList.GetItemByIndex(m_nSelectedIndex))` (`0x00570ab0`).
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Caching `CGuiScreen* pScreen = m_pScreen;` produces `mov ecx, [esi+0x2c]; test ecx, ecx; je` without redundant reload.
 * - Caching `CGuiTextField* pField = &pValue->m_cTextField;` emits `mov ecx, eax; add ecx, 0x1b8; cmp DWORD PTR [ecx+0xc], 0x93` under MSVC 7.1 `/O2 /G7`, and structuring the repeat check as `if (g_nOptionRepeatCounter >= 5) { ... } else { ... return; }` places the increment block at the bottom of the function (`73/73` instructions, `stack_delta = 0`).
 */

class CGuiScreen {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual int32_t IsActive();
};

class CGuiTextField {
public:
    uint8_t m_pad00[0xc];
    int32_t m_nStrRef;

    void SetTextStrRef(int32_t nStrRef);
};

class CGuiOptionLabel {
public:
    uint8_t       m_pad00[0x1b8];
    CGuiTextField m_cTextField;
};

class CGuiOptionEntry {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual CGuiOptionLabel* GetLabel();
};

class CGuiOptionList {
public:
    CGuiOptionEntry* GetSelectedItem();
    CGuiOptionLabel* GetItemByIndex(int32_t nIndex);
};

extern int32_t g_nOptionRepeatCounter;

class CGuiOptionsPanel {
public:
    uint8_t        m_pad00[0x2c];
    CGuiScreen*    m_pScreen;
    uint8_t        m_pad30[0x294];
    CGuiOptionList m_cOptionList;
    uint8_t        m_pad2c5[0x51d];
    int16_t        m_nSelectedIndex;
    uint8_t        m_pad7e4[0x2c];
    CGuiOptionList m_cValueList;

    void ApplyOptionDelta(int32_t nDelta, CGuiOptionEntry* pOption, CGuiOptionLabel* pValue);
    void OnIncrementOption(void* pSender, int32_t nEvent);
};

void CGuiOptionsPanel::OnIncrementOption(void* pSender, int32_t nEvent) {
    CGuiScreen* pScreen = m_pScreen;
    if (pScreen == 0 || !pScreen->IsActive()) {
        return;
    }

    if (nEvent != 1 && nEvent != 3) {
        return;
    }

    CGuiOptionLabel* pLabel = m_cOptionList.GetSelectedItem()->GetLabel();
    if (pLabel == 0) {
        return;
    }

    if (pLabel->m_cTextField.m_nStrRef == 0x1fbff) {
        if (nEvent == 1) {
            CGuiOptionLabel* pValue = m_cValueList.GetItemByIndex(m_nSelectedIndex);
            CGuiTextField* pField = &pValue->m_cTextField;
            if (pField->m_nStrRef == 0x93) {
                pField->SetTextStrRef(0x94);
            } else {
                pField->SetTextStrRef(0x93);
            }
        }
        return;
    }

    if (nEvent == 3) {
        if (g_nOptionRepeatCounter >= 5) {
            g_nOptionRepeatCounter = 0;
        } else {
            g_nOptionRepeatCounter++;
            return;
        }
    }

    ApplyOptionDelta(1, m_cOptionList.GetSelectedItem(), m_cValueList.GetItemByIndex(m_nSelectedIndex));
}
