// Function: je_game_00693db0
// Address:  0x00693db0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:34:11.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693db0
/*
 * Notes:
 * Role & Subsystem:
 * GetMiniGamePowerUpModelName (VA 0x00693DB0, 53 bytes, BioWare_GameLogic.cpp) is a `__cdecl` lookup helper for Jade Empire's Dragonfly flyer mini-game subsystem. It maps a numeric power-up type enum to the corresponding 3D model resource name string used when spawning collectible power-ups.
 * 
 * Parameters & Return Values:
 * - `nPowerUpType` ([esp+4]): Integer power-up enum value:
 *   - `1` -> `"MG_PUHealth"` (VA 0x00714FCC, health pickup)
 *   - `2` -> `"MG_PUWeapon"` (VA 0x00714FC0, weapon upgrade pickup)
 *   - `4` -> `"MG_PULife"` (VA 0x00714FB4, extra life pickup)
 *   - `3` -> `"MG_PUBomb"` (VA 0x00714FA8, bomb/smart-bomb pickup)
 *   - Any other value -> `"Could not find model"` (VA 0x00714F90, diagnostic fallback string)
 * - Returns `const char*` (EAX): Static string literal pointer.
 * 
 * Algorithm & Side Effects:
 * Pure stateless function with no global state or side effects. Checks `1`, `2`, `4`, and `3` in that exact order (consistent with an `if`/`else if` chain rather than a dense `switch` jump table). Callers include `je_game_0068a5d0` and `je_game_00692ad0`.
 * 
 * Compiler Codegen:
 * Compiled as a zero-frame `__cdecl` leaf function under MSVC .NET 2003 `/O2`. The first three comparisons emit inline early returns (`cmp; jne; mov eax, <str>; ret`), while the final comparison (`cmp eax, 3`) is lowered into a branch-minimized tail: `mov eax, "MG_PUBomb"` is speculatively loaded before `je ret`, and only overwritten with `"Could not find model"` when not equal.
 */

#include "je_common.h"

const char* GetMiniGamePowerUpModelName(int nPowerUpType) {
    if (nPowerUpType == 1) {
        return "MG_PUHealth";
    }
    if (nPowerUpType == 2) {
        return "MG_PUWeapon";
    }
    if (nPowerUpType == 4) {
        return "MG_PULife";
    }
    if (nPowerUpType == 3) {
        return "MG_PUBomb";
    }
    return "Could not find model";
}
