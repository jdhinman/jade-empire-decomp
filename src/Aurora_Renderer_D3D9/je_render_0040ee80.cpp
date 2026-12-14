// Function: je_render_0040ee80
// Address:  0x0040ee80 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:45:10.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0040ee80
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraRenderState::IsSpecialRenderModeActive` (VA 0x0040ee80, 36 bytes) in `Aurora_Renderer_D3D9.cpp`. Evaluates a two-flag predicate on an engine/renderer object by testing state flag `9` and, if not set, state flag `8` via `HasStateFlag` (`0x004b81f0`). Called from renderer and runtime state checks (`0x00417620`, `0x004340c0`, `0x00434430`, `0x0043d220`, `0x004424d0`, `0x004431b0`).
 * 
 * Parameters & Return Value:
 * - `this` (`ecx`, `CAuroraRenderState*`): Target object whose state flags are queried.
 * - Returns (`eax`, `int32_t`): `1` if either state flag `9` or state flag `8` is active, or `0` if neither is set.
 * 
 * Algorithm & Side Effects:
 * - Saves `this` in `esi` and calls `this->HasStateFlag(9)` (`0x004b81f0`, `__thiscall`).
 * - If non-zero, short-circuits to `return 1`.
 * - Otherwise, reloads `ecx = esi` and calls `this->HasStateFlag(8)` (`0x004b81f0`, `__thiscall`). If non-zero, returns `1`; if zero, returns `0` directly (reusing `eax == 0` from the second call).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, 0 stack args).
 * - Writing `if (HasStateFlag(9) || HasStateFlag(8)) { return 1; } return 0;` produces the exact `test eax, eax; jne` short-circuit branches and eliminates `xor eax, eax` on the false fallthrough because `eax` is already known to be zero.
 */

#include "je_common.h"

class CAuroraRenderState {
public:
    int32_t HasStateFlag(int32_t nFlag);
    int32_t IsSpecialRenderModeActive();
};

int32_t CAuroraRenderState::IsSpecialRenderModeActive() {
    if (HasStateFlag(9) || HasStateFlag(8)) {
        return 1;
    }
    return 0;
}
