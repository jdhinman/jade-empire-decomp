// Function: je_render_005c4570
// Address:  0x005c4570 (437 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:25:40.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c4570
/*
 * Notes:
 * Computes the component-wise minimum Vector3 (axis-aligned bounding box lower corner) over a dynamic array of 3D points in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters & Struct Layout:
 * - rPoints (const CVectorArray&): Reference to an Aurora array container with Vector3* m_pElements at offset +0x0 and int m_nCount at offset +0x4.
 * - Return value (Vector3 by value, via hidden cdecl sret pointer): The minimum (x, y, z) coordinates across all elements in rPoints.
 * 
 * Algorithm & Side Effects:
 * - Initializes the running accumulator vMin from rPoints[0] (assumes rPoints.m_nCount >= 1 and m_pElements != NULL).
 * - Iterates i from 0 to rPoints.m_nCount - 1, updating each component via (vMin.c < rPoints[i].c) ? vMin.c : rPoints[i].c.
 * - Pure read-only reduction over the input buffer; writes the final Vector3 into the caller-supplied return buffer.
 * 
 * Edge Cases & Invariants:
 * - Dereferences rPoints[0] unconditionally before entering the loop, so callers must pass a non-empty array with a valid element pointer.
 * - Strict less-than (vMin.c < elem.c) emits x87 fcomp + fnstsw ax + test ah, 0x5 + jnp, matching the binary's exact NaN and equality branch behavior.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2) automatically 4x-unrolls the single indexed loop into a 4-element main loop (0x30 byte stride, trip count ((m_nCount - 4) >> 2) + 1 when m_nCount >= 4) followed by a 1-element scalar tail loop (0x0c byte stride).
 */

#include "je_common.h"

struct CVectorArray {
    Vector3* m_pElements;
    int m_nCount;

    const Vector3& operator[](int nIndex) const {
        return m_pElements[nIndex];
    }
};

static inline float MinFloat(const float& fA, const float& fB) {
    return (fA < fB) ? fA : fB;
}

Vector3 ComputePointCloudMinBounds(const CVectorArray& rPoints) {
    Vector3 vMin = rPoints[0];
    for (int i = 0; i < rPoints.m_nCount; i++) {
        vMin.x = MinFloat(vMin.x, rPoints[i].x);
        vMin.y = MinFloat(vMin.y, rPoints[i].y);
        vMin.z = MinFloat(vMin.z, rPoints[i].z);
    }
    return vMin;
}
