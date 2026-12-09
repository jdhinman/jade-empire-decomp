// Function: je_crt_0040f770
// Address:  0x0040f770 (844 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:23:41.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040f770
/*
 * Notes:
 * CTriggerCollision::TestSegmentAgainstTriggers tests a 3D movement segment (*pStart to *pEnd) for entity oidObject against all active area triggers (object type 4) in the current CGameWorld area, recording hit data in pOutResult and returning 1 if clear or 0 if blocked.
 * 
 * Parameters & Struct Offsets:
 * - pStart, pEnd (const GameVec3*): segment endpoints; oidObject (CObjectId, 4B by value) whose address is passed to permission queries.
 * - pOutResult (CCollisionResult*): receives hit vectors/flags via SetHitData and hit distance at m_fHitDist (+0x5c).
 * - g_pApp->m_pWorld (+0xa0) -> m_oidArea (+0x11c) decodes the active area index using global object-ID mask/shift constants.
 * - CTriggerObject: m_oid (+0x08, tested against g_nObjIdDeletedFlag) and 2D AABB m_fMinX (+0x1a4), m_fMaxX (+0x1a8), m_fMinY (+0x1ac), m_fMaxY (+0x1b0).
 * 
 * Algorithm & Edge Cases:
 * - Computes an XY AABB around the segment padded by +/-1.0f for broad-phase rejection, skipping deleted triggers, AABB misses, and triggers permitting both exit and entry.
 * - On IntersectSegment hit, calls ContainsPoint(pStart) to enforce bBlockOut when starting inside or bBlockIn when starting outside.
 * - Negates vNormal when its dot product with (*pStart - vHitPos) is negative, writes pOutResult, sets m_fHitDist = VectorLength(vHitPos - *pStart), and clears bClear. Continues scanning all triggers so the last blocking trigger wins.
 * 
 * Codegen Notes:
 * - Declaring bClear before pWorld matches prologue spills at [esp+0x18]/[esp+0x1c].
 * - Passing VectorSubtract temporaries by const reference to inline VectorDot (z, y, x order) and VectorLength avoids stack copies, and (bInside && bBlockOut) || (!bInside && bBlockIn) matches the exact branch layout and esi/edi coloring across the 0x60 frame.
 */

#include "je_common.h"

extern uint32_t g_nObjIdFlagMask;
extern uint32_t g_nObjIdHighMask;
extern uint32_t g_nObjIdHighShift;
extern uint32_t g_nObjIdLowMask;
extern uint32_t g_nObjIdLowShift;
extern uint32_t g_nObjIdDeletedFlag;

struct GameVec3 {
    float x, y, z;

    inline GameVec3() {}
    inline GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    inline GameVec3 operator-() const {
        return GameVec3(-x, -y, -z);
    }
};

extern "C" GameVec3 __cdecl VectorSubtract(const GameVec3& a, const GameVec3& b);
extern "C" float __cdecl VectorLength(const GameVec3& v);
static inline float VectorDot(const GameVec3& a, const GameVec3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

struct CObjectId {
    uint32_t m_id;

    inline uint32_t GetAreaIndex() const {
        if (m_id & g_nObjIdFlagMask) {
            return (m_id & g_nObjIdHighMask) >> g_nObjIdHighShift;
        }
        return (m_id & g_nObjIdLowMask) >> g_nObjIdLowShift;
    }
};

class CTriggerObject {
public:
    uint8_t m_pad00[0x8];
    CObjectId m_oid;
    uint8_t m_pad0c[0x198];
    float m_fMinX;
    float m_fMaxX;
    float m_fMinY;
    float m_fMaxY;

    int CanObjectExit(CObjectId* pOid);
    int CanObjectEnter(CObjectId* pOid);
    int IntersectSegment(const GameVec3* pStart, const GameVec3* pEnd, GameVec3* pOutHitPos, GameVec3* pOutNormal);
    int ContainsPoint(const GameVec3* pPoint);
};

class CGameWorld {
public:
    uint8_t m_pad00[0x11c];
    CObjectId m_oidArea;

    uint32_t GetAreaObjectCount(uint32_t nAreaIndex, int nObjType);
    CTriggerObject* GetAreaObjectByIndex(uint32_t nAreaIndex, int nObjType, uint32_t nIndex);
};

struct CAppBase {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CAppBase* g_pApp;

class CCollisionResult {
public:
    uint8_t m_pad00[0x5c];
    float m_fHitDist;

    void SetHitData(int bFlag1, GameVec3 vPos1, GameVec3 vNorm1, GameVec3 vStart, GameVec3 vPos2, int bFlag2, GameVec3 vNorm2);
};

class CTriggerCollision {
public:
    int TestSegmentAgainstTriggers(const GameVec3* pStart, const GameVec3* pEnd, CObjectId oidObject, CCollisionResult* pOutResult);
};

int CTriggerCollision::TestSegmentAgainstTriggers(const GameVec3* pStart, const GameVec3* pEnd, CObjectId oidObject, CCollisionResult* pOutResult) {
    int bClear = 1;
    CGameWorld* pWorld = g_pApp->m_pWorld;
    uint32_t nAreaIdx = pWorld->m_oidArea.GetAreaIndex();

    float fMinX = (pStart->x < pEnd->x ? pStart->x : pEnd->x) - 1.0f;
    float fMaxX = (pStart->x > pEnd->x ? pStart->x : pEnd->x) + 1.0f;
    float fMinY = (pStart->y < pEnd->y ? pStart->y : pEnd->y) - 1.0f;
    float fMaxY = (pStart->y > pEnd->y ? pStart->y : pEnd->y) + 1.0f;

    GameVec3 vHitPos(0.0f, 0.0f, 0.0f);
    GameVec3 vNormal(0.0f, 0.0f, 0.0f);

    uint32_t nCount = pWorld->GetAreaObjectCount(nAreaIdx, 4);
    for (uint32_t i = 0; i < nCount; ++i) {
        CTriggerObject* pTrig = pWorld->GetAreaObjectByIndex(nAreaIdx, 4, i);
        if (pTrig->m_oid.m_id & g_nObjIdDeletedFlag) {
            continue;
        }
        if (fMaxX < pTrig->m_fMinX) {
            continue;
        }
        if (pTrig->m_fMaxX < fMinX) {
            continue;
        }
        if (fMaxY < pTrig->m_fMinY) {
            continue;
        }
        if (pTrig->m_fMaxY < fMinY) {
            continue;
        }

        int bBlockOut = !pTrig->CanObjectExit(&oidObject);
        int bBlockIn = !pTrig->CanObjectEnter(&oidObject);
        if (!bBlockOut && !bBlockIn) {
            continue;
        }

        if (!pTrig->IntersectSegment(pStart, pEnd, &vHitPos, &vNormal)) {
            continue;
        }

        int bInside = pTrig->ContainsPoint(pStart);
        if ((bInside && bBlockOut) || (!bInside && bBlockIn)) {
            if (VectorDot(vNormal, VectorSubtract(*pStart, vHitPos)) < 0.0f) {
                vNormal = -vNormal;
            }
            pOutResult->SetHitData(1, vHitPos, vNormal, *pStart, vHitPos, 1, vNormal);
            pOutResult->m_fHitDist = VectorLength(VectorSubtract(vHitPos, *pStart));
            bClear = 0;
        }
    }

    return bClear;
}
