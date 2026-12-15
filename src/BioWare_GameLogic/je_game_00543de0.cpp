// Function: je_game_00543de0
// Address:  0x00543de0 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:03:45.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543de0
/*
 * Notes:
 * CGuiOptionsControls::CyclePreviousBinding(CGuiListItem* pItem, int32_t nDirection) cycles the currently selected control-mapping slot backward through up to 8 candidate key-binding entries on the Controls options screen (tab 7) and updates the selected list item's display label.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiOptionsControls* options panel instance.
 * - pItem ([esp+0x10]): unused incoming parameter slot overwritten by m_listBox.GetSelectedItem() (0x00521c00).
 * - nDirection ([esp+0x14]): input direction; only -1 or 1 is accepted.
 * - +0x620: CGuiListBox m_listBox (GetSelectedItem at 0x00521c00 returns CGuiListItem* with CGuiTextLabel m_label at +0x28c).
 * - +0xb3e: int16_t m_nSelectedRow (sign-extended to nSlot; valid range 0..3).
 * - +0x2d80: CKeyBindingConfig m_keyConfig (GetBindingName at 0x00594520, GetBindingStrRef at 0x00594ae0).
 * - +0x3054: int32_t m_aBindingIndices[4] (per-slot binding table index, decremented by 4 per step with wrap-around to 28 when negative).
 * - +0x6038: int32_t m_nActiveTab (must equal 7).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if nDirection is neither -1 nor 1, or if m_nActiveTab != 7.
 * 2. Reads nSlot = m_nSelectedRow and queries pItem = m_listBox.GetSelectedItem(); early-returns if nSlot < 0 or nSlot > 3.
 * 3. Loops up to 8 iterations: decrements m_aBindingIndices[nSlot] by 4 (wrapping negative values to 28 = 0x1c).
 * 4. Queries m_keyConfig.GetBindingName(nSlot). If non-null and not equal to "-" (via strcmp at 0x006b56cc), looks up the string ref via GetBindingStrRef (0x00594ae0), updates pItem->m_label.SetStrRef (0x005292f0), and returns immediately.
 * 5. If GetBindingName returns null, constructs a temporary CGuiString("***ERROR***") (0x006534b0, destroyed via 0x005a1a50 under SEH state 0) and calls pItem->m_label.SetText (0x00529280) before continuing the loop.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /EHsc) allocates a 0xc-byte local frame for the temporary CGuiString("***ERROR***"), reuses the first stack parameter slot (pItem at [esp+0x24]/[esp+0x2c]) to hold the GetSelectedItem() pointer across the loop, and caches &m_keyConfig in ebx while keeping the 0..7 loop counter in ebp.
 */

#include "je_common.h"

extern "C" int __cdecl CompareBindingName(const char* a, const char* b);

class CGuiString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    CGuiString(const char* szText);
    ~CGuiString();
};

class CGuiTextLabel {
public:
    void SetText(const CGuiString* psText);
    void SetStrRef(int32_t nStrRef);
};

class CGuiListItem {
public:
    unsigned char m_pad00[0x28c];
    CGuiTextLabel m_label; // +0x28c
};

class CGuiListBox {
public:
    uint32_t m_nData;
    CGuiListItem* GetSelectedItem();
};

class CKeyBindingConfig {
public:
    uint32_t m_nData;
    const char* GetBindingName(int32_t nSlot);
    int32_t GetBindingStrRef(const char* szName);
};

class CGuiOptionsControls {
public:
    unsigned char m_pad00[0x620];
    CGuiListBox m_listBox;          // +0x620
    unsigned char m_pad624[0x51a];
    int16_t m_nSelectedRow;         // +0xb3e
    unsigned char m_padb40[0x2240];
    CKeyBindingConfig m_keyConfig;  // +0x2d80
    unsigned char m_pad2d84[0x2d0];
    int32_t m_aBindingIndices[4];   // +0x3054
    unsigned char m_pad3064[0x2fd4];
    int32_t m_nActiveTab;           // +0x6038

    void CyclePreviousBinding(CGuiListItem* pItem, int32_t nDirection);
};

void CGuiOptionsControls::CyclePreviousBinding(CGuiListItem* pItem, int32_t nDirection) {
    if ((nDirection != -1 && nDirection != 1) || m_nActiveTab != 7) {
        return;
    }

    int32_t nSlot = m_nSelectedRow;
    pItem = m_listBox.GetSelectedItem();
    if (nSlot < 0 || nSlot > 3) {
        return;
    }

    for (int32_t i = 0; i < 8; ++i) {
        m_aBindingIndices[nSlot] -= 4;
        if (m_aBindingIndices[nSlot] < 0) {
            m_aBindingIndices[nSlot] = 28;
        }

        if (m_keyConfig.GetBindingName(nSlot) != 0) {
            if (CompareBindingName(m_keyConfig.GetBindingName(nSlot), "-") != 0) {
                int32_t nStrRef = m_keyConfig.GetBindingStrRef(m_keyConfig.GetBindingName(nSlot));
                pItem->m_label.SetStrRef(nStrRef);
                return;
            }
        } else {
            CGuiString sError("***ERROR***");
            pItem->m_label.SetText(&sError);
        }
    }
}
