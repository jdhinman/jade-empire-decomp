// Function: je_render_005b7ca0
// Address:  0x005b7ca0 (264 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:21:33.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b7ca0
/*
 * Notes:
 * PruneRedundantPathKeys is a `__cdecl` geometry/keyframe optimization helper that removes interior redundant entries from a dynamic `CPathKeyArray` (`m_pData` at offset +0x00, `m_nCount` at offset +0x04), where each `CPathKeyNode` element has stride 0x38 (56 bytes) and stores a 3D `CFloatVec3` position at offset +0x04.
 * 
 * The function iterates backward over interior elements (`for (int32_t i = pKeys->m_nCount - 2; i > 0; --i)`) so that deleting an entry does not invalidate unvisited lower indices, while always preserving the endpoints at index 0 and `m_nCount - 1`. At each interior index `i`, it reads the preceding, current, and succeeding 3D positions (`vPrev`, `vCur`, `vNext`), computes the vector deltas `vCur - vPrev` and `vNext - vCur`, and evaluates their Euclidean lengths via `VectorMagnitude` (0x005c09a0). If both segment lengths are strictly less than `0.0001f` (0x007073f0), the node is treated as a duplicate/degenerate stationary key and removed in place via `CPathKeyArray::RemoveAt(i)` (0x005b75a0).
 * 
 * Under MSVC 7.1 `/O2`, defining an explicit elementwise copy constructor on `CFloatVec3` alongside constructor-return RVO in `operator-` produces the exact 0x3c-byte stack frame: `vPrev.x` and `vPrev.y` stay live on the x87 stack while `vPrev.z` spills to `[esp+0x44]`, `edi` maintains the strength-reduced `i * 56` byte offset (`(i * 8 - i) << 3`, decremented by `0x38` per iteration), and all 82 instructions match byte-for-byte.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CFloatVec3(const CFloatVec3& o) : x(o.x), y(o.y), z(o.z) {}

    CFloatVec3 operator-(const CFloatVec3& rhs) const {
        return CFloatVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct CPathKeyNode {
    uint32_t m_nHeader;
    CFloatVec3 m_vPos;
    uint8_t m_pad10[0x28];
};

struct CPathKeyArray {
    CPathKeyNode* m_pData;
    int32_t m_nCount;

    void RemoveAt(int32_t nIndex);
};

extern "C" float __cdecl VectorMagnitude(const CFloatVec3& v);

void __cdecl PruneRedundantPathKeys(CPathKeyArray* pKeys) {
    for (int32_t i = pKeys->m_nCount - 2; i > 0; --i) {
        CFloatVec3 vPrev = pKeys->m_pData[i - 1].m_vPos;
        CFloatVec3 vCur = pKeys->m_pData[i].m_vPos;
        CFloatVec3 vNext = pKeys->m_pData[i + 1].m_vPos;

        if (VectorMagnitude(vCur - vPrev) < 0.0001f &&
            VectorMagnitude(vNext - vCur) < 0.0001f) {
            pKeys->RemoveAt(i);
        }
    }
}
