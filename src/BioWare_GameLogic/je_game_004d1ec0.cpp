// Function: je_game_004d1ec0
// Address:  0x004d1ec0 (1224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:46:18.863Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d1ec0
/*
 * Notes:
 * CGameCreature::UpdateMoveToPointAction (BioWare_GameLogic.cpp) advances a creature along a move-to-point action node, evaluates arrival/stuck conditions, and dispatches completion or failure cleanup.
 * 
 * Parameters (__thiscall, ret 0x4):
 * - this (ecx -> esi): CGameCreature* (m_oidSelf +0x08, m_vPosition +0x44, m_pMover +0x358, m_fSpeedModifier +0x49c, m_fMotionScale +0x570, m_pPathInfo +0x574).
 * - pNode ([esp+0x68]): CMoveActionNode* containing target position (+0x34..+0x3c) and base speed (+0x40).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs with g_nActionComplete (2) if state 9 or 8 is active and m_pPathInfo->m_nState (+0x48) is neither 6 nor 5.
 * 2. If m_nWaypointIndex (+0x44) != -1 and !m_pMover->IsMoving(), marks action complete. Otherwise clamps frame delta time (>= 0.1f -> 1/30f), computes step = dt * fSpeed, scales by motion controller scale (vtable +0xcc -> +0x0c -> +0x3c) * m_fMotionScale when active object != invalid, and overrides with m_fSpeedModifier * dt * fSpeed under state 1.
 * 3. Calls MoveToPosition(m_vPosition + Normalize(vTargetPos - m_vPosition) * fStep, 0). Fails (3) if MoveToPosition fails or actual displacement < fStep - fStep * 0.15f; completes (2) if squared remaining distance < 0.0625f or dot(m_vDirection, vRemaining) < 0.0f; else stays in progress (1).
 * 4. On completion/failure, if failed in state 6 while alive and not incapacitated, sends event 0x4e, stops/resets movement, and sets m_bArrivedFlag (+0x58) when within 1.5f and threshold checks pass. Resets animation params 7 and 6, and clears event 0x4e in state 0x10.
 * 
 * Codegen: Inline getters (GetPathInfo, GetState, GetThreshold, GetMotionScale, GetSpeedModifier) and CSE of fDeltaTime * fSpeed match all 350 instructions and 0x5c frame.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

struct CPathVector {
    float x, y, z;
    CPathVector() {}
    CPathVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CPathVector operator-(const CPathVector& a, const CPathVector& b) {
    return CPathVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline CPathVector operator+(const CPathVector& a, const CPathVector& b) {
    return CPathVector(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline CPathVector operator*(const CPathVector& a, float s) {
    return CPathVector(a.x * s, a.y * s, a.z * s);
}

class CMotionController {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual int32_t QueryMotionScale(int32_t* pA, int32_t* pB, int32_t* pC, int32_t* pD, float* pOutScale);
};

class CCreatureController {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02();
    virtual CMotionController* GetMotionController(int32_t nFlags);
};

class CCreatureMover {
public:
    int32_t IsMoving();
    void StopMovement(int32_t nArg0, int32_t nArg1);
    void ClearTarget();
};

class CPathfindingInfo {
public:
    uint8_t m_pad00[0x14];
    CPathVector m_vStartPos;
    uint8_t m_pad20[0x0c];
    CPathVector m_vDirection;
    uint8_t m_pad38[0x0c];
    int32_t m_nWaypointIndex;
    int32_t m_nState;
    uint8_t m_pad4c[0x0c];
    int32_t m_bArrivedFlag;
    float m_fThreshold;

    int32_t GetState() const { return m_nState; }
    const CPathVector& GetDirection() const { return m_vDirection; }
    float GetThreshold() const { return m_fThreshold; }
    void ResetState(int32_t nState);
};

struct CMoveActionNode {
    uint8_t m_pad00[0x34];
    float m_fTargetX;
    float m_fTargetY;
    float m_fTargetZ;
    float m_fSpeed;
};

class CExoApp {
public:
    uint8_t m_pad00[0x20];
    float m_fDeltaTime;
    uint8_t m_pad24[0xeb64];
    CObjectId m_oidActive;

    float GetDeltaTime() const { return m_fDeltaTime; }
    CObjectId GetActiveOid() const {
        return m_oidActive;
    }
};

extern uint32_t g_nActionInProgress;
extern uint32_t g_nActionComplete;
extern uint32_t g_nActionFailed;
extern uint32_t g_nInvalidObjectId;
extern CExoApp* g_pExoApp;

void __cdecl SendActionEvent(int32_t nEventId, CObjectId oid, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e) throw();
void __cdecl ClearActionEvent(CObjectId oid, int32_t nEventId, int32_t nFlag) throw();
CPathVector __cdecl SubtractPathVectors(const CPathVector& a, const CPathVector& b) throw();
float __cdecl PathVectorLength(const CPathVector& v) throw();
CPathVector __cdecl NormalizePathVector(const CPathVector& v) throw();

class CGameCreature {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50();
    virtual CCreatureController* GetController();

    uint32_t m_pad04;
    CObjectId m_oidSelf;
    uint8_t m_pad0c[0x38];
    CPathVector m_vPosition;
    uint8_t m_pad50[0x308];
    CCreatureMover* m_pMover;
    uint8_t m_pad35c[0x140];
    float m_fSpeedModifier;
    uint8_t m_pad4a0[0xd0];
    float m_fMotionScale;
    CPathfindingInfo* m_pPathInfo;

    CPathfindingInfo* GetPathInfo() const { return m_pPathInfo; }
    float GetMotionScale() const { return m_fMotionScale; }
    float GetSpeedModifier() const { return m_fSpeedModifier; }
    int32_t CheckCreatureState(int32_t nFlag);
    int32_t IsIncapacitated();
    int32_t GetCurrentHitPoints();
    void SetAnimationParam(int32_t nChannel, int32_t a, int32_t b, float fWeight);
    int32_t MoveToPosition(const CPathVector& vPos, int32_t nFlag);

    uint32_t UpdateMoveToPointAction(CMoveActionNode* pNode);
};

inline float PathDotProduct(const CPathVector& a, const CPathVector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

uint32_t CGameCreature::UpdateMoveToPointAction(CMoveActionNode* pNode)
{
    uint32_t nResult = g_nActionComplete;
    if ((CheckCreatureState(9) || CheckCreatureState(8)) &&
        GetPathInfo()->GetState() != 6 &&
        GetPathInfo()->GetState() != 5)
    {
        return nResult;
    }

    CPathVector vTargetPos;
    vTargetPos.x = pNode->m_fTargetX;
    vTargetPos.y = pNode->m_fTargetY;
    vTargetPos.z = pNode->m_fTargetZ;
    float fSpeed = pNode->m_fSpeed;

    int32_t nWaypoint = GetPathInfo()->m_nWaypointIndex;
    if (nWaypoint != -1 && !m_pMover->IsMoving())
    {
        nResult = g_nActionComplete;
    }
    else
    {
        CPathVector vMove(0.0f, 0.0f, 0.0f);
        float fDeltaTime = g_pExoApp->GetDeltaTime();
        if (fDeltaTime >= 0.1f)
        {
            fDeltaTime = 1.0f / 30.0f;
        }
        float fBaseStep = fDeltaTime * fSpeed;
        float fStep = fDeltaTime * fSpeed;
        CPathVector vOldPos = m_vPosition;

        CMotionController* pMotion = GetController()->GetMotionController(0xff);
        if (pMotion != 0 && g_pExoApp->GetActiveOid().m_nId != g_nInvalidObjectId)
        {
            int32_t o1, o2, o3, o4;
            float fMult;
            if (pMotion->QueryMotionScale(&o1, &o2, &o3, &o4, &fMult))
            {
                fStep = GetMotionScale() * fMult * fStep;
            }
        }

        if (CheckCreatureState(1))
        {
            if (g_pExoApp->GetActiveOid().m_nId == g_nInvalidObjectId)
            {
                fStep = fBaseStep;
            }
            else
            {
                fStep = GetSpeedModifier() * fDeltaTime * fSpeed;
            }
        }

        vMove = m_vPosition + NormalizePathVector(vTargetPos - m_vPosition) * fStep;
        if (!MoveToPosition(vMove, 0))
        {
            nResult = g_nActionFailed;
        }
        else
        {
            float fActual = PathVectorLength(vOldPos - m_vPosition);
            if (fActual < fStep - fStep * 0.15f)
            {
                nResult = g_nActionFailed;
            }
            else
            {
                CPathVector vDir = GetPathInfo()->GetDirection();
                vMove = vTargetPos - m_vPosition;
                if (PathDotProduct(vMove, vMove) < 0.0625f || PathDotProduct(vDir, vMove) < 0.0f)
                {
                    nResult = g_nActionComplete;
                }
                else
                {
                    nResult = g_nActionInProgress;
                }
            }
        }
    }

    if (nResult == g_nActionComplete || nResult == g_nActionFailed)
    {
        if (nResult == g_nActionFailed)
        {
            if (GetPathInfo()->GetState() == 6 && !IsIncapacitated() && GetCurrentHitPoints() > 0.0f)
            {
                SendActionEvent(0x4e, m_oidSelf, 1, -1, 1, 0, 1);
                m_pMover->StopMovement(1, 0);
                GetPathInfo()->ResetState(0);
                m_pMover->ClearTarget();
                float fDist = PathVectorLength(SubtractPathVectors(m_vPosition, GetPathInfo()->m_vStartPos));
                if (fDist <= 1.5f)
                {
                    if (GetPathInfo()->m_fThreshold > 1.0f)
                    {
                        GetPathInfo()->m_bArrivedFlag = 1;
                    }
                    else if (GetPathInfo()->GetThreshold() <= 1.0f && fDist <= 0.2f * GetPathInfo()->GetThreshold())
                    {
                        GetPathInfo()->m_bArrivedFlag = 1;
                    }
                }
            }
        }
        SetAnimationParam(7, 0, -1, 2.0f);
        SetAnimationParam(6, 0, -1, 2.0f);
        if (GetPathInfo()->GetState() == 0x10)
        {
            ClearActionEvent(m_oidSelf, 0x4e, 0);
        }
    }
    return nResult;
}
