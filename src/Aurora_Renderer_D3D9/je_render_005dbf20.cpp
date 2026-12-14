// Function: je_render_005dbf20
// Address:  0x005dbf20 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:20.137Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbf20
/*
 * Notes:
 * Accessor method `CAuroraRenderNode::GetWorldOrigin` (VA `0x005dbf20`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` with `ecx` = `this` (`const CAuroraRenderNode*`) and `[esp+0x4]` = hidden `CVector3*` return-value buffer (`__$ReturnUdt`), cleaning up 4 bytes (`ret 0x4`) and returning the buffer pointer in `eax`.
 * 
 * Struct layout and algorithm:
 * 1. Advances `ecx` by `0x20` to point directly at `m_vWorldOrigin` (a 12-byte 3D float vector `{ x, y, z }` at offsets `+0x20`, `+0x24`, `+0x28`).
 * 2. Preserves `esi`, copies `[esp+0x4]` into `eax`/`edx`, and performs a 3-dword copy (`x`, `y`, `z`) from `m_vWorldOrigin` into the caller-supplied return buffer.
 * 3. Restores `esi` and returns the destination pointer in `eax`.
 * 
 * Edge cases and codegen notes:
 * - Performs no null check on `this` or the compiler-provided hidden return buffer; has no side effects on the node.
 * - Compiles under MSVC 7.1 `/O2 /Oy` with zero local stack frame (`stack_delta == 0`) and 12/12 exact instruction parity.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;
};

class CAuroraRenderNode {
public:
    unsigned char m_pad000[0x20];
    CVector3 m_vWorldOrigin;

    CVector3 GetWorldOrigin() const;
};

CVector3 CAuroraRenderNode::GetWorldOrigin() const {
    return m_vWorldOrigin;
}
