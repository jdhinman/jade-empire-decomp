// Function: je_render_005c3bd0
// Address:  0x005c3bd0 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:59:58.876Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3bd0
/*
 * Notes:
 * IsVectorNaN (VA 0x005c3bd0, Aurora_Renderer_D3D9.cpp) is a __cdecl IEEE-754 NaN predicate for 3D vectors that returns 1 if any component (x, y, or z) is NaN and 0 otherwise.
 * 
 * Parameters & Return Value:
 * - pVec (esp+0x4): const CVector* (float x at +0x0, y at +0x4, z at +0x8).
 * - Returns 1 if any component fails both <= 0.0f and > 0.0f (which is true exclusively for NaN), or 0 if all three components are ordered numbers.
 * 
 * Algorithm & Edge Cases:
 * Evaluates the short-circuit disjunction IsFloatNaN(pVec->x) || IsFloatNaN(pVec->y) || IsFloatNaN(pVec->z), where IsFloatNaN(float f) tests !(f <= 0.0f) && !(f > 0.0f). Signed zeros (+0.0f and -0.0f) satisfy <= 0.0f and return 0; positive and negative infinities satisfy > 0.0f or <= 0.0f and return 0; quiet and signaling NaNs fail both comparisons and return 1.
 * 
 * Codegen Notes:
 * Using an inline IsFloatNaN(float f) helper keeps each component on the x87 stack between the first fcom 0.0f and the second fcomp 0.0f (emitting fstp st(0) on the ordered branch), and combining all three checks in a single || if makes y and z share the return-1 block at L10, matching all 38 instructions (stack_delta=0) under MSVC 7.1 (/O2 /Ob2).
 */

struct CVector {
    float x;
    float y;
    float z;
};

static inline int IsFloatNaN(float f) {
    return !(f <= 0.0f) && !(f > 0.0f);
}

int IsVectorNaN(const CVector* pVec) {
    if (IsFloatNaN(pVec->x) || IsFloatNaN(pVec->y) || IsFloatNaN(pVec->z)) {
        return 1;
    }
    return 0;
}
