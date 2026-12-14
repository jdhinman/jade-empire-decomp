// Function: je_render_005c43b0
// Address:  0x005c43b0 (437 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:25:14.275Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c43b0
/*
 * Notes:
 * Computes the component-wise maximum Vector3 (axis-aligned bounding box upper corner) over a dynamic array of 3D points in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters & Struct Layout:
 * - rPoints (const CVectorArray&): Reference to an Aurora array container with Vector3* m_pElements at offset +0x0 and int m_nCount at offset +0x4.
 * - Return value (Vector3 by value, via hidden cdecl sret pointer): The maximum (x, y, z) coordinates across all elements in rPoints.
 * 
 * Algorithm & Side Effects:
 * - Initializes the running accumulator vMax from rPoints[0] (assumes rPoints.m_nCount >= 1 and m_pElements != NULL).
 * - Iterates i from 0 to rPoints.m_nCount - 1, updating each component via (vMax.c > rPoints[i].c) ? vMax.c : rPoints[i].c.
 * - No global state or input buffer mutations occur; the result is written directly to the caller-supplied return buffer.
 * 
 * Edge Cases & Invariants:
 * - Because rPoints[0] is dereferenced unconditionally before checking m_nCount, passing an empty array with a null buffer will fault.
 * - Using strict greater-than (vMax.c > elem.c) with x87 fcomp + test ah, 0x41 + je preserves MSVC's exact NaN/equality branch sense.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2) automatically 4x-unrolls the single indexed loop into a main loop (stride 0x30 bytes, 4 Vector3 elements per iteration) with trip count ((m_nCount - 4) >> 2) + 1 when m_nCount >= 4, followed by a 1x scalar remainder loop (stride 0x0c bytes).
 */

#include "je_common.h"

struct CVectorArray {
    Vector3* m_pElements;
    int m_nCount;

    const Vector3& operator[](int nIndex) const {
        return m_pElements[nIndex];
    }
};

static inline float MaxFloat(const float& fA, const float& fB) {
    return (fA > fB) ? fA : fB;
}

Vector3 ComputePointCloudMaxBounds(const CVectorArray& rPoints) {
    Vector3 vMax = rPoints[0];
    for (int i = 0; i < rPoints.m_nCount; i++) {
        vMax.x = MaxFloat(vMax.x, rPoints[i].x);
        vMax.y = MaxFloat(vMax.y, rPoints[i].y);
        vMax.z = MaxFloat(vMax.z, rPoints[i].z);
    }
    return vMax;
}
