// Function: je_ui_0056faa0
// Address:  0x0056faa0 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:26:41.841Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056faa0
/*
 * Notes:
 * CGuiFilterMenu::CycleFilterMode (0x0056faa0, 330 bytes symbol span / 54 instructions) cycles a four-state GUI menu option/filter selector by a signed delta, updates the primary option label text, and refreshes the context description label when control 0xAB holds focus.
 * 
 * Parameters:
 * - this (CGuiFilterMenu*, ecx): Menu screen object containing m_itemList (+0x143C), m_descLabel (+0x1B40), m_nFilterMode (+0x1DB4, int32_t in [0, 3]), and m_filterLabel (+0x1F20).
 * - nDelta (int32_t): Signed step delta added to m_nFilterMode (e.g., +1 or -1).
 * 
 * Algorithm & Side Effects:
 * 1. Computes nMode = (m_nFilterMode + nDelta) % 4 and wraps negative values into [0, 3] via while (nMode < 0) nMode += 4.
 * 2. Maps nMode via a 4-entry switch (0..3) to a pair of TLK StrRef IDs (nLabelStrRef, nDescStrRef):
 *    - case 0: (0x12ED9, 0x1F884)
 *    - case 1: (0x1F881, 0x1F885)
 *    - case 2: (0x1F882, 0x1F886)
 *    - case 3: (0x1F883, 0x1F887)
 * 3. Calls m_filterLabel.SetStrRef(nLabelStrRef) [0x005292f0] and persists m_nFilterMode = nMode.
 * 4. Queries m_itemList.GetSelectedEntry() [0x00521c00]; if non-null, calls its virtual GetFocusedControl() at vtable +0x44. If the focused control is non-null and has m_nControlId (+0x1C4) == 0xAB, calls m_descLabel.SetStrRef(nDescStrRef).
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 lowers signed `% 4` to `and esi, 0x80000003` with negative fixup (`dec; or -4; inc`), strength-reduces `while (nMode < 0) nMode += 4` to closed-form `or eax,-1; sub eax,esi; shr eax,2; lea esi,[esi+eax*4+4]`, and emits a dense 4-entry jump table at 0x0056fb54.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CGuiTextLabel {
public:
    uint8_t m_pad00[0x10];

    void SetStrRef(uint32_t nStrRef);
};

struct CGuiControl {
    uint8_t m_pad00[0x1C4];
    int32_t m_nControlId;
};

class CGuiPanel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual CGuiControl* GetFocusedControl();
};

class CGuiListBox {
public:
    uint8_t m_pad00[0x10];

    CGuiPanel* GetSelectedEntry();
};

class CGuiFilterMenu {
public:
    uint8_t m_pad0000[0x143C];
    CGuiListBox m_itemList;
    uint8_t m_pad144C[0x6F4];
    CGuiTextLabel m_descLabel;
    uint8_t m_pad1B50[0x264];
    int32_t m_nFilterMode;
    uint8_t m_pad1DB8[0x168];
    CGuiTextLabel m_filterLabel;

    void CycleFilterMode(int32_t nDelta);
};

void CGuiFilterMenu::CycleFilterMode(int32_t nDelta) {
    int32_t nMode = (m_nFilterMode + nDelta) % 4;
    while (nMode < 0) {
        nMode += 4;
    }

    uint32_t nLabelStrRef = 0;
    uint32_t nDescStrRef = 0;

    switch (nMode) {
        case 0:
            nLabelStrRef = 0x12ED9;
            nDescStrRef = 0x1F884;
            break;
        case 1:
            nLabelStrRef = 0x1F881;
            nDescStrRef = 0x1F885;
            break;
        case 2:
            nLabelStrRef = 0x1F882;
            nDescStrRef = 0x1F886;
            break;
        case 3:
            nLabelStrRef = 0x1F883;
            nDescStrRef = 0x1F887;
            break;
    }

    m_filterLabel.SetStrRef(nLabelStrRef);
    m_nFilterMode = nMode;

    CGuiPanel* pPanel = m_itemList.GetSelectedEntry();
    if (pPanel) {
        CGuiControl* pFocused = pPanel->GetFocusedControl();
        if (pFocused && pFocused->m_nControlId == 0xAB) {
            m_descLabel.SetStrRef(nDescStrRef);
        }
    }
}
