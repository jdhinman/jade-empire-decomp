// Function: je_crt_00577b60
// Address:  0x00577b60 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:09:59.445Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577b60
/*
 * Notes:
 * CGuiQuickBarPanel::RefreshSlotIcons() is a UI update method in Engine_Runtime_CRT.cpp that refreshes the icon textures and dirty flags for all 10 quick-bar slot widgets on the panel from an attached slot data provider.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CGuiQuickBarPanel instance.
 *   - +0x2BB0: CGuiQuickSlot m_aSlots[10], an array of ten 0x1F0-byte slot control structures (spanning +0x2BB0 through +0x3F0F).
 *     - Each CGuiQuickSlot holds a bitfield m_nFlags at +0x00 and an embedded CGuiIconWidget m_Icon subobject at +0xB8.
 *   - +0x4F84: CQuickSlotProvider* m_pSlotProvider, providing the texture resource name string for each slot index 0..9.
 * 
 * Algorithm & Side Effects:
 * Iterates over slot indices i = 0 through 9:
 * 1. Queries m_pSlotProvider->GetSlotIconName(i), which returns a C-string resource name (or empty string if out of range).
 * 2. Constructs a stack-local 16-byte CResRef from that C-string via CResRef::CResRef(const char*).
 * 3. Calls m_aSlots[i].m_Icon.SetTexture(resIcon, 0) to apply the icon texture without forcing a reload when unchanged.
 * 4. Sets bit 1 (0x2) in m_aSlots[i].m_nFlags to mark the slot control dirty/updated.
 * 
 * Edge Cases & Codegen:
 * Assumes m_pSlotProvider is non-null. Under MSVC 7.1 /O2 /Oy /GS, the 16-byte CResRef local uses 4-byte word storage (avoiding a /GS char-array stack cookie) in a 0x10-byte stack frame; this is cached in ebx, the loop index i in edi, and a strength-reduced slot pointer in esi advanced by 0x1F0 per iteration.
 */

struct CResRef {
    unsigned int m_aData[4];

    CResRef(const char* pName);
};

class CGuiIconWidget {
public:
    void SetTexture(const CResRef& resRef, int bForce);
};

struct CGuiQuickSlot {
    unsigned int m_nFlags;
    unsigned char m_pad04[0xB4];
    CGuiIconWidget m_Icon;
    unsigned char m_padB9[0x137];
};

class CQuickSlotProvider {
public:
    const char* GetSlotIconName(int nSlot) const;
};

class CGuiQuickBarPanel {
public:
    unsigned char m_pad00[0x2BB0];
    CGuiQuickSlot m_aSlots[10];
    unsigned char m_pad3F10[0x1074];
    CQuickSlotProvider* m_pSlotProvider;

    void RefreshSlotIcons();
};

void CGuiQuickBarPanel::RefreshSlotIcons()
{
    for (int i = 0; i < 10; ++i) {
        CResRef resIcon(m_pSlotProvider->GetSlotIconName(i));
        m_aSlots[i].m_Icon.SetTexture(resIcon, 0);
        m_aSlots[i].m_nFlags |= 2;
    }
}
