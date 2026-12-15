// Function: je_ui_004364b0
// Address:  0x004364b0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:55:54.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004364b0
/*
 * Notes:
 * CGuiSlotRingMenu::UpdateSlotHighlights (UI_GUI_Menus.cpp, __thiscall, ECX=this, 0 stack args, void) propagates highlight flags across a 10-entry circular menu slot array.
 * 
 * Layout & Fields:
 * - this+0x000..0x27F: CGuiMenuSlot m_aSlots[10], stride 0x40 (64 bytes).
 *   - +0x00 (int32_t m_nObjectId): slot entry ID; -1 denotes an empty/invalid slot.
 *   - +0x24 (int32_t m_bIsActive): non-zero when the slot is active or starts an active run.
 *   - +0x38 (int32_t m_bIsLinked): non-zero when the slot continues an active run while depth > 0.
 *   - +0x3C (int32_t m_bHighlight): output flag set to 1 for valid slots (m_nObjectId != -1) covered by an active run.
 * - this+0x2C4 (int32_t m_nCurrentSlot): anchor slot index in [0, 9].
 * 
 * Algorithm & Edge Cases:
 * Starting at WrapSlotIndex(m_nCurrentSlot + 1) and advancing modulo 10 until returning to m_nCurrentSlot, an active-run depth counter starts at 1 if m_aSlots[m_nCurrentSlot].m_bIsActive != 0 (else 0). While depth > 0, active or linked slots are highlighted (if valid) and other slots decrement depth. While depth <= 0, an active slot increments depth and highlights itself (if valid).
 * 
 * Codegen Notes:
 * Inlining WrapSlotIndex(int32_t) with an in-place if/else-if clamp (< 0 -> 9, >= 10 -> 0) returning by value preserves the return-value temporary in MSVC 7.1 (/O2), matching the exact register allocation (ESI=slot, EDI=depth, EBX=1) and delayed callee-saved pushes after the initial wrap.
 */

#include "je_common.h"

struct CGuiMenuSlot
{
    int32_t m_nObjectId;      // 0x00
    uint8_t m_pad04[0x20];    // 0x04
    int32_t m_bIsActive;      // 0x24
    uint8_t m_pad28[0x10];    // 0x28
    int32_t m_bIsLinked;      // 0x38
    int32_t m_bHighlight;     // 0x3C
};

class CGuiSlotRingMenu
{
public:
    CGuiMenuSlot m_aSlots[10];   // 0x000 .. 0x27F
    uint8_t      m_pad280[0x44]; // 0x280 .. 0x2C3
    int32_t      m_nCurrentSlot; // 0x2C4

    int32_t WrapSlotIndex(int32_t nIndex)
    {
        if (nIndex < 0)
        {
            nIndex = 9;
        }
        else if (nIndex >= 10)
        {
            nIndex = 0;
        }
        return nIndex;
    }

    void UpdateSlotHighlights();
};

void CGuiSlotRingMenu::UpdateSlotHighlights()
{
    int32_t nSlot = WrapSlotIndex(m_nCurrentSlot + 1);
    int32_t nDepth = 0;
    if (m_aSlots[m_nCurrentSlot].m_bIsActive != 0)
    {
        nDepth = 1;
    }

    while (nSlot != m_nCurrentSlot)
    {
        if (nDepth > 0)
        {
            if (m_aSlots[nSlot].m_bIsActive != 0 || m_aSlots[nSlot].m_bIsLinked != 0)
            {
                if (m_aSlots[nSlot].m_nObjectId != -1)
                {
                    m_aSlots[nSlot].m_bHighlight = 1;
                }
            }
            else
            {
                nDepth--;
            }
        }
        else if (m_aSlots[nSlot].m_bIsActive != 0)
        {
            nDepth++;
            if (m_aSlots[nSlot].m_nObjectId != -1)
            {
                m_aSlots[nSlot].m_bHighlight = 1;
            }
        }

        nSlot = WrapSlotIndex(nSlot + 1);
    }
}
