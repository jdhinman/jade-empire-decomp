// Function: je_game_004f4f80
// Address:  0x004f4f80 (327 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:59:15.560Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f4f80
/*
 * Notes:
 * CGameCreature::SetCombatTarget (BioWare_GameLogic.cpp, 0x004F4F80) updates a creature's combat target and, when invoked on the player-controlled creature, synchronizes the active camera controller, HUD targeting panel, camera transition state, and combat target tracker.
 * 
 * Parameters (__thiscall, ret 0x8):
 * - this (ECX): CGameCreature with m_oidSelf at +0x8, m_targetTracker at +0x58C, m_pPlayerCtrl (CPlayerCreatureController*) at +0x117C, and m_bPendingCameraRestore at +0x1180.
 * - nFlags (esp+0x4): forwarded directly to CCreatureBase::SetCombatTargetBase (0x004D07B0).
 * - oidTarget (esp+0x8): 32-bit object identifier of the new target, forwarded by value to the base method and by pointer to CTargetTracker::AssignTarget (0x0046F240) and CCombatCameraContext::SetTargetFocus (0x004162F0).
 * 
 * Algorithm and side effects:
 * 1. Delegates to CCreatureBase::SetCombatTargetBase and returns early if virtual IsPlayerControlled (vtable +0x28) returns 0.
 * 2. Fetches the world camera controller (g_pAppManager->m_pWorld->m_pCameraController at +0xA0 -> +0x124), reads the creature stats profile (GetCreatureStats()->m_nCameraProfile at +0x1C8), applies SetCameraProfile(profile, 3) (vtable +0x1C), and registers the camera with g_pAppManager.
 * 3. Clears the player controller's previous target (0x004F4ED0) and refreshes GUI panel 0x27 via g_pAppManager->m_pGuiManager (+0xB4) if present.
 * 4. Queries the active camera mode ID via GetActiveMode(-1)->GetModeId() (vtable +0x90 -> +0x10). For mode 0x106E, if m_nCameraLockCount (+0x1EC) is 0, sets m_bPendingCameraRestore = 1 and queues transition 0x106E. For mode 0x106F, dispatches combat camera event (5, 0) on m_pPlayerCtrl->m_pCombatContext (+0x10).
 * 5. Updates m_targetTracker and locks combat camera focus onto (&m_oidSelf, &oidTarget, 1).
 * 
 * Codegen notes:
 * Holding GetCreatureStats() in a local CCreatureStats* pStats pointer before calling SetCameraProfile avoids spilling the camera vtable into EBX and aligns MSVC 7.1's scratch-register round-robin phase across the subsequent GUI and camera-mode queries.
 */

class CCameraModeState {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual uint32_t GetModeId(); // +0x10
};

class CCameraController {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void SetCameraProfile(uint32_t nProfile, int nBlendType); // +0x1C
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual CCameraModeState* GetActiveMode(int nLayer); // +0x90
};

class CGuiPanel {
public:
    void RefreshDisplay();
};

class CGuiManager {
public:
    CGuiPanel* GetPanelById(int nPanelId);
};

class CWorldManager {
public:
    uint32_t m_pad00[0x124 / 4];
    CCameraController* m_pCameraController; // 0x124
    uint32_t m_pad128[(0x1EC - 0x128) / 4];
    uint32_t m_nCameraLockCount;            // 0x1EC
};

class CAppManager {
public:
    uint32_t m_pad00[0xA0 / 4];
    CWorldManager* m_pWorld;    // 0xA0
    uint32_t m_padA4[4];
    CGuiManager* m_pGuiManager; // 0xB4

    void RegisterActiveCamera(CCameraController* pCamera);
};

extern CAppManager* g_pAppManager;

class CCreatureStats {
public:
    uint32_t m_pad00[0x1C8 / 4];
    uint32_t m_nCameraProfile; // 0x1C8
};

class CCombatCameraContext {
public:
    void TriggerCameraEvent(int nEventId, int nParam);
    void SetTargetFocus(uint32_t* pSelfId, uint32_t* pTargetId, int bSnap);
};

class CPlayerCreatureController {
public:
    uint32_t m_pad00[4];
    CCombatCameraContext* m_pCombatContext; // 0x10

    void ClearCurrentTarget();
    void QueueCameraTransition(uint32_t nModeId, int nParam);
};

class CTargetTracker {
public:
    void AssignTarget(uint32_t* pTargetId);
};

class CCreatureBase {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual int IsPlayerControlled(); // +0x28

    void SetCombatTargetBase(uint32_t nFlags, uint32_t oidTarget);
    CCreatureStats* GetCreatureStats();
};

class CGameCreature : public CCreatureBase {
public:
    uint32_t m_pad04;                             // 0x04
    uint32_t m_oidSelf;                           // 0x08
    uint32_t m_pad0C[(0x58C - 0x0C) / 4];
    CTargetTracker m_targetTracker;               // 0x58C
    uint32_t m_pad590[(0x117C - 0x590) / 4];
    CPlayerCreatureController* m_pPlayerCtrl;     // 0x117C
    int m_bPendingCameraRestore;                  // 0x1180

    void SetCombatTarget(uint32_t nFlags, uint32_t oidTarget);
};

void CGameCreature::SetCombatTarget(uint32_t nFlags, uint32_t oidTarget)
{
    SetCombatTargetBase(nFlags, oidTarget);
    if (!IsPlayerControlled()) {
        return;
    }

    CCameraController* pCamera = g_pAppManager->m_pWorld->m_pCameraController;
    CCreatureStats* pStats = GetCreatureStats();
    pCamera->SetCameraProfile(pStats->m_nCameraProfile, 3);
    g_pAppManager->RegisterActiveCamera(pCamera);

    m_pPlayerCtrl->ClearCurrentTarget();

    CGuiPanel* pPanel = g_pAppManager->m_pGuiManager->GetPanelById(0x27);
    if (pPanel != 0) {
        pPanel->RefreshDisplay();
    }

    if (g_pAppManager->m_pWorld->m_pCameraController->GetActiveMode(-1)->GetModeId() == 0x106E) {
        if (g_pAppManager->m_pWorld->m_nCameraLockCount <= 0) {
            m_bPendingCameraRestore = 1;
            m_pPlayerCtrl->QueueCameraTransition(0x106E, 0);
        }
    } else if (g_pAppManager->m_pWorld->m_pCameraController->GetActiveMode(-1)->GetModeId() == 0x106F) {
        m_pPlayerCtrl->m_pCombatContext->TriggerCameraEvent(5, 0);
    }

    m_targetTracker.AssignTarget(&oidTarget);
    m_pPlayerCtrl->m_pCombatContext->SetTargetFocus(&m_oidSelf, &oidTarget, 1);
}
