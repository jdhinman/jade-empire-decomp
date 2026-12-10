// Function: je_render_005e6ae0
// Address:  0x005e6ae0 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:13:47.525Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6ae0
/*
 * Notes:
 * `CompareRenderNodesByDepth` (at `0x005e6ae0`, 246 bytes) is a `qsort`-compatible `__cdecl` comparator used by the Aurora D3D9 renderer to sort renderable scene nodes back-to-front by their projected depth along the active camera forward vector, breaking equal-depth ties deterministically using a virtual sort key.
 * 
 * ### Parameters & Global State
 * - `ppFirst` (`const void*`): Pointer to the first `CRenderSortNode*` array element.
 * - `ppSecond` (`const void*`): Pointer to the second `CRenderSortNode*` array element.
 * - `CRenderSortNode`: Polymorphic render node interface with `GetPosition()` at vtable `+0x04` (returning `const CFloatVec3*`) and `GetSortKey()` at vtable `+0x14` (returning `uint32_t`).
 * - `g_vSortCameraPos` (`0x0079e16c..0x0079e174`): Active camera world position `CFloatVec3`.
 * - `g_vSortCameraFwd` (`0x0075ed70..0x0075ed78`): Active camera forward axis `CFloatVec3`.
 * 
 * ### Algorithm & Side Effects
 * 1. Dereferences `pFirst` and `pSecond` and queries each node's world position via virtual `GetPosition()`.
 * 2. Computes camera-relative offsets `vDeltaFirst = *pFirst->GetPosition() - g_vSortCameraPos` and `vDeltaSecond = *pSecond->GetPosition() - g_vSortCameraPos`.
 * 3. Projects both offsets onto `g_vSortCameraFwd` via `DotProduct` to obtain `fDistFirst` and `fDistSecond`.
 * 4. Returns `-1` if `fDistFirst > fDistSecond` (farther nodes sort earlier for back-to-front painter's-algorithm rendering), `1` if `fDistFirst < fDistSecond`, and otherwise compares `pSecond->GetSortKey() < pFirst->GetSortKey() ? -1 : 1`.
 * 
 * ### Compiler Codegen Notes
 * Using inline `CFloatVec3 operator-` and `DotProduct` causes MSVC 7.1 `/O2` to allocate a 12-byte (`sub esp, 0xc`) frame for `vDeltaFirst`, keep `vDeltaSecond`'s three coordinates live on the x87 stack across the first dot product, spill `fDistFirst` into dead stack parameter slot `[esp+0x18]`, and compile the unsigned tie-breaker into branchless `cmp edi, eax; sbb eax, eax; and al, 0xfe; add eax, 1`.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CFloatVec3 operator-(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline float DotProduct(const CFloatVec3& a, const CFloatVec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

class CRenderSortNode {
public:
    virtual void V00() {}
    virtual const CFloatVec3* GetPosition() { return 0; }
    virtual void V02() {}
    virtual void V03() {}
    virtual void V04() {}
    virtual uint32_t GetSortKey() { return 0; }
};

extern CFloatVec3 g_vSortCameraPos;
extern CFloatVec3 g_vSortCameraFwd;

int32_t __cdecl CompareRenderNodesByDepth(const void* ppFirst, const void* ppSecond) {
    CRenderSortNode* pFirst = *(CRenderSortNode* const*)ppFirst;
    CRenderSortNode* pSecond = *(CRenderSortNode* const*)ppSecond;

    CFloatVec3 vDeltaFirst = *pFirst->GetPosition() - g_vSortCameraPos;
    CFloatVec3 vDeltaSecond = *pSecond->GetPosition() - g_vSortCameraPos;

    float fDistFirst = DotProduct(g_vSortCameraFwd, vDeltaFirst);
    float fDistSecond = DotProduct(g_vSortCameraFwd, vDeltaSecond);

    if (fDistFirst > fDistSecond) {
        return -1;
    }
    if (fDistFirst < fDistSecond) {
        return 1;
    }
    return (pSecond->GetSortKey() < pFirst->GetSortKey()) ? -1 : 1;
}
