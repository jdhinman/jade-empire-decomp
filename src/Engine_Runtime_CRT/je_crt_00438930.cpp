// Function: je_crt_00438930
// Address:  0x00438930 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:06:26.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438930
/*
 * Notes:
 * Member function CCombatController::UpdateTargetAction() in the combat/AI controller subsystem (0x00438930, 201 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Evaluates the owning creature's state and updates the active combat target action, returning 1 if the owner is in state 0x2C and 0 otherwise.
 * If this->m_pOwner (offset 0x04) has m_bIsActive (offset 0x668) non-zero:
 * 1. Checks m_pOwner->CheckState(0x2C) (0x004b81f0); if non-zero, sets the return flag bResult = 1 and exits.
 * 2. Otherwise, if m_pOwner is non-null and either CheckState(6) == 1 or CheckState(7) == 1, calls ResetAction() (0x00437d00).
 * 3. Otherwise, if this->m_bHasTarget (offset 0xE8) is zero, calls g_pGameApp->m_pWorldHost->m_pCombatSystem->ClearTarget(m_pOwner) (g_pGameApp at 0x0076c924 -> +0xAC -> +0x14 -> 0x004517a0).
 * 4. Otherwise, if this->m_nActionMode (offset 0xC0) is 2 or 3, passes this->m_vTargetPos (12-byte CVector3 at offset 0xB4) by value along with m_nActionMode and m_pOwner to m_pCombatSystem->ApplyAction (0x00451800).
 * 
 * Compiler Codegen Notes:
 * Using a single-exit local bResult = 0 with if (CheckState(0x2c) == 0) { ... } else { bResult = 1; } keeps 0 in edi (shared with cmp [ecx+0x668], edi and the three zero-return epilogues), uses ebx for the 12-byte by-value CVector3 stack copy, and places the bResult = 1 epilogue at the function tail.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

class CCreature {
public:
    unsigned char m_pad00[0x668];
    int m_bIsActive;

    int CheckState(int nStateId);
};

class CCombatSystem {
public:
    void ClearTarget(CCreature* pCreature);
    void ApplyAction(CCreature* pCreature, int nMode, CVector3 vTargetPos);
};

struct CWorldHost {
    unsigned char m_pad00[0x14];
    CCombatSystem* m_pCombatSystem;
};

struct CGameApp {
    unsigned char m_pad00[0xac];
    CWorldHost* m_pWorldHost;
};

extern CGameApp* g_pGameApp;

class CCombatController {
public:
    unsigned char m_pad00[0x4];
    CCreature* m_pOwner;
    unsigned char m_pad08[0xac];
    CVector3 m_vTargetPos;
    int m_nActionMode;
    unsigned char m_padC4[0x24];
    int m_bHasTarget;

    void ResetAction();
    int UpdateTargetAction();
};

int CCombatController::UpdateTargetAction() {
    int bResult = 0;
    if (m_pOwner->m_bIsActive != 0) {
        if (m_pOwner->CheckState(0x2c) == 0) {
            if (m_pOwner != 0 && (m_pOwner->CheckState(6) == 1 || m_pOwner->CheckState(7) == 1)) {
                ResetAction();
            } else if (m_bHasTarget == 0) {
                g_pGameApp->m_pWorldHost->m_pCombatSystem->ClearTarget(m_pOwner);
            } else if (m_nActionMode == 2 || m_nActionMode == 3) {
                g_pGameApp->m_pWorldHost->m_pCombatSystem->ApplyAction(m_pOwner, m_nActionMode, m_vTargetPos);
            }
        } else {
            bResult = 1;
        }
    }
    return bResult;
}
