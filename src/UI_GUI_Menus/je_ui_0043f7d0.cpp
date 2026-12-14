// Function: je_ui_0043f7d0
// Address:  0x0043f7d0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:07:16.157Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f7d0
/*
 * Notes:
 * Subsystem & Role:
 * CGuiHudManager::SetSlotStateValue() is an indexed slot-field setter in UI_GUI_Menus.cpp. It guards against the 0xff sentinel (invalid slot index) and writes a 32-bit state value into the corresponding 140-byte HUD slot entry inside the manager's embedded slot table.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 2 stack arguments nSlotIndex at [esp+0x4] and nValue at [esp+0x8], callee cleans 8 bytes via ret 0x8, void return).
 * - CGuiHudManager layout:
 *   - +0xa8c: embedded array CGuiHudSlot m_aSlots[] (or field offset sum = +0xa8c), with element stride 0x8c (140 bytes).
 * - CGuiHudSlot layout:
 *   - sizeof(CGuiHudSlot) == 0x8c (140 bytes); m_nStateValue written at element base + 0x00 (total offset this + 0xa8c + nSlotIndex * 0x8c).
 * 
 * Algorithm & Side Effects:
 * Checks whether nSlotIndex != 0xff (255, the standard Aurora invalid-index sentinel). If valid, writes nValue into m_aSlots[nSlotIndex].m_nStateValue; if nSlotIndex == 0xff, does nothing. Performs no additional upper-bound check beyond the 0xff sentinel.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) strength-reduces multiplication by 140 (0x8c = 7 * 5 * 4) into lea eax, [edx*8+0]; sub eax, edx (7*i); lea eax, [eax+eax*4] (35*i); followed by scaled indexing mov [ecx+eax*4+0xa8c], edx (140*i + 0xa8c), reloading nValue into EDX right before the final lea/mov pair.
 */

struct CGuiHudSlot {
    int m_nStateValue;
    unsigned char m_pad04[0x88];
};

class CGuiHudManager {
public:
    void SetSlotStateValue(int nSlotIndex, int nValue);

    unsigned char m_pad00[0xa8c];
    CGuiHudSlot m_aSlots[16];
};

void CGuiHudManager::SetSlotStateValue(int nSlotIndex, int nValue) {
    if (nSlotIndex != 0xff) {
        m_aSlots[nSlotIndex].m_nStateValue = nValue;
    }
}
