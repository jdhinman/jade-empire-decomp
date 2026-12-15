// Function: je_crt_005416f0
// Address:  0x005416f0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:49:29.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005416f0
/*
 * Notes:
 * Role and Subsystem:
 * CGuiSlotPanel::OnSlotSelected (Engine_Runtime_CRT.cpp, VA 0x005416f0, called by je_crt_00541a60) handles selecting a slot index on a UI/panel controller: optionally sets a panel dirty/state flag, updates the slot selection via SelectSlot (0x00540ef0), and—when the index is non-negative and an active creature exists—reads the corresponding slot value from the active creature and applies it via ApplySlotValue (0x00540f70).
 * 
 * Parameters and Key Layout:
 * - this (ECX): CGuiSlotPanel* instance.
 *   - +0x504: unsigned int m_nPanelFlags (bit 1 / 0x2 set when g_bUpdateFlagsEnabled is non-zero).
 * - nSlotIndex ([esp+4], int, callee-cleaned via ret 4): signed slot index; negative values skip the active-creature lookup.
 * - Global g_bUpdateFlagsEnabled (0x0076cbe8): 32-bit flag controlling whether bit 0x2 is ORed into m_nPanelFlags.
 * - Global g_pAppManager (0x0076c924): application manager singleton pointer.
 *   - +0xa0: CWorldManager* m_pWorldManager (invokes GetActiveCreature at 0x00424700).
 * - CCreatureState (returned by 0x00424700):
 *   - +0x810: int m_anSlotValues[] (32-bit array indexed by nSlotIndex).
 * 
 * Algorithm and Side Effects:
 * 1. Tests g_bUpdateFlagsEnabled; if non-zero, sets bit 0x2 in m_nPanelFlags (+0x504).
 * 2. Calls this->SelectSlot(nSlotIndex) (0x00540ef0).
 * 3. If nSlotIndex >= 0, queries g_pAppManager->m_pWorldManager->GetActiveCreature() (0x00424700).
 * 4. If the returned creature pointer is non-NULL, loads pCreature->m_anSlotValues[nSlotIndex] (offset +0x810 + nSlotIndex * 4) and passes it to this->ApplySlotValue (0x00540f70).
 * 
 * Edge Cases and Invariants:
 * Negative nSlotIndex values still invoke SelectSlot (allowing deselection) while bypassing both GetActiveCreature and ApplySlotValue. A NULL active creature safely skips ApplySlotValue without dereferencing.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy): saves ESI (this) and EDI (nSlotIndex), schedules the global flag comparison before push esi/push edi so flags remain live across the pushes and mov esi, ecx, and uses scaled SIB addressing [eax+edi*4+0x810] for the creature slot array lookup.
 */

#include "je_common.h"

struct CCreatureState {
    unsigned char m_pad00[0x810];
    int m_anSlotValues[16];
};

class CWorldManager {
public:
    CCreatureState* GetActiveCreature();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorldManager;
};

extern CAppManager* g_pAppManager;
extern int g_bUpdateFlagsEnabled;

class CGuiSlotPanel {
public:
    unsigned char m_pad00[0x504];
    unsigned int m_nPanelFlags;

    void SelectSlot(int nSlotIndex);
    void ApplySlotValue(int nValue);
    void OnSlotSelected(int nSlotIndex);
};

void CGuiSlotPanel::OnSlotSelected(int nSlotIndex) {
    if (g_bUpdateFlagsEnabled) {
        m_nPanelFlags |= 2;
    }
    SelectSlot(nSlotIndex);
    if (nSlotIndex >= 0) {
        CCreatureState* pCreature = g_pAppManager->m_pWorldManager->GetActiveCreature();
        if (pCreature != 0) {
            ApplySlotValue(pCreature->m_anSlotValues[nSlotIndex]);
        }
    }
}
