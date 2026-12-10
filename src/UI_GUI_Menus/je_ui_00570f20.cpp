// Function: je_ui_00570f20
// Address:  0x00570f20 (250 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:10:54.144Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570f20
/*
 * Notes:
 * CGuiOptionsPanel::HandleDirectionInput (UI options panel / directional input handler) responds to horizontal or repeat directional inputs on the active option row, toggling a special boolean string-ref option or forwarding throttled selection changes to ApplyOptionSelection.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CGuiOptionsPanel instance.
 *   - +0x2C: m_pFocusControl (CGuiFocusTarget*) with virtual +0x5C IsVisible().
 *   - +0x2C4: m_optionList (CGuiListBox) providing GetSelectedItem().
 *   - +0x7E2: m_nSelectedRow (int16_t, sign-extended to int32_t when indexing m_valueList).
 *   - +0x810: m_valueList (CGuiListBox) providing GetItem(int32_t); item +0x1B8 is CGuiTextField with m_nStrRef at +0x0C and SetStrRef at 0x5292F0.
 * - nUnused ([esp+0xC]): unused parameter; nDirection ([esp+0x10]): signed directional step (callee cleans 8 bytes via ret 0x8).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pFocusControl is null or not visible.
 * 2. Computes nAbsDir = abs(nDirection) and returns unless nAbsDir is 1 or 3.
 * 3. Queries the currently selected option item's label control (virtual +0x40); returns if null.
 * 4. If pLabel->m_nOptionTag (+0x1C4) equals 0x1FBFF, handles only nAbsDir == 1 by toggling the corresponding value item's m_nStrRef between 0x93 and 0x94 via SetStrRef, then returns.
 * 5. Otherwise, for repeat input nAbsDir == 3, throttles using global g_nScrollThrottleCount (0x76CC8C): if >= 5 resets to 0 and proceeds, else increments by 1 and returns.
 * 6. Calls ApplyOptionSelection(-1, m_optionList.GetSelectedItem(), m_valueList.GetItem(m_nSelectedRow)).
 * 
 * Compiler Codegen Notes:
 * Caching m_pFocusControl in a local pointer avoids reloading [esi+0x2C] before the virtual call, and structuring the throttle check as if (g_nScrollThrottleCount >= 5) { ... } else { ++...; return; } reproduces the exact jl branch to the out-of-line increment-and-return epilogue.
 */

#include "je_common.h"

extern int32_t g_nScrollThrottleCount;

class CGuiTextField {
public:
    uint8_t m_pad00[0x0C];
    int32_t m_nStrRef;

    void SetStrRef(int32_t nStrRef);
};

class CGuiControlBase {
public:
    uint8_t m_pad00[0x1C4];
    int32_t m_nOptionTag;
};

class CGuiListItem {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual CGuiControlBase* AsLabelControl();

    uint8_t m_pad04[0x1B4];
    CGuiTextField m_textField;
};

class CGuiFocusTarget {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual int32_t IsVisible();
};

class CGuiListBox {
public:
    CGuiListItem* GetItem(int32_t nIndex);
    CGuiListItem* GetSelectedItem();
};

class CGuiOptionsPanel {
public:
    uint8_t m_pad00[0x2C];
    CGuiFocusTarget* m_pFocusControl;
    uint8_t m_pad30[0x294];
    CGuiListBox m_optionList;
    uint8_t m_pad2C5[0x51D];
    int16_t m_nSelectedRow;
    uint8_t m_pad7E4[0x2C];
    CGuiListBox m_valueList;

    void ApplyOptionSelection(int32_t nMode, CGuiListItem* pOptionItem, CGuiListItem* pValueItem);
    void HandleDirectionInput(int32_t nUnused, int32_t nDirection);
};

void CGuiOptionsPanel::HandleDirectionInput(int32_t nUnused, int32_t nDirection) {
    CGuiFocusTarget* pFocus = m_pFocusControl;
    if (!pFocus || !pFocus->IsVisible()) {
        return;
    }

    int32_t nAbsDir = nDirection < 0 ? -nDirection : nDirection;
    if (nAbsDir != 1 && nAbsDir != 3) {
        return;
    }

    CGuiControlBase* pLabel = m_optionList.GetSelectedItem()->AsLabelControl();
    if (!pLabel) {
        return;
    }

    if (pLabel->m_nOptionTag == 0x1FBFF) {
        if (nAbsDir == 1) {
            CGuiTextField* pText = &m_valueList.GetItem(m_nSelectedRow)->m_textField;
            if (pText->m_nStrRef == 0x93) {
                pText->SetStrRef(0x94);
            } else {
                pText->SetStrRef(0x93);
            }
        }
        return;
    }

    if (nAbsDir == 3) {
        if (g_nScrollThrottleCount >= 5) {
            g_nScrollThrottleCount = 0;
        } else {
            ++g_nScrollThrottleCount;
            return;
        }
    }

    ApplyOptionSelection(-1, m_optionList.GetSelectedItem(), m_valueList.GetItem(m_nSelectedRow));
}
