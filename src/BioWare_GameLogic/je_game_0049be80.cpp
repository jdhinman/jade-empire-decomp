// Function: je_game_0049be80
// Address:  0x0049be80 (410 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:17:52.651Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049be80
/*
 * Notes:
 * NWScript VM command handler (dispatch table offset 0x24c in CNWSVirtualMachineCommands) initiating an area/module transition with optional party selection.
 * 
 * Parameters & Offsets:
 * - __thiscall(int32_t nCommandId, int32_t nNumParameters), ret 0x8. Pops 1 int (nAreaId) and 2 12-byte CExoString values (sWaypoint, sScript) from g_pAppManager->m_pVirtualMachine (+0x9c).
 * - CClientExoApp (global at 0x76c924): +0x40 m_bTransitionPending, +0x44 m_nTransitionState, +0x9c m_pVirtualMachine, +0xa0 m_pGameManager, +0xb4 m_pGuiManager.
 * - CGuiManager: +0x50 m_pActiveModal.
 * 
 * Algorithm & Edge Cases:
 * - Returns -100 (0xffffff9c) if any StackPop call fails.
 * - Sets m_bTransitionPending = 1 and m_nTransitionState = 0, then fetches CGameManager::GetPartyManager().
 * - When a party manager exists, closes any active modal and queries up to 10 available follower IDs into a local int32_t[10] buffer. If > 3 followers exist, shows GUI panel 0x57 (party select) and configures it with (nAreaId, sWaypoint, sScript, 0, -1, 0). Otherwise starts the transition directly with the first 3 IDs (or -1, -1, -1 if no party manager). Returns 0.
 * 
 * Codegen:
 * - Local CExoString destructors emit SEH (fs:[0], 0x44 frame). A single nResult variable unifies the epilogue, and caching CGameManager* enables MSVC tail-merging of StartAreaTransition pushes.
 */

struct CExoStringFull {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStringId;

    CExoStringFull();
    ~CExoStringFull();
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPopString(CExoStringFull* pValue);
};

class CPartyManager {
public:
    int32_t GetAvailableMembers(int32_t* pOutMembers);
};

class CGameManager {
public:
    CPartyManager* GetPartyManager();
    void StartAreaTransition(
        int32_t nAreaId,
        const CExoStringFull& sWaypoint,
        const CExoStringFull& sScript,
        int32_t nFlag0,
        int32_t nParam1,
        int32_t nFlag2,
        int32_t nMember0,
        int32_t nMember1,
        int32_t nMember2);
};

class CGuiPartySelectPanel {
public:
    void ConfigureTransition(
        int32_t nAreaId,
        const CExoStringFull& sWaypoint,
        const CExoStringFull& sScript,
        int32_t nFlag0,
        int32_t nParam1,
        int32_t nFlag2);
};

class CGuiManager {
public:
    uint8_t m_pad00[0x50];
    void* m_pActiveModal;

    void CloseActiveModal();
    void ShowPanel(int32_t nPanelId, int32_t bImmediate);
    CGuiPartySelectPanel* GetPartySelectPanel(int32_t nPanelId);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0x40];
    int32_t m_bTransitionPending;
    int32_t m_nTransitionState;
    uint8_t m_pad48[0x54];
    CVirtualMachine* m_pVirtualMachine;
    CGameManager* m_pGameManager;
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    void SetTransitionState(int32_t bPending, int32_t nState) {
        m_bTransitionPending = bPending;
        m_nTransitionState = nState;
    }
};

extern CClientExoApp* g_pAppManager;

class CNWSVirtualMachineCommands {
public:
    int32_t ExecuteCommandStartAreaTransition(int32_t nCommandId, int32_t nNumParameters);
};

int32_t CNWSVirtualMachineCommands::ExecuteCommandStartAreaTransition(int32_t nCommandId, int32_t nNumParameters) {
    int32_t nAreaId = 0;
    CExoStringFull sWaypoint;
    CExoStringFull sScript;
    int32_t nResult;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nAreaId) ||
        !pVM->StackPopString(&sWaypoint) ||
        !pVM->StackPopString(&sScript)) {
        nResult = -100;
    } else {
        g_pAppManager->SetTransitionState(1, 0);

        CPartyManager* pPartyManager = g_pAppManager->m_pGameManager->GetPartyManager();
        if (pPartyManager != 0) {
            if (g_pAppManager->m_pGuiManager->m_pActiveModal != 0) {
                g_pAppManager->m_pGuiManager->CloseActiveModal();
            }
            int32_t aAvailableMembers[10];
            if (pPartyManager->GetAvailableMembers(aAvailableMembers) > 3) {
                g_pAppManager->m_pGuiManager->ShowPanel(0x57, 0);
                CGuiPartySelectPanel* pPanel = g_pAppManager->m_pGuiManager->GetPartySelectPanel(0x57);
                pPanel->ConfigureTransition(nAreaId, sWaypoint, sScript, 0, -1, 0);
            } else {
                CGameManager* pGameMgr = g_pAppManager->m_pGameManager;
                pGameMgr->StartAreaTransition(
                    nAreaId, sWaypoint, sScript, 0, -1, 0,
                    aAvailableMembers[0], aAvailableMembers[1], aAvailableMembers[2]);
            }
        } else {
            CGameManager* pGameMgr = g_pAppManager->m_pGameManager;
            pGameMgr->StartAreaTransition(
                nAreaId, sWaypoint, sScript, 0, -1, 0,
                -1, -1, -1);
        }
        nResult = 0;
    }
    return nResult;
}
