// Function: je_game_004128c0
// Address:  0x004128c0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:43.822Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004128c0
/*
 * Notes:
 * BioWare Aurora Engine 2D line intersection helper `CGeometry2D::IntersectLines2D(CVector3 vOrigin1, CVector3 vDir1, CVector3 vOrigin2, CVector3 vDir2, CVector3* pOutPoint)` (165 bytes, `__thiscall`, `ret 0x34`).
 * 
 * Role & Subsystem:
 * Computes the 2D XY-plane intersection point of two infinite lines specified in parametric form (`vOrigin1 + t*vDir1` and `vOrigin2 + s*vDir2`), writing the resulting `(x, y)` coordinates to `pOutPoint` and returning `1` on intersection or `0` if the lines are parallel.
 * 
 * Parameters & Key Struct Offsets:
 * - `vOrigin1` (`[esp+0x04]`, 12 B), `vDir1` (`[esp+0x10]`, 12 B): First line origin and direction vector (`x, y, z`; `z` ignored).
 * - `vOrigin2` (`[esp+0x1C]`, 12 B), `vDir2` (`[esp+0x28]`, 12 B): Second line origin and direction vector (`x, y, z`; `z` ignored).
 * - `pOutPoint` (`[esp+0x34]`): Output vector receiving `pOutPoint->x` (`+0x00`) and `pOutPoint->y` (`+0x04`); `z` is left unmodified.
 * 
 * Algorithm & Side Effects:
 * 1. Converts line 1 to slope-intercept form: if `vDir1.x != 0.0f`, `fSlope1 = vDir1.y / vDir1.x` and `fIntercept1 = vOrigin1.y - vOrigin1.x * fSlope1`; otherwise sets `fSlope1 = FLT_MAX` (`0x7F7FFFFF`) and `fIntercept1 = -FLT_MAX` (`0xFF7FFFFF`).
 * 2. Converts line 2 identically into `(fSlope2, fIntercept2)`.
 * 3. If `fSlope1 == fSlope2`, clears the x87 stack and returns `0` (parallel/coincident lines).
 * 4. Otherwise computes `fX = (fIntercept2 - fIntercept1) / (fSlope1 - fSlope2)`, stores `pOutPoint->x = fX` and `pOutPoint->y = fX * fSlope1 + fIntercept1`, and returns `1`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` keeps all four floats (`fSlope1`, `fIntercept1`, `fSlope2`, `fIntercept2`) entirely on the x87 register stack with zero stack frame allocation, using `fucompp; fnstsw ax; test ah, 0x44; jnp` for exact float equality checks.
 */

struct CVector3
{
    float x;
    float y;
    float z;
};

class CGeometry2D
{
public:
    int IntersectLines2D(CVector3 vOrigin1, CVector3 vDir1, CVector3 vOrigin2, CVector3 vDir2, CVector3* pOutPoint);
};

int CGeometry2D::IntersectLines2D(CVector3 vOrigin1, CVector3 vDir1, CVector3 vOrigin2, CVector3 vDir2, CVector3* pOutPoint)
{
    float fSlope1;
    float fIntercept1;
    if (vDir1.x != 0.0f)
    {
        fSlope1 = vDir1.y / vDir1.x;
        fIntercept1 = vOrigin1.y - vOrigin1.x * fSlope1;
    }
    else
    {
        fSlope1 = 3.402823466e+38f;
        fIntercept1 = -3.402823466e+38f;
    }

    float fSlope2;
    float fIntercept2;
    if (vDir2.x != 0.0f)
    {
        fSlope2 = vDir2.y / vDir2.x;
        fIntercept2 = vOrigin2.y - vOrigin2.x * fSlope2;
    }
    else
    {
        fSlope2 = 3.402823466e+38f;
        fIntercept2 = -3.402823466e+38f;
    }

    if (fSlope1 != fSlope2)
    {
        float fX = (fIntercept2 - fIntercept1) / (fSlope1 - fSlope2);
        pOutPoint->x = fX;
        pOutPoint->y = fX * fSlope1 + fIntercept1;
        return 1;
    }

    return 0;
}
