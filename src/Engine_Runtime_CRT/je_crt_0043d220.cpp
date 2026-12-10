// Function: je_crt_0043d220
// Address:  0x0043d220 (1411 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:31:44.256Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043d220
/*
 * Notes:
 * CCombatAI::UpdateMovement(float fDeltaTime) (0x0043d220, 1,411 bytes) updates frame-by-frame combat locomotion, step sizing, line-of-sight checks, and movement animation control for creatures in Jade Empire: Special Edition.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CCombatAI*): +0x04 m_pOwner (CCreature*), +0x0c m_pTarget (CTargetObj*), +0x10 m_bField10, +0x14 m_fField14 (distance limit), +0xb4 m_vMoveGoal (CVector), +0xc0 m_nMoveMode, +0xd8 m_bFieldD8, +0xe8 m_bMoveEnabled, +0xec m_bFieldEC.
 * - CCreature*: +0x44 m_vPos (CVector), +0x358 m_pController (CCombatController*), +0x45c m_nField45c, +0x52c m_nAnimState, +0x570 m_fSpeedScale, +0x668 m_bIsPlayer; vtable +0x7c returns CActionQueue*.
 * - g_p2daManager (+0x18): CAnimTable::GetAnimCategory classifies active combat animation states.
 * 
 * Algorithm & Modding Notes:
 * Returns early if m_pOwner is null, blocked, flagged (HasFlag(1) == 1), or running a disallowed action (only 0, 5, and 0x20 are permitted). When movement is active and fDeltaTime != 0, computes fMinStep and fMaxStep from GetBaseSpeed() scaled by 1.0f (player or HasFlag(0x2d)), 1.5f (!m_bField10), or 1.333f. Validates 2D goal distance (clamping to m_fField14 in mode 0 and aborting above 21.0f otherwise), advances step fraction in 0.05f increments up to 1.0f, normalizes direction, calls TryMoveTo, verifies actual travel against fWanted - 0.01f, and updates creature move speed and action state. Otherwise stops controller movement for active locomotion animation categories (2, 3, 4, 5, 0x11..0x14). Modders can tune the 1.333f/1.5f speed multipliers, 21.0f distance ceiling, or 0.01f arrival tolerance.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Normalize();
    CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }
};

__declspec(noinline) CVector __cdecl operator-(const CVector& a, const CVector& b) { CVector r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
extern CVector __cdecl operator*(const CVector& a, float s);
extern float __cdecl VectorLength(const CVector& v);

struct CActionQueue {
    int GetCurrentAction();
};

struct CCombatController {
    int IsBusy();
    void StopMovement(float fArg);
};

struct CCreature {
    unsigned char m_pad04[0x40];
    CVector m_vPos;                  // +0x44
    unsigned char m_pad50[0x308];
    CCombatController* m_pController;// +0x358
    unsigned char m_pad35c[0x100];
    int m_nField45c;                 // +0x45c
    unsigned char m_pad460[0xcc];
    int m_nAnimState;                // +0x52c
    unsigned char m_pad530[0x40];
    float m_fSpeedScale;             // +0x570
    unsigned char m_pad574[0xf4];
    int m_bIsPlayer;                 // +0x668

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual CActionQueue* GetActionQueue(); // +0x7c

    int HasFlag(int nFlag);
    int TryMoveTo(CVector* pTarget, int bFlag);
    void SetTarget(void* pTarget, int a2, int a3);
    void SetMoveSpeed(float fSpeed, int bFlag);
    int PlayAction(int nAction, int bFlag);
};

struct CAnimTable {
    int GetAnimCategory(int nAnimState, int bFlag);
};

struct C2DAManager {
    unsigned char m_pad00[0x18];
    CAnimTable m_AnimTable; // +0x18
};

extern C2DAManager* g_p2daManager;

struct CTargetObj {
    int IsDead();
};

struct CCombatAI {
    unsigned char m_pad00[0x4];
    CCreature* m_pOwner;     // +0x04
    unsigned char m_pad08[0x4];
    CTargetObj* m_pTarget;   // +0x0c
    int m_bField10;          // +0x10
    float m_fField14;        // +0x14
    unsigned char m_pad18[0x9c];
    CVector m_vMoveGoal;     // +0xb4 (+0xb4, +0xb8, +0xbc)
    int m_nMoveMode;         // +0xc0
    unsigned char m_padC4[0x14];
    int m_bFieldD8;          // +0xd8
    unsigned char m_padDC[0xc];
    int m_bMoveEnabled;      // +0xe8
    int m_bFieldEC;          // +0xec

    int IsBlocked();
    int CanNotMove();
    float GetBaseSpeed();
    int HasTargetLineOfSight();
    void StopMove();
    void OnMoveFailed();
    int UpdateMovement(float fDeltaTime);
};

int CCombatAI::UpdateMovement(float fDeltaTime)
{
    float fSpeedMult = 1.333f;
    if (!m_pOwner) {
        return 0;
    }
    if (IsBlocked() || m_pOwner->HasFlag(1) == 1) {
        return 1;
    }

    int bAllowAction = 0;
    int nAction = m_pOwner->GetActionQueue()->GetCurrentAction();
    if (nAction == 0x20 || nAction == 5) {
        if (!m_bMoveEnabled) {
            return 0;
        }
        bAllowAction = 1;
    } else if (nAction != 0) {
        return 0;
    }

    int bMoving = 0;
    if (m_bMoveEnabled && fDeltaTime != 0.0f && !m_pOwner->m_pController->IsBusy() && !bAllowAction) {
        if (CanNotMove() || m_nMoveMode == -1 || (m_pTarget && m_pTarget->IsDead())) {
            StopMove();
            return 0;
        }

        float fSpeedScale = m_pOwner->m_fSpeedScale;
        float fBaseSpeed = GetBaseSpeed();

        if (m_pOwner->m_bIsPlayer || m_pOwner->HasFlag(0x2d)) {
            fSpeedMult = 1.0f;
        } else if (!m_bField10) {
            fSpeedMult = 1.5f;
        }

        float fMinStep = (1.0f / fSpeedMult) * fBaseSpeed * fDeltaTime;
        float fMaxStep = fBaseSpeed * fSpeedMult * fDeltaTime;

        if (m_nMoveMode == 0 && m_fField14 <= fMinStep && !m_pOwner->m_bIsPlayer) {
            StopMove();
            return 0;
        }

        if (m_vMoveGoal.x != 0.0f && m_vMoveGoal.y != 0.0f) {
        if (!m_pOwner->m_bIsPlayer && !HasTargetLineOfSight()) {
            StopMove();
            return 0;
        }

        float fFrac = 0.05f;
        CVector vPos = m_pOwner->m_vPos;
        m_vMoveGoal.z = 0.0f;
        vPos.z = 0.0f;
        CVector vDelta = m_vMoveGoal - vPos;
        float fDist = VectorLength(vDelta);

        if (!m_pOwner->m_bIsPlayer) {
            if (fDist > m_fField14 && m_nMoveMode == 0) {
                fDist = m_fField14;
            } else if (fDist + m_fField14 > 21.0f && m_nMoveMode != 0) {
                StopMove();
                return 0;
            }
        }

        if (fDist < fMinStep) {
            StopMove();
            return 0;
        }

        float fStep = fDist * fFrac;
        while (fStep < fMinStep && fFrac < 1.0f) {
            fFrac += 0.05f;
            fStep = fDist * fFrac;
        }
        if (fStep > fMaxStep) {
            fStep = fMaxStep;
        }

        int bMovedOk = 0;
        float fMoved = 0.0f;
        if (fStep >= fMinStep) {
            CVector vTarget(0.0f, 0.0f, 0.0f);
            vDelta.Normalize();
            {
                CVector vOffset = (vDelta * fStep) * fSpeedScale;
                vPos.z = m_pOwner->m_vPos.z;
                vTarget = vOffset + vPos;
            }
            vTarget.z = m_pOwner->m_vPos.z;
            if (m_pOwner->TryMoveTo(&vTarget, 0) == 1) {
                bMoving = 1;
                float fWanted = VectorLength(CVector(vPos.x - vTarget.x, vPos.y - vTarget.y, vPos.z - vTarget.z));
                CVector vCurPos = m_pOwner->m_vPos;
                fMoved = VectorLength(CVector(vPos.x - vCurPos.x, vPos.y - vCurPos.y, 0.0f));
                if (fMoved < fWanted - 0.01f) {
                    OnMoveFailed();
                    bMoving = 0;
                } else {
                    bMovedOk = 1;
                }
            } else {
                OnMoveFailed();
                bMoving = 0;
            }
        } else {
            StopMove();
        }
        if (bMovedOk) {
            fDeltaTime = fMoved / fDeltaTime;
            if (m_pTarget && !m_bFieldD8) {
                m_pOwner->SetTarget(m_pTarget, 1, 0);
            }
            m_pOwner->SetMoveSpeed(fDeltaTime, 0);
            m_pOwner->m_nField45c = 0;
            m_pOwner->PlayAction(m_nMoveMode, 0);
            m_bFieldEC = 1;
        }
        }
        return bMoving;
    } else {
        int nAnimState = m_pOwner->m_nAnimState;
        int bAnimMoving = 0;
        int nCat = g_p2daManager->m_AnimTable.GetAnimCategory(nAnimState, 0);
        if (!m_pOwner->m_pController->IsBusy()) {
            if (nCat == 3 || nCat == 0x12 || nCat == 2 || nCat == 4 ||
                nCat == 5 || nCat == 0x11 || nCat == 0x13 || nCat == 0x14) {
                if (!bAllowAction) {
                    m_pOwner->m_pController->StopMovement(-1.0f);
                }
                bAnimMoving = 1;
            }
        }
        if (bAllowAction && !bAnimMoving && !m_bFieldEC) {
            m_bFieldEC = 1;
        }
        return 0;
    }
}
