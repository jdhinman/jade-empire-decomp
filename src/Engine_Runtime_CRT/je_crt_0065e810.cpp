// Function: je_crt_0065e810
// Address:  0x0065e810 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:31:49.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e810
/*
 * Notes:
 * Indexed 3D vector accessor CExoVertexArray::GetPosition(int nIndex) const in Engine_Runtime_CRT.cpp at VA 0x0065E810 (40 bytes).
 * 
 * Role & Subsystem:
 * Returns a 12-byte Vector3 element by value from an array pointer stored at offset +0x44 of the owning geometry/pathfinding/spatial object (invoked by gameplay and UI callers at 0x004B3610, 0x00527D20, and 0x006835D0).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): pointer to the CExoVertexArray instance:
 *   - `+0x44` (Vector3* m_pPositions): base pointer to a contiguous array of 12-byte `Vector3` structs (`float x, y, z`).
 * - Hidden SRET output pointer ([esp+0x4]): caller-allocated `Vector3*` receiving the returned struct; also returned in EAX per the x86 MSVC struct-return ABI.
 * - `nIndex` ([esp+0x8], total 8 bytes cleaned via `ret 0x8`): zero-based element index into `m_pPositions`.
 * 
 * Algorithm & Side Effects:
 * Pure read-only accessor. Loads `m_pPositions` from `[ecx+0x44]`, loads `nIndex` from `[esp+0x8]`, computes the 12-byte element offset via `lea eax, [eax+eax*2]` followed by `lea edx, [ecx+eax*4]`, loads the hidden SRET destination pointer from `[esp+0x4]` into EAX/ECX, and copies all three 32-bit components (`x`, `y`, `z` at offsets +0x0, +0x4, +0x8) using ESI and EDX before restoring ESI and returning the SRET pointer in EAX via `ret 0x8`.
 * 
 * Edge Cases & Codegen Notes:
 * - No bounds checking or null check on `m_pPositions` is performed; callers must ensure `m_pPositions` is valid and `nIndex` is in range.
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), lowering `nIndex * 12` to `(nIndex * 3) * 4` via paired `lea` instructions and performing the 12-byte copy through integer registers without touching the x87 FPU.
 */

#include "je_common.h"

class CExoVertexArray {
public:
    unsigned char m_pad000[0x44];
    Vector3* m_pPositions;

    Vector3 GetPosition(int nIndex) const;
};

Vector3 CExoVertexArray::GetPosition(int nIndex) const {
    return m_pPositions[nIndex];
}
