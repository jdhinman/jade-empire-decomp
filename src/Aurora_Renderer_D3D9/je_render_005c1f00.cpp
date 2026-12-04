// Function: je_render_005c1f00
// Address:  0x005c1f00 (1041 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:07:36.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1f00
/*
 * Notes:
 * Aurora Engine Cohen-Sutherland 3D line-segment vs. AABB intersection with exact hit-point output (`IntersectSegmentAABBWithPoint`) in `Aurora_Renderer_D3D9.cpp` (1,041 bytes, `__cdecl`, taking `pStart`, `pEnd`, `pBoxMin`, `pBoxMax`, and `CVector* pOutHit`). Directly parallels `IntersectSegmentAABB` (`0x005c2320`), using `ComputeOutcode` (`0x005c1e70`) to classify both endpoints into 6-bit region masks (`0x20=-X, 0x10=+X, 0x08=-Y, 0x04=+Y, 0x02=-Z, 0x01=+Z`).
 * 
 * Behavior & invariants: returns `-1` without modifying `*pOutHit` if `pStart` is already inside the box (`nCode1 == 0`); returns `0` without modifying `*pOutHit` on trivial rejection (`(nCode1 & nCode2) != 0`) or if all candidate entry faces miss. On a hit, writes the exact entry point onto `*pOutHit` (snapping the hit axis coordinate directly to `pBoxMin`/`pBoxMax` and writing the two interpolated tangential coordinates) and returns the face index `1..6`. Called by the swept-box/mesh collision path in `0x005a4040`. Compiler note: inline `(1.0f - t)` expressions (no named `u` local) and `t * pEnd->y + (1.0f - t) * pStart->y` on the `-Z` face with TU-local `ComputeOutcode` match all 366 instructions 100.00%.
 */

struct CVector {
    float x, y, z;
};

void __cdecl ComputeOutcode(const CVector* pPoint, const CVector* pBoxMin, const CVector* pBoxMax, unsigned char* pOutcode)
{
    *pOutcode = 0;
    if (pPoint->x < pBoxMin->x) *pOutcode |= 0x20;
    else if (pPoint->x > pBoxMax->x) *pOutcode |= 0x10;
    if (pPoint->y < pBoxMin->y) *pOutcode |= 0x08;
    else if (pPoint->y > pBoxMax->y) *pOutcode |= 0x04;
    if (pPoint->z < pBoxMin->z) *pOutcode |= 0x02;
    else if (pPoint->z > pBoxMax->z) *pOutcode |= 0x01;
}

int __cdecl IntersectSegmentAABBWithPoint(const CVector* pStart, const CVector* pEnd, const CVector* pBoxMin, const CVector* pBoxMax, CVector* pOutHit)
{
    unsigned char nCode1;
    ComputeOutcode(pStart, pBoxMin, pBoxMax, &nCode1);
    if (nCode1 == 0) return -1;
    unsigned char nCode2;
    ComputeOutcode(pEnd, pBoxMin, pBoxMax, &nCode2);
    if (nCode1 & nCode2) return 0;
    if (nCode1 & 0x20) {
        float t = (pBoxMin->x - pStart->x) / (pEnd->x - pStart->x);
        float y = (1.0f - t) * pStart->y + t * pEnd->y;
        float z = (1.0f - t) * pStart->z + t * pEnd->z;
        if (y >= pBoxMin->y && y <= pBoxMax->y && z >= pBoxMin->z && z <= pBoxMax->z) {
            pOutHit->x = pBoxMin->x;
            pOutHit->y = y;
            pOutHit->z = z;
            return 1;
        }
    } else if (nCode1 & 0x10) {
        float t = (pBoxMax->x - pStart->x) / (pEnd->x - pStart->x);
        float y = (1.0f - t) * pStart->y + t * pEnd->y;
        float z = (1.0f - t) * pStart->z + t * pEnd->z;
        if (y >= pBoxMin->y && y <= pBoxMax->y && z >= pBoxMin->z && z <= pBoxMax->z) {
            pOutHit->x = pBoxMax->x;
            pOutHit->y = y;
            pOutHit->z = z;
            return 2;
        }
    }
    if (nCode1 & 0x08) {
        float t = (pBoxMin->y - pStart->y) / (pEnd->y - pStart->y);
        float x = (1.0f - t) * pStart->x + t * pEnd->x;
        float z = (1.0f - t) * pStart->z + t * pEnd->z;
        if (x >= pBoxMin->x && x <= pBoxMax->x && z >= pBoxMin->z && z <= pBoxMax->z) {
            pOutHit->x = x;
            pOutHit->y = pBoxMin->y;
            pOutHit->z = z;
            return 3;
        }
    } else if (nCode1 & 0x04) {
        float t = (pBoxMax->y - pStart->y) / (pEnd->y - pStart->y);
        float x = (1.0f - t) * pStart->x + t * pEnd->x;
        float z = (1.0f - t) * pStart->z + t * pEnd->z;
        if (x >= pBoxMin->x && x <= pBoxMax->x && z >= pBoxMin->z && z <= pBoxMax->z) {
            pOutHit->x = x;
            pOutHit->y = pBoxMax->y;
            pOutHit->z = z;
            return 4;
        }
    }
    if (nCode1 & 0x02) {
        float t = (pBoxMin->z - pStart->z) / (pEnd->z - pStart->z);
        float x = (1.0f - t) * pStart->x + t * pEnd->x;
        float y = t * pEnd->y + (1.0f - t) * pStart->y;
        if (y >= pBoxMin->y && y <= pBoxMax->y && x >= pBoxMin->x && x <= pBoxMax->x) {
            pOutHit->x = x;
            pOutHit->y = y;
            pOutHit->z = pBoxMin->z;
            return 5;
        }
    } else if (nCode1 & 0x01) {
        float t = (pBoxMax->z - pStart->z) / (pEnd->z - pStart->z);
        float x = (1.0f - t) * pStart->x + t * pEnd->x;
        float y = (1.0f - t) * pStart->y + t * pEnd->y;
        if (y >= pBoxMin->y && y <= pBoxMax->y && x >= pBoxMin->x && x <= pBoxMax->x) {
            pOutHit->x = x;
            pOutHit->y = y;
            pOutHit->z = pBoxMax->z;
            return 6;
        }
    }
    return 0;
}
