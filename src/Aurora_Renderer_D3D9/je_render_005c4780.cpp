// Function: je_render_005c4780
// Address:  0x005c4780 (414 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:51:39.735Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c4780
/*
 * Notes:
 * Subsystem: 3D Geometry / Math Utilities (Aurora_Renderer_D3D9.cpp).
 * Role: Computes the closest point on a 3D line segment `[vStart, vEnd]` to an arbitrary query point `vPoint`, returning the projected `CVector3` by value via `__cdecl` hidden sret pointer.
 * 
 * Parameters & Key State:
 * - `vStart`, `vEnd` (`const CVector3&`): segment endpoints.
 * - `vPoint` (`const CVector3&`): 3D query point to project onto the segment.
 * - Function-local `static CVector3 s_vDir` (guarded by bit 0 of a local-static initialization flag byte at `0x76f390`, default-initialized to `(0, 0, 0)` on first entry).
 * 
 * Algorithm & Edge Cases:
 * First checks component-wise equality `vStart == vEnd` (`fucompp` on `x`, `y`, `z`); if the segment is degenerate (zero length), returns `vStart` immediately without touching the static scratch vector. Otherwise computes `s_vDir = vEnd - vStart` and squared length `fLenSq = DotProduct(s_vDir, s_vDir)`. If `fLenSq != 0.0f`, computes normalized projection parameter `fParam = DotProduct(vPoint - vStart, s_vDir) / fLenSq` (leaving `0.0f` if `fLenSq == 0.0f`), then clamps `fParam` to `[0.0f, 1.0f]` (`> 1.0f` -> `1.0f`, `< 0.0f` -> `0.0f`). Finally returns `vStart + s_vDir * fParam`.
 * 
 * Compiler Codegen & Modding Notes:
 * Because `s_vDir` is a function-local static with a non-trivial default constructor, MSVC 7.1 emits a single-bit guard check before zeroing its three float fields. The x87 stack retains `fLenSq` across the zero test (`fucompp`) and reuses it as `0.0f` when skipping the division. Note that using a static scratch vector makes this helper non-reentrant across threads; modders calling it from custom collision or line-of-sight hooks should invoke it on the main game thread only.
 */

struct CVector3 {
    float x;
    float y;
    float z;
    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    bool operator==(const CVector3& rhs) const {
        return x == rhs.x && y == rhs.y && z == rhs.z;
    }
    CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    CVector3 operator*(float fScale) const {
        return CVector3(x * fScale, y * fScale, z * fScale);
    }
};

float DotProduct(const CVector3& a, const CVector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

CVector3 __cdecl ClosestPointOnSegment(const CVector3& vStart, const CVector3& vEnd, const CVector3& vPoint) {
    if (vStart == vEnd) {
        return vStart;
    }
    static CVector3 s_vDir;
    s_vDir = vEnd - vStart;
    float fParam = DotProduct(s_vDir, s_vDir);
    if (fParam != 0.0f) {
        fParam = DotProduct(s_vDir, vPoint - vStart) / fParam;
    }
    if (1.0f < fParam) {
        fParam = 1.0f;
    } else if (0.0f > fParam) {
        fParam = 0.0f;
    }
    return vStart + s_vDir * fParam;
}
