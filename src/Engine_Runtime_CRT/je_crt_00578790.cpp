// Function: je_crt_00578790
// Address:  0x00578790 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:49:49.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578790
/*
 * Notes:
 * CGuiPanelManager::OnUpdateTrigger (Engine_Runtime_CRT.cpp, VA 0x00578790, 76 bytes) handles a positive update trigger by conditionally exchanging a 32-bit priority/slot field between the currently active panel node and the embedded default panel node, refreshing the layout if swapped, and then forwarding the configured target identifier to the owning panel controller. This __thiscall method takes two stack arguments (int32_t nUnused at [esp+0x4], int32_t nTriggerCount at [esp+0x8], cleaned via ret 0x8) and exits immediately without side effects when nTriggerCount <= 0.
 * 
 * Struct layout and offsets:
 * - CGuiPanelManager (+0x28): CGuiPanelController* m_pController.
 * - CGuiPanelManager (+0x2C): CGuiPanelNode* m_pActiveNode.
 * - CGuiPanelManager (+0x232C): CGuiPanelNode m_defaultNode (embedded node instance).
 * - CGuiPanelManager (+0x4F8C): int32_t m_bSwapEnabled (boolean flag guarding the priority swap).
 * - CGuiPanelManager (+0x4F94): int32_t m_nTargetId (passed to CGuiPanelController::SetActiveTarget at VA 0x0051da10).
 * - CGuiPanelNode (+0x4C): int32_t m_nPriority (swapped between m_pActiveNode and &m_defaultNode).
 * 
 * Algorithm & invariants:
 * When nTriggerCount > 0 and m_bSwapEnabled is non-zero, the method compares m_pActiveNode against &m_defaultNode. If they differ, it loads both nodes' +0x4C fields and, if unequal, swaps them in place and invokes CGuiPanelManager::RefreshLayout (VA 0x005784b0). Regardless of whether the swap occurred, it then calls m_pController->SetActiveTarget(m_nTargetId).
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) hoists the nTriggerCount <= 0 check before pushing ESI, defers pushing EDI until inside the pActive != pDefault branch (shrink-wrapping EDI save/restore around the swap), and uses EDX/EDI to swap the +0x4C fields directly in registers without stack spills.
 */

#include "je_common.h"

struct CGuiPanelNode {
    uint8_t m_pad00[0x4C];
    int32_t m_nPriority;
    uint8_t m_pad50[0x10];
};

class CGuiPanelController {
public:
    void SetActiveTarget(int32_t nTargetId);
};

class CGuiPanelManager {
public:
    uint8_t m_pad00[0x28];
    CGuiPanelController* m_pController;
    CGuiPanelNode* m_pActiveNode;
    uint8_t m_pad30[0x22FC];
    CGuiPanelNode m_defaultNode;
    uint8_t m_pad238C[0x2C00];
    int32_t m_bSwapEnabled;
    uint8_t m_pad4F90[0x04];
    int32_t m_nTargetId;

    void RefreshLayout();
    void OnUpdateTrigger(int32_t nUnused, int32_t nTriggerCount);
};

void CGuiPanelManager::OnUpdateTrigger(int32_t nUnused, int32_t nTriggerCount) {
    if (nTriggerCount > 0) {
        if (m_bSwapEnabled) {
            CGuiPanelNode* pActive = m_pActiveNode;
            CGuiPanelNode* pDefault = &m_defaultNode;
            if (pActive != pDefault) {
                int32_t nDefaultPriority = pDefault->m_nPriority;
                int32_t nActivePriority = pActive->m_nPriority;
                if (nActivePriority != nDefaultPriority) {
                    pActive->m_nPriority = nDefaultPriority;
                    pDefault->m_nPriority = nActivePriority;
                    RefreshLayout();
                }
            }
        }
        m_pController->SetActiveTarget(m_nTargetId);
    }
}
