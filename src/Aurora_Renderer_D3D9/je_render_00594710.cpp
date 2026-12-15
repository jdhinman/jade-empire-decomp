// Function: je_render_00594710
// Address:  0x00594710 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:02:13.986Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594710
/*
 * Notes:
 * Role and Subsystem:
 * Orientation/transform state setter `CAuroraSceneNode::SetOrientation` in the Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`). Updates the node's current 16-byte quaternion (four 32-bit floats) while preserving the prior frame's orientation for interpolation or delta tracking and marking the node's dirty flag.
 * 
 * Parameters and Data Layout:
 * - `this` (`CAuroraSceneNode*`, passed in ECX via `__thiscall`):
 *   - `+0x528`: `Quaternion m_qCurrentOrientation` (16-byte active orientation quaternion: x, y, z, w)
 *   - `+0x538`: `Quaternion m_qPreviousOrientation` (16-byte previous orientation quaternion saved before overwriting)
 *   - `+0x5E8`: `int32_t m_bOrientationDirty` (dirty flag set to `1` whenever the orientation changes)
 * - `qOrientation` (`const Quaternion&`, stack arg 1 at `[esp+0x4]`): Reference/pointer to the new 16-byte orientation quaternion to store.
 * 
 * Algorithm and Side Effects:
 * Unconditionally sets `m_bOrientationDirty = 1`, copies the existing 16-byte `m_qCurrentOrientation` into `m_qPreviousOrientation`, and then copies the incoming `qOrientation` into `m_qCurrentOrientation`. Because the current value is snapshotted before being overwritten, callers or subsequent update passes can interpolate between previous and current states.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`) as a `__thiscall` method (`ret 0x4`). MSVC lowers both 16-byte POD struct assignments to unrolled 4-dword `mov` sequences (using `ESI`/`EDX` for the internal `+0x528 -> +0x538` copy and `EDX`/`ECX` for the argument copy into `[eax]`), computing `&m_qCurrentOrientation` via `lea eax, [ecx+0x528]` and advancing `ECX` by `0x538` after storing `1` to `[ecx+0x5e8]`.
 */

#include "je_common.h"

class CAuroraSceneNode {
public:
    void SetOrientation(const Quaternion& qOrientation);

    uint8_t m_pad00[0x528];
    Quaternion m_qCurrentOrientation;
    Quaternion m_qPreviousOrientation;
    uint8_t m_pad548[0xA0];
    int32_t m_bOrientationDirty;
};

void CAuroraSceneNode::SetOrientation(const Quaternion& qOrientation) {
    m_bOrientationDirty = 1;
    m_qPreviousOrientation = m_qCurrentOrientation;
    m_qCurrentOrientation = qOrientation;
}
