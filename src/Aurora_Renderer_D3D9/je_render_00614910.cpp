// Function: je_render_00614910
// Address:  0x00614910 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:29:23.435Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614910
/*
 * Notes:
 * IsBoxOutsideFrustum performs temporal-coherence frustum culling for an axis-aligned bounding box in the Aurora D3D9 renderer, testing frustum planes starting from the last rejecting plane index stored in g_nLastRejectPlane.
 * 
 * Parameters: const SBBox* pBox (bounding box with m_vMin at +0x54 and m_vMax at +0x60) and const SFrustum* pFrustum (m_pPlanes 16-byte SPlane array at +0x00, m_nPlaneCount at +0x04).
 * 
 * Algorithm: loops i from 0 while i < pFrustum->m_nPlaneCount, computing nPlaneIdx = (g_nLastRejectPlane + i) % pFrustum->m_nPlaneCount and calling ComputeBoxPlaneDistance(pBox->m_vMin, pBox->m_vMax, &pFrustum->m_pPlanes[nPlaneIdx]). If the returned float distance is strictly greater than 0.0f (box fully outside that half-space), caches i into g_nLastRejectPlane and returns 1. If the box passes all planes, returns 0.
 * 
 * Under MSVC 7.1 /O2, hoisting &pBox->m_vMin into ebp and &pBox->m_vMax into ebx before the loop and testing > 0.0f via fcomp 0.0f / fnstsw / test ah, 0x41 / je matches all 46 instructions including loop alignment with zero stack delta.
 */

struct SPlane {
    float a;
    float b;
    float c;
    float d;
};

struct SFrustum {
    SPlane* m_pPlanes;
    int m_nPlaneCount;
};

struct SBBox {
    int m_nPad0[21];
    float m_vMin[3];
    float m_vMax[3];
};

extern int g_nLastRejectPlane;

extern "C" float ComputeBoxPlaneDistance(const float* pMin, const float* pMax, const SPlane* pPlane);

int IsBoxOutsideFrustum(const SBBox* pBox, const SFrustum* pFrustum) {
    for (int i = 0; i < pFrustum->m_nPlaneCount; ++i) {
        int nPlaneIdx = (g_nLastRejectPlane + i) % pFrustum->m_nPlaneCount;
        if (ComputeBoxPlaneDistance(pBox->m_vMin, pBox->m_vMax, &pFrustum->m_pPlanes[nPlaneIdx]) > 0.0f) {
            g_nLastRejectPlane = i;
            return 1;
        }
    }
    return 0;
}
