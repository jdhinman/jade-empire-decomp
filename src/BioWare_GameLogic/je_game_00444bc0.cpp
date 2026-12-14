// Function: je_game_00444bc0
// Address:  0x00444bc0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:33:52.477Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00444bc0
/*
 * Notes:
 * CGameCreatureSpatial::SetGoalPosition (VA 0x00444bc0, 29 bytes) is a `__thiscall` 3D vector setter in `BioWare_GameLogic.cpp` that copies a 12-byte `Vector3` (x, y, z) by reference into the object's embedded `Vector3` member at offset +0x608..+0x613.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the game creature/spatial instance. Offset +0x608 holds `Vector3 m_vGoalPosition` (3 consecutive 32-bit floats at +0x608, +0x60C, and +0x610).
 * - `vPos` (`[esp+0x4]`, `const Vector3&`): Reference to the source 3D vector to copy.
 * 
 * Algorithm and Side Effects:
 * 1. Loads the source `Vector3*` into `eax` and advances `ecx` by `+0x608` to point directly at `m_vGoalPosition`.
 * 2. Copies all three 32-bit components (`x`, `y`, `z`) via integer `mov` instructions into `[ecx]`, `[ecx+4]`, and `[ecx+8]`.
 * 
 * Compiler Codegen:
 * Because `Vector3` is a 12-byte POD aggregate, MSVC 7.1 `/O2 /Oy` lowers the struct assignment to three 32-bit `mov` load/store pairs (avoiding x87 FPU instructions) and cleans the 4-byte reference argument with `ret 0x4`.
 */

#include "je_common.h"

class CGameCreatureSpatial {
public:
    unsigned char m_pad00[0x608];
    Vector3 m_vGoalPosition; // +0x608

    void SetGoalPosition(const Vector3& vPos);
};

void CGameCreatureSpatial::SetGoalPosition(const Vector3& vPos) {
    m_vGoalPosition = vPos;
}
