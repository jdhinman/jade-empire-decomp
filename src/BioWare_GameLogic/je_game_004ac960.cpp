// Function: je_game_004ac960
// Address:  0x004ac960 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:15:00.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ac960
/*
 * Notes:
 * Function: CEquipSlotContainer::CountSlotsWithCategory(int nCategory)
 * Subsystem: Gameplay / Equipment & Style Slot Container
 * 
 * Role: Counts how many of the 12 fixed pointer slots in a CEquipSlotContainer (+0x08 through +0x34) are non-NULL and point to a CEquippedNode whose m_nCategory (+0x08) equals nCategory.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CEquipSlotContainer:
 *   - +0x08..+0x37: CEquippedNode* m_apSlots[12] (twelve consecutive 4-byte slot pointers).
 * - CEquippedNode:
 *   - +0x08: int m_nCategory.
 * - nCategory (int): Category identifier to count across all 12 slots.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nCount = 0.
 * 2. Tests each of the 12 slots explicitly in order (0..11): if non-NULL and slot->m_nCategory == nCategory, increments nCount.
 * 3. Returns nCount (0..12) with no mutations or function calls.
 * 
 * Compiler Notes:
 * MSVC 7.1 /O2 partially unrolls a 12-iteration for loop into a 2x6 loop, whereas the original source checks the 12 slots sequentially (explicit slot checks or named slot pointers), yielding straight-line code under /G7 with nCategory in esi and mov eax, 1 / add eax, 1 increments.
 */

struct CEquippedNode {
    unsigned char m_pad00[0x8];
    int m_nCategory;
};

class CEquipSlotContainer {
public:
    unsigned char m_pad00[0x8];
    CEquippedNode* m_apSlots[12];

    int CountSlotsWithCategory(int nCategory);
};

int CEquipSlotContainer::CountSlotsWithCategory(int nCategory) {
    int nCount = 0;
    if (m_apSlots[0] && m_apSlots[0]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[1] && m_apSlots[1]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[2] && m_apSlots[2]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[3] && m_apSlots[3]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[4] && m_apSlots[4]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[5] && m_apSlots[5]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[6] && m_apSlots[6]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[7] && m_apSlots[7]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[8] && m_apSlots[8]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[9] && m_apSlots[9]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[10] && m_apSlots[10]->m_nCategory == nCategory) nCount++;
    if (m_apSlots[11] && m_apSlots[11]->m_nCategory == nCategory) nCount++;
    return nCount;
}
