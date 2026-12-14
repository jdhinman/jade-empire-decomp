// Function: je_render_005e7dd0
// Address:  0x005e7dd0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:11:48.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7dd0
/*
 * Notes:
 * CAuroraSceneNode::IsBoundsVisible checks whether an attached render-bounds structure has its active flag set and intersects the scene node's embedded cull volume.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`const CAuroraSceneNode*`, passed in ECX): Aurora D3D9 scene node.
 * - `this + 0x24` (`CAuroraCullVolume m_cullVolume`): embedded culling volume passed by address as the first argument to `TestCullVolumeIntersection`.
 * - `this + 0x44` (`CAuroraRenderBounds* m_pRenderBounds`): pointer to the node's bounding volume descriptor.
 * - `CAuroraRenderBounds + 0x08` (`CAuroraBoundsBox m_box`): embedded bounding box passed by address as the second argument.
 * - `CAuroraRenderBounds + 0x51` (`uint8_t m_nFlags`): bit 0 (`0x01`) indicates whether bounds testing is enabled/valid.
 * 
 * Algorithm and side effects:
 * 1. Loads `m_pRenderBounds` from `[ecx + 0x44]` into `eax` and tests bit 0 of `[eax + 0x51]`; if clear, jumps to `xor eax, eax; ret`.
 * 2. Computes `&m_pRenderBounds->m_box` (`add eax, 8`) and `&m_cullVolume` (`add ecx, 0x24`), pushes both onto the stack, and calls `TestCullVolumeIntersection` (`0x005e7d50`, `__cdecl`, returning `bool` in `al`).
 * 3. Cleans 8 stack bytes (`add esp, 8`), tests `al`, and returns `1` (`mov eax, 1; ret`) if true or `0` (`xor eax, eax; ret`) if false. No state is modified.
 * 
 * Edge cases and invariants:
 * - Assumes `m_pRenderBounds` is non-null on entry; no null pointer guard is emitted.
 * - Returns `0` immediately when `m_nFlags & 1` is zero without invoking the intersection test.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` computes both pointer arguments in place with `add eax, 8` and `add ecx, 0x24` without allocating a stack frame or saving registers, and emits separate `mov eax, 1; ret` and `xor eax, eax; ret` epilogues (38 bytes, 15 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

struct CAuroraBoundsBox {
    Vector3 m_vMin;
    Vector3 m_vMax;
};

struct CAuroraRenderBounds {
    uint8_t m_pad000[0x08];
    CAuroraBoundsBox m_box;
    uint8_t m_pad020[0x31];
    uint8_t m_nFlags;
};

struct CAuroraCullVolume {
    uint8_t m_data[0x20];
};

extern "C" bool __cdecl TestCullVolumeIntersection(
    const CAuroraCullVolume* pVolume,
    const CAuroraBoundsBox* pBox);

class CAuroraSceneNode {
public:
    uint8_t m_pad000[0x24];
    CAuroraCullVolume m_cullVolume;
    CAuroraRenderBounds* m_pRenderBounds;

    int IsBoundsVisible() const;
};

int CAuroraSceneNode::IsBoundsVisible() const {
    if ((m_pRenderBounds->m_nFlags & 1) != 0) {
        if (TestCullVolumeIntersection(&m_cullVolume, &m_pRenderBounds->m_box)) {
            return 1;
        }
    }
    return 0;
}
