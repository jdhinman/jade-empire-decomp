// Function: je_render_005c42b0
// Address:  0x005c42b0 (250 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:41:23.446Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c42b0
/*
 * Notes:
 * ComputePerpendicularAxis computes a normalized 3D vector orthogonal to an input direction `pDir` by crossing `pDir` with whichever world basis axis (`g_vAxisX = (1,0,0)` or `g_vAxisY = (0,1,0)`) is less aligned with `pDir`, avoiding degeneracy when `pDir` is nearly collinear with one axis.
 * 
 * Parameters and global state:
 * - `pOut` (`SVec3*`, `[esp+0x4]`): destination vector receiving the normalized perpendicular axis (also returned in `EAX`).
 * - `pDir` (`const SVec3*`, `[esp+0x8]`): input 3D direction vector.
 * - `g_vAxisX` (`0x75d0cc`, `(1.0f, 0.0f, 0.0f)`) and `g_vAxisY` (`0x75d0d8`, `(0.0f, 1.0f, 0.0f)`): global basis vectors.
 * 
 * Algorithm and side effects:
 * 1. Computes the dot products `fDotX = Dot(g_vAxisX, *pDir)` and `fDotY = Dot(g_vAxisY, *pDir)`.
 * 2. Compares `fDotY * fDotY < fDotX * fDotX`. If `pDir` is more aligned with `g_vAxisX` (`fDotY^2 < fDotX^2`), computes `vCross = Cross(*pDir, g_vAxisY)`; otherwise computes `vCross = Cross(*pDir, g_vAxisX)`.
 * 3. Normalizes `vCross` into `pOut` via `NormalizeVec3(pOut, &vCross)` (`0x5c0b50`) and returns `pOut`. Assumes `pDir` is non-zero.
 * 
 * Compiler codegen notes:
 * - Keeping `fDotX` and `fDotY` on the x87 stack produces `fld st(1); fmul st, st(2); fld st(1); fmul st, st(2); fcompp; fnstsw ax; fstp st(0); test ah, 1; fstp st(0); jne`.
 * - Both branches share the final `fsubp st(1), st; push edx; fstp [esp+0x10]; call NormalizeVec3` tail (`0x5c4395`), with only the 12-byte local `SVec3 vCross` (`sub esp, 0xc`) on the stack.
 */

struct SVec3 {
    float x;
    float y;
    float z;
};

extern SVec3 g_vAxisX;
extern SVec3 g_vAxisY;

__declspec(noinline) void __cdecl NormalizeVec3(SVec3* pOut, const SVec3* pIn) {
    float fLenSq = pIn->x * pIn->x + pIn->y * pIn->y + pIn->z * pIn->z;
    if (fLenSq > 0.0f) {
        pOut->x = pIn->x / fLenSq;
        pOut->y = pIn->y / fLenSq;
        pOut->z = pIn->z / fLenSq;
    } else {
        pOut->x = 1.0f;
        pOut->y = 0.0f;
        pOut->z = 0.0f;
    }
}

static inline float DotVec3(const SVec3& a, const SVec3& b) {
    float f = a.x * b.x;
    f += a.y * b.y;
    f += a.z * b.z;
    return f;
}

SVec3* __cdecl ComputePerpendicularAxis(SVec3* pOut, const SVec3* pDir) {
    float fDotX = DotVec3(g_vAxisX, *pDir);
    float fDotY = DotVec3(g_vAxisY, *pDir);

    SVec3 vCross;
    if (fDotX * fDotX <= fDotY * fDotY) {
        vCross.x = g_vAxisX.z * pDir->y - g_vAxisX.y * pDir->z;
        vCross.y = g_vAxisX.x * pDir->z - g_vAxisX.z * pDir->x;
        vCross.z = g_vAxisX.y * pDir->x - g_vAxisX.x * pDir->y;
        NormalizeVec3(pOut, &vCross);
    } else {
        vCross.x = g_vAxisY.z * pDir->y - g_vAxisY.y * pDir->z;
        vCross.y = g_vAxisY.x * pDir->z - g_vAxisY.z * pDir->x;
        vCross.z = g_vAxisY.y * pDir->x - g_vAxisY.x * pDir->y;
        NormalizeVec3(pOut, &vCross);
    }

    return pOut;
}
