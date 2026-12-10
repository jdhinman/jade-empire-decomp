// Function: je_crt_004ed540
// Address:  0x004ed540 (388 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:05:32.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ed540
/*
 * Notes:
 * CCreatureObject::UpdateStuckRecovery monitors consecutive blocked movement ticks and attempts progressively wider walkmesh recovery searches to unstick a trapped creature. Parameters: implicit this pointer in ecx and boolean flag bIsStuck (__thiscall, ret 0x4). If bIsStuck is 0, it resets m_nStuckCounter (+0x1274) and m_bLongStuck (+0x1278) to 0 and returns. When stuck and not yet in long-stuck mode, ticks < 30 merely increment m_nStuckCounter; ticks 30..59, 60..119, and 120..239 scale virtual GetBoundingRadius() (+0xdc) by 1x, 2x, and 5x respectively (aborting if <= 0.0f and clamping to >= 1.0f), while >= 240 enters long-stuck mode with search radius 1000.0f. Once in long-stuck mode, searches run except when m_nStuckCounter % 60 == 0. On each search it constructs a CPathQueryResult (0x40f6e0) with m_nQueryType = 3, queries FindNearestValidLocation (0x4d8180) and HasValidResult (0x4106b0), and on success teleports via TeleportToPosition (0x4c6be0) and clears both stuck fields.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct CPathQueryResult {
    unsigned int m_pad00[24];
    int m_nQueryType;
    unsigned int m_pad64[2];

    CPathQueryResult();
    int HasValidResult();
};

struct CWalkParams {
    int m_nDummy;
};

struct CCreatureObject {
    virtual void VFunc00() = 0; virtual void VFunc04() = 0; virtual void VFunc08() = 0; virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0; virtual void VFunc14() = 0; virtual void VFunc18() = 0; virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0; virtual void VFunc24() = 0; virtual void VFunc28() = 0; virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0; virtual void VFunc34() = 0; virtual void VFunc38() = 0; virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0; virtual void VFunc44() = 0; virtual void VFunc48() = 0; virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0; virtual void VFunc54() = 0; virtual void VFunc58() = 0; virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0; virtual void VFunc64() = 0; virtual void VFunc68() = 0; virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0; virtual void VFunc74() = 0; virtual void VFunc78() = 0; virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0; virtual void VFunc84() = 0; virtual void VFunc88() = 0; virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0; virtual void VFunc94() = 0; virtual void VFunc98() = 0; virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0; virtual void VFuncA4() = 0; virtual void VFuncA8() = 0; virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0; virtual void VFuncB4() = 0; virtual void VFuncB8() = 0; virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0; virtual void VFuncC4() = 0; virtual void VFuncC8() = 0; virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0; virtual void VFuncD4() = 0; virtual void VFuncD8() = 0;
    virtual float GetBoundingRadius() = 0;

    unsigned int m_pad04[16];
    SVector3 m_vPosition;
    unsigned int m_pad50[236];
    CWalkParams m_cWalkParams;
    unsigned int m_pad404[924];
    int m_nStuckCounter;
    int m_bLongStuck;

    CPathQueryResult* FindNearestValidLocation(SVector3 vOrigin, float fRadius, CWalkParams* pParams, int nFlags, SVector3* pOutPos, CPathQueryResult* pResult, int a, int b, int c);
    void TeleportToPosition(SVector3* pNewPos, int bSnap);
    void UpdateStuckRecovery(int bIsStuck);
};

void CCreatureObject::UpdateStuckRecovery(int bIsStuck) {
    if (bIsStuck != 0) {
        float fSearchRadius = 0.0f;
        if (m_bLongStuck == 0) {
            if (m_nStuckCounter >= 30) {
                if (m_nStuckCounter < 60) {
                    fSearchRadius = GetBoundingRadius();
                } else if (m_nStuckCounter < 120) {
                    fSearchRadius = GetBoundingRadius() * 2.0f;
                } else if (m_nStuckCounter < 240) {
                    fSearchRadius = GetBoundingRadius() * 5.0f;
                } else {
                    m_bLongStuck = 1;
                    fSearchRadius = 1000.0f;
                }
            }
        } else {
            if (m_nStuckCounter % 60 != 0) {
                fSearchRadius = 1000.0f;
            }
        }
        if (fSearchRadius > 0.0f) {
            if (!(fSearchRadius > 1.0f)) {
                fSearchRadius = 1.0f;
            }
            CPathQueryResult cResult;
            cResult.m_nQueryType = 3;
            SVector3 vSafePos;
            vSafePos.x = 0.0f;
            vSafePos.y = 0.0f;
            vSafePos.z = 0.0f;
            if (FindNearestValidLocation(m_vPosition, fSearchRadius, &m_cWalkParams, 0, &vSafePos, &cResult, 1, 1, 1)->HasValidResult() != 0) {
                TeleportToPosition(&vSafePos, 1);
                goto ResetStuck;
            }
        }
        ++m_nStuckCounter;
        return;
    }
ResetStuck:
    m_nStuckCounter = 0;
    m_bLongStuck = 0;
}
