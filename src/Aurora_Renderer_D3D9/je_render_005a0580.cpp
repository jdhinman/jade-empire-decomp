// Function: je_render_005a0580
// Address:  0x005a0580 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:08:29.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0580
/*
 * Notes:
 * Bounding-volume query method on a D3D9 Aurora render node (`CAuroraRenderNode::GetBoundingSphere`) that outputs a local-space origin vector and the node's stored scalar bounding radius, returning bounding-volume type code `3` (sphere).
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraRenderNode`.
 *   - `+0x124` (`m_fBoundingRadius`): 32-bit `float` radius copied into `*pOutRadius`.
 * - `pOutCenter` (`[esp+0x4]` on entry): output `CVector*` receiving `(0.0f, 0.0f, 0.0f)`.
 * - `nUnused` (`[esp+0x8]` on entry): unused parameter (part of the virtual/shared bounding-volume query signature).
 * - `pOutRadius` (`[esp+0xc]` on entry): output `float*` receiving `m_fBoundingRadius`.
 * - `nFlags` (`[esp+0x10]` on entry): unused query flags parameter (callee-cleaned via `ret 0x10`).
 * 
 * Algorithm & Side Effects:
 * - Assigns `CVector(0.0f, 0.0f, 0.0f)` to `*pOutCenter`.
 * - Copies the 32-bit value at `this + 0x124` directly to `*pOutRadius` using integer registers (no x87 FPU load/store).
 * - Returns constant `3` indicating the bounding volume type.
 * 
 * Compiler Codegen:
 * - Constructing a temporary `CVector(0.0f, 0.0f, 0.0f)` and copy-assigning it to `*pOutCenter` causes MSVC 7.1 `/O2` to reserve a 12-byte stack frame (`sub esp, 0xc`), zero each component on the stack, and copy `[esp+0]`, `[esp+4]`, `[esp+8]` through `edx` into `[eax+0]`, `[eax+4]`, `[eax+8]`.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;

    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CAuroraRenderNode {
public:
    unsigned char m_pad00[0x124];
    float m_fBoundingRadius; // +0x124

    int GetBoundingSphere(CVector* pOutCenter, int nUnused, float* pOutRadius, int nFlags);
};

int CAuroraRenderNode::GetBoundingSphere(CVector* pOutCenter, int nUnused, float* pOutRadius, int nFlags) {
    *pOutCenter = CVector(0.0f, 0.0f, 0.0f);
    *pOutRadius = m_fBoundingRadius;
    return 3;
}
