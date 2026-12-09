// Function: je_crt_00502c10
// Address:  0x00502c10 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:12:50.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00502c10
/*
 * Notes:
 * CPowerStateController::SetState(int32_t nNewState) (0x00502c10, 235 bytes) transitions an actor's power/ability state machine, triggers visual/audio phase refreshes, and either applies the state-specific visual effect to the owning creature or destroys all cached effect instances when suppressed or detached.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CPowerStateController instance.
 *   - +0x10 (int32_t m_nStepIndex): reset to -1 on state change when m_bResetStepOnChange is nonzero.
 *   - +0x14 (int32_t m_nState): current state enum (states 2, 4, 5 have associated visual effects).
 *   - +0x18 (CObjectId m_OwnerId): owning creature object ID resolved via CClientState::GetCreatureById (0x004611b0).
 *   - +0x24 (int32_t m_bSuppressed): suppresses effect application and triggers effect cleanup when nonzero.
 *   - +0x30 (int32_t m_bResetStepOnChange): enables resetting m_nStepIndex to -1 when nNewState != m_nState.
 *   - +0x38 / +0x3c / +0x40 (CVisualEffect*): cached visual effects for states 5, 2, and 4 respectively (destructor 0x0050f7d0, operator delete 0x006b2306).
 * - nNewState (stack +0x4, int32_t): target state value.
 * 
 * Algorithm & Side Effects:
 * 1. Ignores redundant transitions into state 5 when m_nState >= 5.
 * 2. Resets m_nStepIndex = -1 if m_nState != nNewState && m_bResetStepOnChange != 0, then assigns m_nState = nNewState and invokes RefreshPhaseA (0x005026a0) and RefreshPhaseB (0x00502430).
 * 3. Resolves pCreature from g_pAppManager->GetClientState()->GetCreatureById(m_OwnerId). If unsuppressed and pCreature is non-null, switches on m_nState (cases 2, 4, 5) to apply the corresponding non-null effect via CGameCreature::ApplyVisualEffect (0x004c4eb0); otherwise deletes and nulls all three effect pointers.
 * 
 * Codegen Notes:
 * Using an inline GetClientState() getter aligns MSVC 7.1's eax/ecx/edx scratch allocation around the GetCreatureById call, and the 3-case switch naturally tail-merges the shared ApplyVisualEffect(pEffect, 0, 0) call site.
 */

struct CObjectId {
    uint32_t m_nId;
};

class CVisualEffect {
public:
    ~CVisualEffect();
};

class CGameCreature {
public:
    void ApplyVisualEffect(CVisualEffect* pEffect, int32_t nParamA, int32_t nParamB);
};

class CClientState {
public:
    CGameCreature* GetCreatureById(const CObjectId& id);
};

struct CAppManager {
    uint8_t       m_pad00[0xa0];
    CClientState* m_pClientState;

    CClientState* GetClientState() { return m_pClientState; }
};

extern CAppManager* g_pAppManager;

class CPowerStateController {
public:
    uint8_t        m_pad00[0x10];
    int32_t        m_nStepIndex;
    int32_t        m_nState;
    CObjectId      m_OwnerId;
    uint8_t        m_pad1C[0x8];
    int32_t        m_bSuppressed;
    uint8_t        m_pad28[0x8];
    int32_t        m_bResetStepOnChange;
    uint8_t        m_pad34[0x4];
    CVisualEffect* m_pEffectState5;
    CVisualEffect* m_pEffectState2;
    CVisualEffect* m_pEffectState4;

    void RefreshPhaseA();
    void RefreshPhaseB();
    void SetState(int32_t nNewState);
};

void CPowerStateController::SetState(int32_t nNewState) {
    if (m_nState >= 5 && nNewState == 5) {
        return;
    }

    if (m_nState != nNewState && m_bResetStepOnChange != 0) {
        m_nStepIndex = -1;
    }

    m_nState = nNewState;
    RefreshPhaseA();
    RefreshPhaseB();

    CGameCreature* pCreature = g_pAppManager->GetClientState()->GetCreatureById(m_OwnerId);
    if (m_bSuppressed == 0 && pCreature != 0) {
        switch (m_nState) {
        case 2:
            if (m_pEffectState2 != 0) {
                pCreature->ApplyVisualEffect(m_pEffectState2, 0, 0);
            }
            break;
        case 4:
            if (m_pEffectState4 != 0) {
                pCreature->ApplyVisualEffect(m_pEffectState4, 0, 0);
            }
            break;
        case 5:
            if (m_pEffectState5 != 0) {
                pCreature->ApplyVisualEffect(m_pEffectState5, 0, 0);
            }
            break;
        }
    } else {
        if (m_pEffectState5 != 0) {
            delete m_pEffectState5;
            m_pEffectState5 = 0;
        }
        if (m_pEffectState2 != 0) {
            delete m_pEffectState2;
            m_pEffectState2 = 0;
        }
        if (m_pEffectState4 != 0) {
            delete m_pEffectState4;
            m_pEffectState4 = 0;
        }
    }
}
