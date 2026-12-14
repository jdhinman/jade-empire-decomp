// Function: je_crt_004f6740
// Address:  0x004f6740 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:15:06.834Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f6740
/*
 * Notes:
 * Immediate 3D position setter `CSpatialTransformState::SetPositionImmediate(const Vector3& vPosition)` in the engine runtime subsystem (`Engine_Runtime_CRT.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to a spatial transform/interpolation state object (`__thiscall`, 1 stack argument cleaned via `ret 0x4`).
 *   - Offset `+0x08`: `Vector3 m_vPosition` — current 3D world/local position (12 bytes: `x, y, z`).
 *   - Offset `+0x34`: `Vector3 m_vPreviousPosition` — previous/cached 3D position (12 bytes: `x, y, z`), synchronized with `m_vPosition` so subsequent frame interpolation or delta calculations see zero displacement.
 * - `vPosition` (`[esp+0x4]`): `const Vector3&` (passed as a 32-bit pointer on the stack) supplying the new coordinates.
 * 
 * Algorithm and side effects:
 * Copies the three 32-bit float components from `vPosition` into `this->m_vPosition` (`+0x08..+0x13`) and then into `this->m_vPreviousPosition` (`+0x34..+0x3F`). No null check is performed because the parameter is a C++ reference, and `vPosition` is reloaded from memory for the second copy to preserve aliasing safety in case `vPosition` aliases `m_vPosition`.
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oy`), each 12-byte POD `Vector3` struct assignment expands to three scalar `DWORD` load/store pairs without `rep movsd`. The first copy uses `ESI`/`EDI` with `lea edx, [ecx+0x8]`, while the second advances `ECX` directly via `add ecx, 0x34` and interleaves `pop edi` before the final store to `[ecx+0x8]`.
 */

#include "je_common.h"

class CSpatialTransformState {
public:
    unsigned char m_pad00[0x08];
    Vector3 m_vPosition;
    unsigned char m_pad14[0x20];
    Vector3 m_vPreviousPosition;

    void SetPositionImmediate(const Vector3& vPosition);
};

void CSpatialTransformState::SetPositionImmediate(const Vector3& vPosition) {
    m_vPosition = vPosition;
    m_vPreviousPosition = vPosition;
}
