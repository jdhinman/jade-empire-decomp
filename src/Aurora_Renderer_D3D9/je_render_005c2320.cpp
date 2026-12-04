// Function: je_render_005c2320
// Address:  0x005c2320 (868 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:59:00.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2320
/*
 * Notes:
 * Aurora Engine Cohen-Sutherland 3D line-segment vs. AABB intersection test (`IntersectSegmentAABB`) in `Aurora_Renderer_D3D9.cpp` (868 bytes, `__cdecl`, taking `pStart`, `pEnd`, `pBoxMin`, `pBoxMax`). Computes 6-bit spatial outcodes via `ComputeOutcode` (`0x005c1e70`): bit `0x20` (`x < min.x`), `0x10` (`x > max.x`), `0x08` (`y < min.y`), `0x04` (`y > max.y`), `0x02` (`z < min.z`), and `0x01` (`z > max.z`).
 * 
 * Return codes & invariants: returns `-1` if `pStart` is already inside `[pBoxMin, pBoxMax]` (`nCode1 == 0`); returns `0` immediately on trivial rejection (`(nCode1 & nCode2) != 0`) when both endpoints lie outside the same slab plane. Otherwise tests up to three candidate entry faces (one per mutually-exclusive `if / else if` axis pair: `-X`/`+X`, `-Y`/`+Y`, `-Z`/`+Z`), interpolating the remaining two coordinates via `u = 1.0f - t; c = u * pStart + t * pEnd` and returning the hit face index `1..6` (`1=-X, 2=+X, 3=-Y, 4=+Y, 5=-Z, 6=+Z`), or `0` if the segment misses all candidate faces. Called by AABB tree walkers (`0x005a4040`, `0x005a4670`) and visibility/collision queries (`0x00467910`, `0x00614650`, `0x00615c30`, `0x006174c0`). Compiler note: defining `ComputeOutcode` in the same TU lets MSVC 7.1 resolve the `ebx`/`ebp` tie-break between `pBoxMax` and `pBoxMin` cleanly.
 */

struct CVector {
    float x, y, z;
};

void __cdecl ComputeOutcode(const CVector* pPoint, const CVector* pBoxMin, const CVector* pBoxMax, unsigned char* pOutcode)
{
    unsigned char nCode = 0;
    if (pPoint->x < pBoxMin->x) nCode |= 0x20;
    else if (pPoint->x > pBoxMax->x) nCode |= 0x10;
    if (pPoint->y < pBoxMin->y) nCode |= 0x08;
    else if (pPoint->y > pBoxMax->y) nCode |= 0x04;
    if (pPoint->z < pBoxMin->z) nCode |= 0x02;
    else if (pPoint->z > pBoxMax->z) nCode |= 0x01;
    *pOutcode = nCode;
}

int __cdecl IntersectSegmentAABB(const CVector* pStart, const CVector* pEnd, const CVector* pBoxMin, const CVector* pBoxMax)
{
    unsigned char nCode1;
    ComputeOutcode(pStart, pBoxMin, pBoxMax, &nCode1);
    if (nCode1 == 0) return -1;
    unsigned char nCode2;
    ComputeOutcode(pEnd, pBoxMin, pBoxMax, &nCode2);
    if (nCode1 & nCode2) return 0;
    if (nCode1 & 0x20) {
        float t = (pBoxMin->x - pStart->x) / (pEnd->x - pStart->x);
        float u = 1.0f - t;
        float y = u * pStart->y + t * pEnd->y;
        float z = u * pStart->z + t * pEnd->z;
        if (y >= pBoxMin->y && y <= pBoxMax->y && z >= pBoxMin->z && z <= pBoxMax->z) return 1;
    } else if (nCode1 & 0x10) {
        float t = (pBoxMax->x - pStart->x) / (pEnd->x - pStart->x);
        float u = 1.0f - t;
        float y = u * pStart->y + t * pEnd->y;
        float z = u * pStart->z + t * pEnd->z;
        if (y >= pBoxMin->y && y <= pBoxMax->y && z >= pBoxMin->z && z <= pBoxMax->z) return 2;
    }
    if (nCode1 & 0x08) {
        float t = (pBoxMin->y - pStart->y) / (pEnd->y - pStart->y);
        float u = 1.0f - t;
        float x = u * pStart->x + t * pEnd->x;
        float z = u * pStart->z + t * pEnd->z;
        if (x >= pBoxMin->x && x <= pBoxMax->x && z >= pBoxMin->z && z <= pBoxMax->z) return 3;
    } else if (nCode1 & 0x04) {
        float t = (pBoxMax->y - pStart->y) / (pEnd->y - pStart->y);
        float u = 1.0f - t;
        float x = u * pStart->x + t * pEnd->x;
        float z = u * pStart->z + t * pEnd->z;
        if (x >= pBoxMin->x && x <= pBoxMax->x && z >= pBoxMin->z && z <= pBoxMax->z) return 4;
    }
    if (nCode1 & 0x02) {
        float t = (pBoxMin->z - pStart->z) / (pEnd->z - pStart->z);
        float u = 1.0f - t;
        float x = u * pStart->x + t * pEnd->x;
        float y = u * pStart->y + t * pEnd->y;
        if (y >= pBoxMin->y && y <= pBoxMax->y && x >= pBoxMin->x && x <= pBoxMax->x) return 5;
    } else if (nCode1 & 0x01) {
        float t = (pBoxMax->z - pStart->z) / (pEnd->z - pStart->z);
        float u = 1.0f - t;
        float x = u * pStart->x + t * pEnd->x;
        float y = u * pStart->y + t * pEnd->y;
        if (y >= pBoxMin->y && y <= pBoxMax->y && x >= pBoxMin->x && x <= pBoxMax->x) return 6;
    }
    return 0;
}
