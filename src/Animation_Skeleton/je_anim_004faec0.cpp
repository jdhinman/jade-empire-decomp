// Function: je_anim_004faec0
// Address:  0x004faec0 (389 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:50:59.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004faec0
/*
 * Notes:
 * CTriggerRegion::GetClosestEdgeVertex finds the closed polygon edge of a trigger region closest to the controlled creature and returns the endpoint vertex of that edge whose distance from the creature is greater or equal.
 * 
 * Parameters: int nUnused (unused 4-byte parameter, plus hidden CVector3* sret buffer at [esp+0x48] for 12-byte value return with ret 8).
 * 
 * Key globals and fields: g_pAppManager->GetClientExoApp() (+0xA0) retrieves the controlled creature via GetControlledCreature(), with m_vPosition at +0x44 and m_vOrientation at +0x50. CTriggerRegion stores m_pVertices at +0x19C (12-byte CVector3 array) and m_nVertexCount at +0x1A0.
 * 
 * Algorithm: Calls VectorNormalize on m_vOrientation (discarding the temporary), snapshots vPlayerPos = m_vPosition, initializes fBestDist = FLT_MAX (0x7F7FFFFF) and nBestA = nBestB = 0, then loops i = 0..m_nVertexCount-1 with wrap-around nNext = (i != m_nVertexCount - 1) ? i + 1 : 0, calling PointToSegmentDist(&vPlayerPos, &pVerts[i], &pVerts[nNext], 0) to track the closest edge (nBestA, nBestB). Compares fabsf(VectorMagnitude(vPlayerPos - pVerts[nBestA])) <= fabsf(VectorMagnitude(vPlayerPos - pVerts[nBestB])), returning pVerts[nBestB] or pVerts[nBestA].
 * 
 * Edge cases & codegen: If m_nVertexCount <= 0, jle skips the loop and pVerts[0] is returned. MSVC 7.1 (/O2 /G7) allocates a 0x34-byte frame reusing the dead VectorNormalize temporary for the second subtraction and nBestA's slot for the first fabsf spill, with consistent GetClientExoApp() calls locking nBestA (-0x28) and nBestB (-0x2C) under /G7 loop updates.
 */

#include <math.h>

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern "C" CVector3 VectorNormalize(const CVector3* pIn);
extern "C" float PointToSegmentDist(const CVector3* pPoint, const CVector3* pSegA, const CVector3* pSegB, CVector3* pOutClosest);
extern "C" float VectorMagnitude(const CVector3& vVec);

struct CControlledCreature {
    int m_nPad0[17];
    CVector3 m_vPosition;
    CVector3 m_vOrientation;
};

class CClientExoApp {
public:
    CControlledCreature* GetControlledCreature();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CTriggerRegion {
public:
    int m_nPad0[103];
    CVector3* m_pVertices;
    int m_nVertexCount;

    CVector3 GetClosestEdgeVertex(int nUnused);
};

CVector3 CTriggerRegion::GetClosestEdgeVertex(int nUnused) {
    CVector3* pVerts = m_pVertices;
    VectorNormalize(&g_pAppManager->GetClientExoApp()->GetControlledCreature()->m_vOrientation);
    CVector3 vPlayerPos = g_pAppManager->GetClientExoApp()->GetControlledCreature()->m_vPosition;

    float fBestDist = 3.402823466e+38f;
    int nBestA = 0;
    int nBestB = 0;
    for (int i = 0; i < m_nVertexCount; ++i) {
        int nNext;
        if (i != m_nVertexCount - 1) {
            nNext = i + 1;
        } else {
            nNext = 0;
        }
        float fDist = PointToSegmentDist(&vPlayerPos, &pVerts[i], &pVerts[nNext], 0);
        if (fDist < fBestDist) {
            fBestDist = fDist;
            nBestA = i;
            nBestB = nNext;
        }
    }

    CVector3 vRes;
    if (fabsf(VectorMagnitude(vPlayerPos - pVerts[nBestA])) <= fabsf(VectorMagnitude(vPlayerPos - pVerts[nBestB]))) {
        vRes = pVerts[nBestB];
    } else {
        vRes = pVerts[nBestA];
    }
    return vRes;
}
