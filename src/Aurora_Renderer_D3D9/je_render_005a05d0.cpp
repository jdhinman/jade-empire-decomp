// Function: je_render_005a05d0
// Address:  0x005a05d0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:10:33.248Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a05d0
/*
 * Notes:
 * CCollisionShape::GetBounds returns the minimum and maximum bounding box corners for a collision shape when its bounds are non-degenerate and its threshold parameter is at least 0.001 (not less than 0.001).
 * 
 * Parameters: CVector3* pOutMin (output minimum corner), CVector3* pOutMax (output maximum corner), int nArg3, int nArg4 (unused interface parameters, 0x10-byte callee cleanup). Returns 2 when bounds are copied, or 0 otherwise.
 * 
 * Key fields on CCollisionShape: m_pBounds (+0x04, SShapeBounds* containing CVector3 m_vMin at +0x48 and CVector3 m_vMax at +0x54) and float m_fThreshold (+0x6C).
 * 
 * Algorithm: Calls __cdecl CompareVectors(&m_pBounds->m_vMin, &m_pBounds->m_vMax). If it returns 0 (bounds are distinct/valid) and !(m_fThreshold < 0.001) (double-precision comparison), copies m_vMin into *pOutMin and m_vMax into *pOutMax and returns 2. Otherwise returns 0.
 * 
 * Compiler codegen details: MSVC 7.1 promotes m_fThreshold against the 64-bit double literal 0.001 via fld/fcomp QWORD PTR/fnstsw ax/test ah, 0x5/jnp, caches &m_vMin (edi) and &m_vMax (esi) across the call, and tail-duplicates the pop/ret 0x10 epilogue.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct SShapeBounds {
    int m_nPad0[18];
    CVector3 m_vMin;
    CVector3 m_vMax;
};

extern "C" int CompareVectors(const CVector3* pA, const CVector3* pB);

class CCollisionShape {
public:
    int m_nPad0;
    SShapeBounds* m_pBounds;
    int m_nPad8[25];
    float m_fThreshold;

    int GetBounds(CVector3* pOutMin, CVector3* pOutMax, int nArg3, int nArg4);
};

int CCollisionShape::GetBounds(CVector3* pOutMin, CVector3* pOutMax, int nArg3, int nArg4) {
    CVector3* pMax = &m_pBounds->m_vMax;
    CVector3* pMin = &m_pBounds->m_vMin;
    if (CompareVectors(pMin, pMax) == 0 && !(m_fThreshold < 0.001)) {
        *pOutMin = *pMin;
        *pOutMax = *pMax;
        return 2;
    }
    return 0;
}
