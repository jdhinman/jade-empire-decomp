// Function: je_ui_00535550
// Address:  0x00535550 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:09:50.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00535550
/*
 * Notes:
 * Subsystem & Role:
 * Amulet / Technique Gem UI panel selection handler CPanelAmulet2::OnSlotSelected in UI_GUI_Menus.cpp (.\cpanelamulet2.cpp). Handles click/selection events on amulet gem slots: delegates repeat clicks on the already-selected slot to double-click activation, otherwise updates the active selection, refreshes the gem description text, and toggles the action button label between Equip and Unequip string refs.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelAmulet2* containing:
 *   - +0x1CA4: CUIButton m_btnAction (action button updated via SetStringRef at 0x005292F0).
 *   - +0x322C: CUIGemSlot* m_pSelectedSlot (currently highlighted amulet gem slot).
 * - pSlot ([esp+0x0C] after saves): CUIGemSlot* with int m_nSlotIndex at +0x4C (> 0 indicates an equipped amulet slot).
 * - nEventType ([esp+0x0C] at entry): int UI event code filtered for value 1 or the global alternate event tag and <= 2.
 * - CGemItem::m_nGemId (+0x10): int gem identifier passed to UpdateGemDescription (0x00534DB0).
 * 
 * Algorithm & Side Effects:
 * 1. Ignores events unless (nEventType == 1 || nEventType == (int)&g_nAlternateEventTag) && nEventType <= 2.
 * 2. If m_pSelectedSlot is non-null and equals pSlot, forwards to OnSlotDoubleClicked(pSlot, nEventType) and returns.
 * 3. Stores m_pSelectedSlot = pSlot, looks up CGemItem* pGem = FindGemForSlot(pSlot, 0), asserts at .\cpanelamulet2.cpp line 1106 (0x452) if NULL, and calls UpdateGemDescription(pGem->m_nGemId).
 * 4. Computes nEquipped = (pSlot->m_nSlotIndex > 0) ? (pSlot->m_nSlotIndex - 1) : -1, and sets m_btnAction's localized string reference to 0x1F880 (equipped) or 0x12ED8 (unequipped).
 * 
 * Compiler Codegen Notes:
 * The two nested ternary expressions reproduce the exact branchless setl/sub/and/add string-ref computation (0x12ED8 + 0xC9A8 = 0x1F880) across all 61 instructions.
 */

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern int g_nAlternateEventTag;

struct CUIGemSlot {
    unsigned char m_pad00[0x4c];
    int m_nSlotIndex;
};

struct CGemItem {
    unsigned char m_pad00[0x10];
    int m_nGemId;
};

class CUIButton {
public:
    void SetStringRef(int nStrRef);
};

class CPanelAmulet2 {
public:
    unsigned char m_pad00[0x1ca4];
    CUIButton m_btnAction;
    unsigned char m_pad1ca5[0x1587];
    CUIGemSlot* m_pSelectedSlot;

    void OnSlotDoubleClicked(CUIGemSlot* pSlot, int nEventType);
    CGemItem* FindGemForSlot(CUIGemSlot* pSlot, int nFlags);
    void UpdateGemDescription(int nGemId);
    void OnSlotSelected(CUIGemSlot* pSlot, int nEventType);
};

void CPanelAmulet2::OnSlotSelected(CUIGemSlot* pSlot, int nEventType) {
    if ((nEventType == 1 || nEventType == (int)&g_nAlternateEventTag) && nEventType <= 2) {
        if (m_pSelectedSlot != 0 && m_pSelectedSlot == pSlot) {
            OnSlotDoubleClicked(pSlot, nEventType);
            return;
        }

        m_pSelectedSlot = pSlot;
        CGemItem* pGem = FindGemForSlot(pSlot, 0);
        if (!pGem) {
            g_pExoBase->m_pDebug->WriteAssert(0x452, ".\\cpanelamulet2.cpp", 0);
        }
        UpdateGemDescription(pGem->m_nGemId);

        int nEquipped = (pSlot->m_nSlotIndex > 0) ? (pSlot->m_nSlotIndex - 1) : -1;
        m_btnAction.SetStringRef(nEquipped >= 0 ? 0x1f880 : 0x12ed8);
    }
}
