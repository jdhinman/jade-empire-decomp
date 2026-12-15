// Function: je_crt_0055bb50
// Address:  0x0055bb50 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:17:13.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bb50
/*
 * Notes:
 * Subsystem: UI list/panel controller / Engine runtime (Engine_Runtime_CRT.cpp).
 * 
 * Role: CListPanel::GetSelectedEntryFlag queries the panel's active list view via a virtual accessor, validates the backing entry container and current selection index, and returns an 8-bit flag byte from the currently selected entry (zero-extended to int), or 0 if any pointer is null or the selection index is out of range.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CListPanel* instance (0 stack arguments, plain ret).
 * - Vtable slot 31 (+0x7c): virtual CActiveListView* GetActiveList().
 * - CActiveListView+0x74: CEntryContainer* m_pContainer.
 * - CEntryContainer+0x04: uint32_t m_nEntryCount (unsigned upper bound).
 * - CEntryContainer+0x08: CListEntry* m_pEntries (array of 0x84-byte / 132-byte entries).
 * - CEntryContainer+0x38: uint32_t m_nSelectedIndex (unsigned current index).
 * - CListEntry+0x78: unsigned char m_nFlag (flag byte within each 132-byte entry).
 * 
 * Algorithm & Side Effects:
 * 1. Calls virtual GetActiveList() (+0x7c); if NULL, returns 0.
 * 2. Calls virtual GetActiveList() (+0x7c) a second time and reads m_pContainer (+0x74); if NULL, returns 0.
 * 3. Reads m_pEntries (+0x08) and checks non-null; then checks m_nSelectedIndex (+0x38) < m_nEntryCount (+0x04) using unsigned comparison (jae).
 * 4. Computes entry offset m_nSelectedIndex * 0x84 and returns zero-extended m_pEntries[m_nSelectedIndex].m_nFlag (+0x78). Read-only with no side effects beyond the virtual GetActiveList() calls.
 * 
 * Edge Cases & Codegen:
 * Unsigned bounds check guards against both negative-as-unsigned indices and indices >= m_nEntryCount. MSVC 7.1 (/O2 /Oy) optimizes multiplication by 0x84 (132 = 33 * 4) into shl eax, 5; add eax, ecx; [edx+eax*4+0x78] with movzx eax, byte ptr, and shares a single xor eax, eax; pop esi; ret failure tail across all four guard branches.
 */

#include "je_common.h"

struct CListEntry {
    unsigned char m_pad0[0x78];
    unsigned char m_nFlag;
    unsigned char m_pad79[0x0b];
};

struct CEntryContainer {
    unsigned char m_pad0[0x04];
    uint32_t m_nEntryCount;
    CListEntry* m_pEntries;
    unsigned char m_pad0c[0x2c];
    uint32_t m_nSelectedIndex;
};

struct CActiveListView {
    unsigned char m_pad0[0x74];
    CEntryContainer* m_pContainer;
};

struct CListPanel {
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual CActiveListView* GetActiveList();

    int GetSelectedEntryFlag();
};

int CListPanel::GetSelectedEntryFlag() {
    if (GetActiveList() != 0) {
        CEntryContainer* pContainer = GetActiveList()->m_pContainer;
        if (pContainer != 0 && pContainer->m_pEntries != 0 && pContainer->m_nSelectedIndex < pContainer->m_nEntryCount) {
            return pContainer->m_pEntries[pContainer->m_nSelectedIndex].m_nFlag;
        }
    }
    return 0;
}
