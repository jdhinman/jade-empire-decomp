// Function: je_crt_00533300
// Address:  0x00533300 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:27:52.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00533300
/*
 * Notes:
 * CGuiTravelPanel::OnButtonEvent (VA 0x00533300, 273 bytes) handles button confirmation events on the area-travel GUI panel (__thiscall, `ret 0x8`), closing active travel overlays and either opening the party-selection screen (when more than 3 companions are available) or launching the area transition directly.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CGuiTravelPanel*`:
 *   - `+0x2c4`: embedded `m_ConfirmButton` control (matched by pointer address against `pControl`)
 *   - `+0x860`: `Vector3 m_vTargetPos` (destination world position)
 *   - `+0x86c`: `Vector3 m_vTargetDir` (destination facing vector)
 *   - `+0x878`: `int32_t m_nTransitionId` (target area/waypoint transition ID)
 *   - `+0x880`: `int32_t m_bTriggerTransition` (non-zero when confirming initiates travel)
 * - `pControl` (`[esp+0x4]`): originating GUI control pointer.
 * - `nEventId` (`[esp+0x8]`): GUI event code (events `-1` and `0` are filtered out via `nEventId >= -1 && nEventId <= 1 && nEventId <= 0`).
 * - `g_pAppManager` (0x0076c924): `+0xa0` `CClientExoApp*`, `+0xb4` `CGuiManager*`.
 * 
 * Algorithm & Side Effects:
 * 1. Ignores events with `nEventId` in `{-1, 0}` and returns if `pControl != &m_ConfirmButton`.
 * 2. Closes GUI panels `7` and `0x55` via `CGuiManager::ClosePanel` (0x005613a0).
 * 3. If `m_bTriggerTransition != 0`, queries `GetPartyManager()->GetAvailablePartyMembers(aPartyMembers)` (0x00424700, 0x004eccb0) into a 40-byte stack array (`uint32_t aPartyMembers[10]`).
 * 4. If more than 3 party members are available, opens panel `0x57` (`OpenPanel` 0x005653b0), retrieves it (`GetPanel` 0x0055d9f0), and calls `ConfigureTransition` (0x00592a90); otherwise invokes `StartAreaTransition` (0x00429de0) with `aPartyMembers[0..2]`.
 * 
 * Compiler Codegen Notes:
 * - Caching `GetPanel(0x57)` in local `pPanel` before `ConfigureTransition` and using inline `CAppManager::GetClientExoApp()` / `GetGuiManager()` getters aligns the `eax/ecx/edx` scratch phase across all 76 instructions.
 */

#include "je_common.h"

struct CGuiPartySelectPanel {
    void ConfigureTransition(int32_t nTransitionId, Vector3* pPos, Vector3* pDir, int32_t nArg4, int32_t nArg5, int32_t nArg6);
};

struct CGuiManager {
    void ClosePanel(int32_t nPanelId);
    void OpenPanel(int32_t nPanelId, int32_t nFlags);
    CGuiPartySelectPanel* GetPanel(int32_t nPanelId);
};

struct CPartyManager {
    int32_t GetAvailablePartyMembers(uint32_t* pOutMemberIds);
};

struct CClientExoApp {
    CPartyManager* GetPartyManager();
    void StartAreaTransition(int32_t nTransitionId, Vector3* pPos, Vector3* pDir, int32_t nArg4, int32_t nArg5, int32_t nArg6, uint32_t oidMember0, uint32_t oidMember1, uint32_t oidMember2);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp;
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;

struct CGuiTravelPanel {
    uint8_t m_pad00[0x2c4];
    int32_t m_ConfirmButton;
    uint8_t m_pad2C8[0x598];
    Vector3 m_vTargetPos;
    Vector3 m_vTargetDir;
    int32_t m_nTransitionId;
    int32_t m_pad87C;
    int32_t m_bTriggerTransition;

    void OnButtonEvent(void* pControl, int32_t nEventId);
};

void CGuiTravelPanel::OnButtonEvent(void* pControl, int32_t nEventId) {
    if (nEventId >= -1 && nEventId <= 1 && nEventId <= 0) {
        return;
    }

    if (pControl == &m_ConfirmButton) {
        g_pAppManager->GetGuiManager()->ClosePanel(7);
        g_pAppManager->GetGuiManager()->ClosePanel(0x55);
        if (m_bTriggerTransition) {
            uint32_t aPartyMembers[10];
            if (g_pAppManager->GetClientExoApp()->GetPartyManager()->GetAvailablePartyMembers(aPartyMembers) > 3) {
                g_pAppManager->GetGuiManager()->OpenPanel(0x57, 0);
                CGuiPartySelectPanel* pPanel = g_pAppManager->GetGuiManager()->GetPanel(0x57);
                pPanel->ConfigureTransition(m_nTransitionId, &m_vTargetPos, &m_vTargetDir, 0, -1, 0);
            } else {
                g_pAppManager->GetClientExoApp()->StartAreaTransition(
                    m_nTransitionId, &m_vTargetPos, &m_vTargetDir, 0, -1, 0,
                    aPartyMembers[0], aPartyMembers[1], aPartyMembers[2]);
            }
        }
    }
}
