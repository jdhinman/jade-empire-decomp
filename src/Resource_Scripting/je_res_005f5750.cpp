// Function: je_res_005f5750
// Address:  0x005f5750 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:03:59.023Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5750
/*
 * Notes:
 * VectorLerp (VA 0x005f5750, Aurora_ResourceManager.cpp) is a __cdecl 3D linear interpolation helper that blends two vectors a and b by scalar weight t using the symmetric formula (1.0f - t) * a + t * b and returns the result by value via hidden sret pointer.
 * 
 * Parameters & Return Value:
 * - __$ReturnUdt (esp+0x4, returned in eax): CVector* hidden return-value buffer.
 * - a (esp+0x8): const CVector& start vector (weight 1.0f - t).
 * - b (esp+0xc): const CVector& end vector (weight t).
 * - t (esp+0x10): float interpolation factor.
 * 
 * Algorithm & Side Effects:
 * Pure read-only computation with no branches or side effects. Evaluates t * b and (1.0f - t) * a into two temporary 12-byte CVector stack slots (sub esp, 0x18), adds them component-wise, and writes the interpolated (x, y, z) to the sret buffer.
 * 
 * Codegen Notes:
 * Writing return (1.0f - t) * a + t * b with inline operator*(float, const CVector&) and operator+(const CVector&, const CVector&) matches all 33 instructions (sub esp, 0x18, stack_delta=0) on the first pass under MSVC 7.1 (/O2 /Ob2), evaluating t * b first and keeping its x/y components on the x87 stack.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

static inline CVector operator*(float s, const CVector& v) {
    return CVector(s * v.x, s * v.y, s * v.z);
}

static inline CVector operator+(const CVector& a, const CVector& b) {
    return CVector(a.x + b.x, a.y + b.y, a.z + b.z);
}

CVector VectorLerp(const CVector& a, const CVector& b, float t) {
    return (1.0f - t) * a + t * b;
}
