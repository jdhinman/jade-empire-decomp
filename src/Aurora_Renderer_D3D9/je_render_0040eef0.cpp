// Function: je_render_0040eef0
// Address:  0x0040eef0 (1627 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T02:58:40.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0040eef0
/*
 * Notes:
 * Performs a 2D swept circle-versus-circle creature collision test across all creatures (object list type 2) and the player actor (object list type 5) in an area (`CArea::TestCreatureSweep`).
 * 
 * Behavior and layout:
 * - Resolves the moving creature `pMover` via `g_pAppManager->m_pObjectManager->GetCreatureById(&nMoverId)` (`0x4611b0`). If present, fetches its collision radius (vtable `+0xdc`) and immediately returns `1` (clear path / no collision) if `HasEffect(9)`, `HasEffect(8)`, or active combat-state effect `0x1b` (subtype != 2 with `m_nCombatState != 0` at `+0x588`) disables collision.
 * - Computes 2D sweep displacement `vMove = (vEnd.x - vStart.x, vEnd.y - vStart.y)` and iterates area creatures via `GetFirstObject(2, &nIter)` / `GetNextObject(2, &nIter)` (`0x4ad810` / `0x4ad850`), skipping self, ghosted/ethereal creatures (`HasEffect(9)`/`8`), non-collidable objects (vtable `+0x94`), bit `0x40` of `m_nFlags` (`+0x04`), and leap/target pass-through (`m_TargetHandle.GetId()` at `+0x58c` matching `m_nObjectId` with effect `0x1b` subtype != 2).
 * - For each candidate, solves the 2D quadratic `a*t^2 + b*t + c = 0` with `a = |vMove|^2`, `b = 2*(vMove . vDiff)`, `c = |vDiff|^2 - (r1 + r2)^2` via `SolveQuadratic` (`0x430100`, max `t = 1.01f` for creatures and `fHitT` for player). Overlapping start (`c <= 0`) snaps `fBestT = 0` and breaks the creature loop; if both `pOutHitId` and `pOutResult` are NULL, returns `0` (hit) immediately.
 * - If `pMover` is non-NULL and `!IsPlayerControlled()` (vtable `+0x28`), runs the same sweep check against the player list (`GetFirstObject(5, &nIter)`).
 * - On hit (`pBestHit != NULL`), writes `*pOutHitId = pBestHit->m_nObjectId`, populates `pOutResult` (`m_nObjectId` at `+0x50`, contact point `vOtherPos + vNormal * radius` via `SetHitInfo` at `0x40ece0`, and `m_fDistSq` at `+0x5c`), and returns `0`; otherwise returns `1`.
 * 
 * Modding notes: Effect IDs `8`, `9`, and `0x1b` (subtype `2`) control creature collision pass-through (e.g. leap/evade/ethereal states); `0x40` in `m_nFlags` marks non-blocking actors.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    __forceinline CVector operator-(const CVector& o) const {
        CVector r;
        r.x = x - o.x;
        r.y = y - o.y;
        r.z = z - o.z;
        return r;
    }
    __forceinline CVector operator*(float s) const {
        return CVector(x * s, y * s, z * s);
    }
    __forceinline CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }
    void operator/=(float s);
};

float VectorLength(CVector* v);
int SolveQuadratic(float a, float b, float c, float fMaxT, float* pOutT);

struct CTargetHandle {
    uint32_t m_nData;
    void GetIdRaw(uint32_t* pOut);
    inline uint32_t GetId() {
        uint32_t nId;
        GetIdRaw(&nId);
        return nId;
    }
};

struct CCreature {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24();
    virtual int IsPlayerControlled(); // +0x28
    virtual void vfn_2c(); virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38();
    virtual void vfn_3c(); virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48();
    virtual void vfn_4c(); virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58();
    virtual void vfn_5c(); virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68();
    virtual void vfn_6c(); virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78();
    virtual void vfn_7c(); virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88();
    virtual void vfn_8c(); virtual void vfn_90();
    virtual int IsCollidable(); // +0x94
    virtual void vfn_98(); virtual void vfn_9c(); virtual void vfn_a0(); virtual void vfn_a4();
    virtual void vfn_a8(); virtual void vfn_ac(); virtual void vfn_b0(); virtual void vfn_b4();
    virtual void vfn_b8(); virtual void vfn_bc(); virtual void vfn_c0(); virtual void vfn_c4();
    virtual void vfn_c8(); virtual void vfn_cc(); virtual void vfn_d0(); virtual void vfn_d4();
    virtual void vfn_d8();
    virtual float GetCollisionRadius(); // +0xdc

    uint32_t m_nFlags; // +0x04
    uint32_t m_nObjectId; // +0x08
    uint8_t pad0c[0x38];
    CVector m_vPosition; // +0x44
    uint8_t pad50[0x538];
    int32_t m_nCombatState; // +0x588
    CTargetHandle m_TargetHandle; // +0x58c

    int HasEffect(int nType);
    int GetEffectSubType(int nType);
};

struct CObjectManager {
    CCreature* GetCreatureById(const uint32_t* pId);
};

struct CAppManager {
    uint8_t pad00[0xa0];
    CObjectManager* m_pObjectManager;
};

extern CAppManager* g_pAppManager;
inline CObjectManager* GetObjectManager() { return g_pAppManager->m_pObjectManager; }

struct CCollisionResult {
    uint8_t pad00[0x50];
    uint32_t m_nObjectId; // +0x50
    uint8_t pad54[0x08];
    float m_fDistSq; // +0x5c

    void SetHitInfo(int a, CVector vContact, CVector vNormal, CVector vOtherPos, CVector vStartPos, int b, CVector vDir);
};

struct CArea {
    CCreature* GetFirstObject(int nType, uint32_t* pIter);
    CCreature* GetNextObject(int nType, uint32_t* pIter);

    int TestCreatureSweep(const CVector& vStart, const CVector& vEnd, int nUnused3, uint32_t nMoverId, int nUnused5, int nUnused6, uint32_t* pOutHitId, int nUnused8, CCollisionResult* pOutResult);
};

int CArea::TestCreatureSweep(const CVector& vStart, const CVector& vEnd, int nUnused3, uint32_t nMoverId, int nUnused5, int nUnused6, uint32_t* pOutHitId, int nUnused8, CCollisionResult* pOutResult) {
    CVector vMove;
    CVector vStartPos;
    CVector vOtherPos;
    CVector vDiff;
    float fHitT = 1.001f;
    uint32_t nIter;
    float fMoverRad;
    CCreature* pMover = GetObjectManager()->GetCreatureById(&nMoverId);
    if (pMover == NULL) {
        fMoverRad = 0.0f;
    } else {
        fMoverRad = pMover->GetCollisionRadius();
        if (pMover->HasEffect(9)) {
            return 1;
        }
        if (pMover->HasEffect(8)) {
            return 1;
        }
        if (pMover->GetEffectSubType(0x1b) != 2 && pMover->HasEffect(0x1b) && pMover->m_nCombatState != 0) {
            return 1;
        }
    }

    vDiff.x = 0.0f;
    vDiff.y = 0.0f;
    vDiff.z = 0.0f;
    vMove.x = vEnd.x - vStart.x;
    vMove.y = vEnd.y - vStart.y;
    float fBestT = 1.001f;
    CCreature* pBestHit = NULL;
    vStartPos = vStart;
    float fA;
    float fB;
    float fC;

    CCreature* pCurr = GetFirstObject(2, &nIter);
    while (pCurr != NULL) {
        if (nMoverId == pCurr->m_nObjectId || pCurr->HasEffect(9) || pCurr->HasEffect(8) || !pCurr->IsCollidable() || (pCurr->m_nFlags & 0x40)) {
            pCurr = GetNextObject(2, &nIter);
            continue;
        }
        if (pMover != NULL) {
            if (pMover->m_TargetHandle.GetId() == pCurr->m_nObjectId && pCurr->HasEffect(0x1b) && pCurr->GetEffectSubType(0x1b) != 2) {
                pCurr = GetNextObject(2, &nIter);
                continue;
            }
        }
        float fRad = pCurr->GetCollisionRadius();
        vOtherPos = pCurr->m_vPosition;
        vDiff = vStartPos - vOtherPos;
        vDiff.z = 0.0f;
        fA = vMove.x * vMove.x + vMove.y * vMove.y;
        fB = 2.0f * (vMove.x * vDiff.x + vMove.y * vDiff.y);
        float fSumRad = fRad + fMoverRad;
        fC = (vDiff.x * vDiff.x + vDiff.y * vDiff.y) - fSumRad * fSumRad;
        if (fC <= 0.0f) {
            if (pOutResult == NULL && pOutHitId == NULL) {
                return 0;
            }
            fBestT = 0.0f;
            pBestHit = pCurr;
            break;
        }
        if (fA != 0.0f && SolveQuadratic(fA, fB, fC, 1.01f, &fHitT)) {
            if (pOutResult == NULL && pOutHitId == NULL) {
                return 0;
            }
            if (fHitT < fBestT) {
                fBestT = fHitT;
                pBestHit = pCurr;
            }
        }
        pCurr = GetNextObject(2, &nIter);
    }

    if (pMover != NULL && !pMover->IsPlayerControlled()) {
        CCreature* pPlayer = GetFirstObject(5, &nIter);
        if (pPlayer != NULL) {
            if (pMover->m_TargetHandle.GetId() == pPlayer->m_nObjectId && pPlayer->HasEffect(0x1b) && pPlayer->GetEffectSubType(0x1b) != 2) {
                return 1;
            }
            float fRad = pPlayer->GetCollisionRadius();
            vOtherPos = pPlayer->m_vPosition;
            vDiff = vStartPos - vOtherPos;
            vDiff.z = 0.0f;
            fA = vMove.x * vMove.x + vMove.y * vMove.y;
            fB = 2.0f * (vMove.x * vDiff.x + vMove.y * vDiff.y);
            float fSumRad = fRad + fMoverRad;
            fC = (vDiff.x * vDiff.x + vDiff.y * vDiff.y) - fSumRad * fSumRad;
            if (fC <= 0.0f) {
                if (pOutResult == NULL && pOutHitId == NULL) {
                    return 0;
                }
                fBestT = 0.0f;
                pBestHit = pPlayer;
            } else if (fA != 0.0f && SolveQuadratic(fA, fB, fC, fHitT, &fHitT)) {
                if (pOutResult == NULL && pOutHitId == NULL) {
                    return 0;
                }
                if (fHitT < fBestT) {
                    fBestT = fHitT;
                    pBestHit = pPlayer;
                }
            }
        }
    }

    if (pBestHit != NULL) {
        if (pOutHitId != NULL) {
            *pOutHitId = pBestHit->m_nObjectId;
        }
        if (pOutResult != NULL) {
            vOtherPos = pBestHit->m_vPosition;
            vDiff = vStartPos - vOtherPos;
            vDiff.z = 0.0f;
            float fLen = VectorLength(&vDiff);
            vDiff /= fLen;
            fBestT *= fLen;
            pOutResult->m_nObjectId = pBestHit->m_nObjectId;
            float fRad = pBestHit->GetCollisionRadius();
            pOutResult->SetHitInfo(1, vOtherPos + vDiff * fRad, vDiff, vOtherPos, vStartPos, 1, vDiff);
            pOutResult->m_fDistSq = fBestT * fBestT;
        }
        return 0;
    }
    return 1;
}
