// Function: je_ui_005450c0
// Address:  0x005450c0 (177 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:06:08.026Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005450c0
/*
 * Notes:
 * CGuiQuickSlotMenu::HandleSlotConfirm (0x005450c0, UI_GUI_Menus.cpp) handles confirmation events in the combat style / quick-slot assignment UI screen, committing a pending style reassignment to the active slot array and triggering UI audio feedback.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CGuiQuickSlotMenu* (ECX); takes two stack parameters (ret 0x8): nEventType (unused int) and pControlTag (void* compared against sentinel (void*)1 or the address of global tag g_ConfirmActionTag at 0x0075b528).
 * 
 * Struct Offsets and Algorithm:
 * 1. Guards the entire handler on pControlTag == (void*)1 || pControlTag == &g_ConfirmActionTag.
 * 2. If both m_nPendingSlotIndex (+0x6020) and m_nPendingStyleId (+0x6024) are valid (!= -1), clears the old slot entry in m_aSlotAssignments[m_nPendingSlotIndex] (int32_t array starting at +0x3054) to -1.
 * 3. Sign-extends m_nActiveSlotIndex (int16_t at +0x5f2); indices >= 6 are shifted by +4 to skip the reserved slot gap, and m_nPendingStyleId is stored at m_aSlotAssignments[nTargetSlot].
 * 4. In a nested check of the same pControlTag predicate, resets m_nPendingSlotIndex and m_nPendingStyleId to -1, calls CAudioManager::PlayUISound(7) (0x005613a0) and TriggerUIEffect(0x6b, 0) (0x005653b0) via g_pAppManager->m_pAudioManager (+0xb4), and sets m_nMenuMode (+0x6038) to 6.
 * 5. Sets m_nMenuMode (+0x6038) to 5 and invokes RefreshSlotDisplay (0x005436c0) to redraw the UI.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) caches -1 in EDX using or edx, -1, shrink-wraps push/pop edi around the target slot write, and preserves the redundant inner pControlTag check and sequential stores to +0x6038.
 */

#include "je_common.h"

class CAudioManager {
public:
    void PlayUISound(int nSoundId);
    void TriggerUIEffect(int nEffectId, int nParam);
};

class CAppManager {
public:
    unsigned char m_pad000[0xb4];
    CAudioManager* m_pAudioManager;
};

extern CAppManager* g_pAppManager;
extern uint32_t g_ConfirmActionTag;

class CGuiQuickSlotMenu {
public:
    unsigned char m_pad000[0x5f2];
    int16_t m_nActiveSlotIndex;
    unsigned char m_pad5f4[0x2a60];
    int32_t m_aSlotAssignments[0xbf3];
    int32_t m_nPendingSlotIndex;
    int32_t m_nPendingStyleId;
    unsigned char m_pad6028[0x10];
    int32_t m_nMenuMode;

    void RefreshSlotDisplay();
    void HandleSlotConfirm(int nEventType, void* pControlTag);
};

void CGuiQuickSlotMenu::HandleSlotConfirm(int nEventType, void* pControlTag) {
    if (pControlTag == (void*)1 || pControlTag == &g_ConfirmActionTag) {
        if (m_nPendingSlotIndex != -1 && m_nPendingStyleId != -1) {
            m_aSlotAssignments[m_nPendingSlotIndex] = -1;
            int nTargetSlot = m_nActiveSlotIndex;
            if (nTargetSlot >= 6) {
                nTargetSlot += 4;
            }
            m_aSlotAssignments[nTargetSlot] = m_nPendingStyleId;
        }
        if (pControlTag == (void*)1 || pControlTag == &g_ConfirmActionTag) {
            m_nPendingSlotIndex = -1;
            m_nPendingStyleId = -1;
            g_pAppManager->m_pAudioManager->PlayUISound(7);
            g_pAppManager->m_pAudioManager->TriggerUIEffect(0x6b, 0);
            m_nMenuMode = 6;
        }
        m_nMenuMode = 5;
        RefreshSlotDisplay();
    }
}
