// Function: je_render_00417620
// Address:  0x00417620 (328 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:09:04.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00417620
/*
 * Notes:
 * CCombatCameraFocus::ComputeFocusTarget (Aurora_Renderer_D3D9.cpp, 0x00417620) selects the active combat camera framing strategy and computes the world-space focus point for a pair of combatant object IDs.
 * 
 * Parameters (__thiscall, ret 0x8):
 * - this (ECX): CCombatCameraFocus storing m_pContext (+0x08), m_nMode (+0x0C), m_oidPrimary (+0x10), m_oidSecondary (+0x14), m_pPrimaryActor (+0x18), m_pSecondaryActor (+0x1C), m_vFallbackFocus (+0x38), and m_bForceSingleFocus (+0x70).
 * - oidPrimary (esp+0x4), oidSecondary (esp+0x8): 32-bit CObjectId handles for the primary and secondary combat participants.
 * 
 * Algorithm and side effects:
 * 1. Stores oidPrimary and oidSecondary and caches the corresponding actor pointers from m_pContext (+0x40 and +0x44).
 * 2. Identifies the player creature by calling virtual GetPlayerCreature (vtable +0x28) on m_pPrimaryActor, falling back to m_pSecondaryActor.
 * 3. If m_bForceSingleFocus is set and m_nMode != 6, focuses on the player via ComputePlayerOnlyFocus (0x00416E00) when available, or returns &m_vFallbackFocus.
 * 4. When both actors are non-null, checks whether either actor's combat state (vtable +0x18 -> 0x0040EE80) is performing a special move; if so, focuses on the player. Otherwise, if m_nMode == 6 it dispatches TriggerEvent(0, 0) (0x004143B0) and computes dual-actor framing via ComputeDualActorFocus (0x00416450).
 * 5. When one actor is null, transitions m_pContext->m_pState->m_nCameraMode (+0xC4 -> +0x0C) to 6 with OnModeChanged(0) (0x004140E0) if m_nMode != 6, then computes single-actor focus via ComputeSingleActorFocus (0x00417010) on the valid participant's ID.
 * 
 * Codegen notes:
 * CObjectId's self-guarded copy constructor (`if (this != &other) m_nId = other.m_nId;`) paired with compiler-default copy assignment reproduces the exact by-value argument copy checks and the prologue load-store interleave (`mov eax, [esi+0x8]` before `mov [esi+0x14], ecx`). Inlining CCombatCameraContext::SetCameraMode avoids reloading m_pContext across the state write.
 */

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& other)
    {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CVector3 {
    float x, y, z;
};

class CCombatState {
public:
    int IsInSpecialMove();
};

class CPlayerCreature {
public:
    uint32_t m_pad00[2];
    CObjectId m_oidSelf; // 0x08
};

class CCameraActor {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual CCombatState* GetCombatState();     // +0x18
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual CPlayerCreature* GetPlayerCreature(); // +0x28
};

class CCombatCameraState {
public:
    uint32_t m_pad00[3];
    int m_nCameraMode; // 0x0C
};

class CCombatCameraContext {
public:
    uint32_t m_pad00[0x40 / 4];
    CCameraActor* m_pPrimaryActor;   // 0x40
    CCameraActor* m_pSecondaryActor; // 0x44
    uint32_t m_pad48[(0xC4 - 0x48) / 4];
    CCombatCameraState* m_pState;    // 0xC4

    void TriggerEvent(int nEventId, int nParam);
    void OnModeChanged(int nParam);
    void SetCameraMode(int nMode)
    {
        if (m_pState->m_nCameraMode != nMode) {
            m_pState->m_nCameraMode = nMode;
            OnModeChanged(0);
        }
    }
};

class CCombatCameraFocus {
public:
    uint32_t m_pad00[2];
    CCombatCameraContext* m_pContext; // 0x08
    int m_nMode;                      // 0x0C
    CObjectId m_oidPrimary;           // 0x10
    CObjectId m_oidSecondary;         // 0x14
    CCameraActor* m_pPrimaryActor;    // 0x18
    CCameraActor* m_pSecondaryActor;  // 0x1C
    uint32_t m_pad20[6];
    CVector3 m_vFallbackFocus;        // 0x38
    uint32_t m_pad44[(0x70 - 0x44) / 4];
    int m_bForceSingleFocus;          // 0x70

    CVector3* ComputePlayerOnlyFocus(CObjectId oidPlayer);
    CVector3* ComputeDualActorFocus();
    CVector3* ComputeSingleActorFocus(CObjectId oidTarget);
    CVector3* ComputeFocusTarget(CObjectId oidPrimary, CObjectId oidSecondary);
};

CVector3* CCombatCameraFocus::ComputeFocusTarget(CObjectId oidPrimary, CObjectId oidSecondary)
{
    m_oidPrimary = oidPrimary;
    m_oidSecondary = oidSecondary;

    m_pPrimaryActor = m_pContext->m_pPrimaryActor;
    m_pSecondaryActor = m_pContext->m_pSecondaryActor;

    CPlayerCreature* pPlayer = 0;
    if (m_pPrimaryActor->GetPlayerCreature() != 0) {
        pPlayer = m_pPrimaryActor->GetPlayerCreature();
    } else if (m_pSecondaryActor->GetPlayerCreature() != 0) {
        pPlayer = m_pSecondaryActor->GetPlayerCreature();
    }

    if (m_bForceSingleFocus != 0 && m_nMode != 6) {
        if (pPlayer != 0) {
            return ComputePlayerOnlyFocus(pPlayer->m_oidSelf);
        }
        return &m_vFallbackFocus;
    }

    if (m_pPrimaryActor != 0 && m_pSecondaryActor != 0) {
        if ((m_pPrimaryActor->GetCombatState() != 0 && m_pPrimaryActor->GetCombatState()->IsInSpecialMove()) ||
            (m_pSecondaryActor->GetCombatState() != 0 && m_pSecondaryActor->GetCombatState()->IsInSpecialMove()))
        {
            return ComputePlayerOnlyFocus(pPlayer->m_oidSelf);
        }
        if (m_nMode == 6) {
            m_pContext->TriggerEvent(0, 0);
        }
        return ComputeDualActorFocus();
    }

    if (m_nMode != 6) {
        m_pContext->SetCameraMode(6);
    }

    CObjectId oidTarget;
    if (m_pPrimaryActor != 0) {
        oidTarget = m_oidPrimary;
    } else {
        oidTarget = m_oidSecondary;
    }
    return ComputeSingleActorFocus(oidTarget);
}
