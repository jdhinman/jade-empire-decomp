// Function: je_render_005d7fc0
// Address:  0x005d7fc0 (617 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:29:43.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d7fc0
/*
 * Notes:
 * CompareMaterialDescriptors (0x005d7fc0, Aurora_Renderer_D3D9.cpp) defines a strict weak ordering comparator for `SMaterialDesc` records used by the D3D9 renderer's material deduplication and sorting tables.
 * 
 * ABI & Struct Layout:
 * - `__cdecl` taking `const SMaterialDesc* pA` (`[esp+4]`) and `const SMaterialDesc* pB` (`[esp+8]`), returning `< 0`, `0`, or `> 0`.
 * - Key `SMaterialDesc` offsets:
 *   - `+0x00`: `int m_nShaderType`; `+0x04` / `+0x08`: `int m_nBlendSrc`, `int m_nBlendDst`.
 *   - `+0x0C`..`+0x1C`: floats `m_fAlpha`, `m_fSpecularPower`, `m_fSelfIllum`, `m_fBumpScale`, `m_fEnvMapScale`.
 *   - `+0x20` / `+0x21`: booleans `m_bTwoSided`, `m_bAlphaTest`.
 *   - `+0x24` / `+0x30`: `Vector3 m_vDiffuse`, `Vector3 m_vSpecular`.
 *   - `+0x60`..`+0x11F`: six 32-byte texture name strings (`m_sTex0`..`m_sTex5`).
 *   - `+0x120`: `int m_nSortKey` (skipped when `*g_pIgnoreMaterialSortKey` at `0x79bb88` is non-zero).
 * 
 * Algorithm & Side Effects:
 * Pure read-only lexicographical comparison across sort key (when enabled), shader type, two-sided flag, scalar float properties (using epsilon-aware `FloatNotEqual` at `0x5d7ed0`), blend modes, diffuse/specular `Vector3` colors (via `Vec3NotEqual` at `0x5d7f70` and squared-length comparison via `Vector3Dot` at `0x402d40`), alpha-test flag, self-illumination, and finally case-insensitive `_stricmp` (`0x6b56cc`) across all 6 texture slots.
 * 
 * Compiler Notes:
 * Defining both `FloatNotEqual` (`0x5d7ed0`, clobbering only `eax`/`ecx`) and `Vec3NotEqual` (`0x5d7f70`) as `static __declspec(noinline)` in the same TU causes MSVC 7.1 `/O2` to auto-generate `Vec3NotEqual`'s `ESI`/`EDX` custom ABI, while the `if / else if` chain with separate `if (diff < 0.0f) return -1; return 1;` reproduces all 242 instructions byte-for-byte.
 */

#include <string.h>

struct Vector3 {
    float x, y, z;
};

struct SMaterialDesc {
    int m_nShaderType;
    int m_nBlendSrc;
    int m_nBlendDst;
    float m_fAlpha;
    float m_fSpecularPower;
    float m_fSelfIllum;
    float m_fBumpScale;
    float m_fEnvMapScale;
    unsigned char m_bTwoSided;
    unsigned char m_bAlphaTest;
    unsigned char m_pad22[2];
    Vector3 m_vDiffuse;
    Vector3 m_vSpecular;
    unsigned char m_pad3C[0x24];
    char m_sTex0[32];
    char m_sTex1[32];
    char m_sTex2[32];
    char m_sTex3[32];
    char m_sTex4[32];
    char m_sTex5[32];
    int m_nSortKey;
};

extern unsigned char* g_pIgnoreMaterialSortKey;

extern "C" float __cdecl Vector3Dot(const Vector3* pA, const Vector3* pB);

static __declspec(noinline) bool FloatNotEqual(float fA, float fB) {
    if ((fA < 0.0f) != (fB < 0.0f)) {
        return true;
    }
    return fA != fB;
}

static __declspec(noinline) bool Vec3NotEqual(const Vector3* pA, const Vector3* pB) {
    return FloatNotEqual(pA->x, pB->x) || FloatNotEqual(pA->y, pB->y) || FloatNotEqual(pA->z, pB->z);
}

int __cdecl CompareMaterialDescriptors(const SMaterialDesc* pA, const SMaterialDesc* pB) {
    if (pA->m_nSortKey != pB->m_nSortKey && !*g_pIgnoreMaterialSortKey) {
        return pA->m_nSortKey - pB->m_nSortKey;
    } else if (pA->m_nShaderType != pB->m_nShaderType) {
        return pA->m_nShaderType - pB->m_nShaderType;
    } else if (pA->m_bTwoSided != pB->m_bTwoSided) {
        return pA->m_bTwoSided ? 1 : -1;
    } else if (FloatNotEqual(pA->m_fAlpha, pB->m_fAlpha)) {
        if (pA->m_fAlpha - pB->m_fAlpha < 0.0f) return -1;
        return 1;
    } else if (FloatNotEqual(pA->m_fEnvMapScale, pB->m_fEnvMapScale)) {
        if (pA->m_fEnvMapScale - pB->m_fEnvMapScale < 0.0f) return -1;
        return 1;
    } else if (FloatNotEqual(pA->m_fBumpScale, pB->m_fBumpScale)) {
        if (pA->m_fBumpScale - pB->m_fBumpScale < 0.0f) return -1;
        return 1;
    } else if (pA->m_nBlendSrc != pB->m_nBlendSrc) {
        return (pA->m_nBlendSrc - pB->m_nBlendSrc < 0) ? -1 : 1;
    } else if (pA->m_nBlendDst != pB->m_nBlendDst) {
        return (pA->m_nBlendDst - pB->m_nBlendDst < 0) ? -1 : 1;
    } else if (FloatNotEqual(pA->m_fSpecularPower, pB->m_fSpecularPower)) {
        if (pA->m_fSpecularPower - pB->m_fSpecularPower < 0.0f) return -1;
        return 1;
    } else if (Vec3NotEqual(&pA->m_vDiffuse, &pB->m_vDiffuse)) {
        if (Vector3Dot(&pA->m_vDiffuse, &pA->m_vDiffuse) - Vector3Dot(&pB->m_vDiffuse, &pB->m_vDiffuse) < 0.0f) return -1;
        return 1;
    } else if (Vec3NotEqual(&pA->m_vSpecular, &pB->m_vSpecular)) {
        if (Vector3Dot(&pA->m_vSpecular, &pA->m_vSpecular) - Vector3Dot(&pB->m_vSpecular, &pB->m_vSpecular) < 0.0f) return -1;
        return 1;
    } else if (pA->m_bAlphaTest != pB->m_bAlphaTest) {
        return pA->m_bAlphaTest ? 1 : -1;
    } else if (FloatNotEqual(pA->m_fSelfIllum, pB->m_fSelfIllum)) {
        if (pA->m_fSelfIllum - pB->m_fSelfIllum < 0.0f) return -1;
        return 1;
    } else {
        int nCmp = _stricmp(pA->m_sTex0, pB->m_sTex0);
        if (nCmp != 0) return nCmp;
        nCmp = _stricmp(pA->m_sTex1, pB->m_sTex1);
        if (nCmp != 0) return nCmp;
        nCmp = _stricmp(pA->m_sTex2, pB->m_sTex2);
        if (nCmp != 0) return nCmp;
        nCmp = _stricmp(pA->m_sTex3, pB->m_sTex3);
        if (nCmp != 0) return nCmp;
        nCmp = _stricmp(pA->m_sTex4, pB->m_sTex4);
        if (nCmp != 0) return nCmp;
        return _stricmp(pA->m_sTex5, pB->m_sTex5);
    }
}
