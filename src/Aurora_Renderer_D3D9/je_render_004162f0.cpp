// Function: je_render_004162f0
// Address:  0x004162f0 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:24:02.537Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004162f0
/*
 * Notes:
 * CCameraManager::SetCombatTargets updates the combat camera's two tracked focus object IDs, optionally resets the blend countdown timer, and starts a smooth target-switch camera blend when the player remains one of the two focus targets while the opponent changes.
 * 
 * Signature & Parameters:
 * - this (ECX): CCameraManager* holding m_idTarget1 (+0x38), m_idTarget2 (+0x3c), and m_pBlendState (+0xc4, with m_bBlendActive at +0x80 and m_nBlendFrames at +0x84).
 * - idTarget1 (esp+0x04), idTarget2 (esp+0x08): const CObjectId& pair representing the two combat participants framed by the camera.
 * - bResetBlend (esp+0x0c): Non-zero flag that resets m_pBlendState->m_bBlendActive = 1 and m_pBlendState->m_nBlendFrames = 60.
 * 
 * Algorithm & Side Effects:
 * 1. If both idTarget1 and idTarget2 are valid (not equal to g_InvalidObjectId / 0xFFFFFFFF):
 *    - Applies the optional blend reset timer (60 frames) if bResetBlend != 0.
 *    - If either target ID differs from the currently tracked pair (m_idTarget1 / m_idTarget2), fetches the active player's CObjectId from g_pAppManager->GetServerInternal()->GetActivePlayer()->m_id.
 *    - Evaluates all four permutations where idPlayer matches one of the old targets and one of the new targets, resolving both the old and new non-player opponent objects via GetObjectById().
 *    - If both opponent pointers are non-null, calls StartCameraBlend(2, 1, 1).
 * 2. Unconditionally stores m_idTarget1 = idTarget1 and m_idTarget2 = idTarget2.
 * 
 * Codegen Details:
 * Using the inline accessor CAppManager::GetServerInternal() aligns MSVC 7.1's scratch register round-robin phase (edx for g_pAppManager, eax for &m_idTarget2) across branches 1 and 2, while the flat 4-way if/else-if chain reproduces the tail-merged GetObjectById + StartCameraBlend epilogue.
 */

struct CObjectId {
    unsigned long m_nId;
    bool operator==(const CObjectId& o) const { return m_nId == o.m_nId; }
    bool operator!=(const CObjectId& o) const { return m_nId != o.m_nId; }
};

extern CObjectId g_InvalidObjectId;

class CGameObject {
public:
    int m_nPad0[2];
    CObjectId m_id;
};

class CServerExoAppInternal {
public:
    CGameObject* GetActivePlayer();
    CGameObject* GetObjectById(const CObjectId& id);
};

class CAppManager {
public:
    int m_nPad0[40];
    CServerExoAppInternal* m_pServerInternal;
    CServerExoAppInternal* GetServerInternal() { return m_pServerInternal; }
};

extern CAppManager* g_pAppManager;

struct SCameraBlendState {
    int m_nPad0[32];
    int m_bBlendActive;
    int m_nBlendFrames;
};

class CCameraManager {
public:
    int m_nPad0[14];
    CObjectId m_idTarget1;
    CObjectId m_idTarget2;
    int m_nPad40[33];
    SCameraBlendState* m_pBlendState;

    void StartCameraBlend(int nMode, int bParam1, int bParam2);
    void SetCombatTargets(const CObjectId& idTarget1, const CObjectId& idTarget2, int bResetBlend);
};

void CCameraManager::SetCombatTargets(const CObjectId& idTarget1, const CObjectId& idTarget2, int bResetBlend) {
    if (idTarget1 != g_InvalidObjectId && idTarget2 != g_InvalidObjectId) {
        if (bResetBlend != 0) {
            m_pBlendState->m_bBlendActive = 1;
            m_pBlendState->m_nBlendFrames = 60;
        }
        if (m_idTarget1 != idTarget1 || m_idTarget2 != idTarget2) {
            CObjectId idPlayer = g_pAppManager->GetServerInternal()->GetActivePlayer()->m_id;
            CGameObject* pOldOther = 0;
            CGameObject* pNewOther = 0;

            if (idPlayer == m_idTarget1 && idPlayer == idTarget1) {
                pOldOther = g_pAppManager->GetServerInternal()->GetObjectById(m_idTarget2);
                pNewOther = g_pAppManager->GetServerInternal()->GetObjectById(idTarget2);
            } else if (idPlayer == m_idTarget1 && idPlayer == idTarget2) {
                pOldOther = g_pAppManager->GetServerInternal()->GetObjectById(m_idTarget2);
                pNewOther = g_pAppManager->GetServerInternal()->GetObjectById(idTarget1);
            } else if (idPlayer == m_idTarget2 && idPlayer == idTarget1) {
                pOldOther = g_pAppManager->GetServerInternal()->GetObjectById(m_idTarget1);
                pNewOther = g_pAppManager->GetServerInternal()->GetObjectById(idTarget2);
            } else if (idPlayer == m_idTarget2 && idPlayer == idTarget2) {
                pOldOther = g_pAppManager->GetServerInternal()->GetObjectById(m_idTarget1);
                pNewOther = g_pAppManager->GetServerInternal()->GetObjectById(idTarget1);
            }

            if (pOldOther != 0 && pNewOther != 0) {
                StartCameraBlend(2, 1, 1);
            }
        }
    }
    m_idTarget1 = idTarget1;
    m_idTarget2 = idTarget2;
}
