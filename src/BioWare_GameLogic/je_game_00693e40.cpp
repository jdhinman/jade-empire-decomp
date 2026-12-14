// Function: je_game_00693e40
// Address:  0x00693e40 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:36:29.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693e40
/*
 * Notes:
 * CMinigameFilteredEntity::HandleEvent (VA 0x00693e40, 28 bytes) is a `__thiscall` minigame event filter in `BioWare_GameLogic.cpp` that forwards only event/flag `0x40000000` to the base class `CMinigameBaseEntity::HandleEvent` (0x00685fc0) and rejects all other event codes by returning `false`.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the derived minigame entity instance (`CMinigameFilteredEntity : CMinigameBaseEntity`), passed through unchanged in `ecx` to the base handler.
 * - `nEventFlags` (`[esp+0x4]`, `unsigned int`): 32-bit event code or flag mask to evaluate.
 * 
 * Algorithm and Side Effects:
 * 1. Compares `nEventFlags` at `[esp+0x4]` against `0x40000000`.
 * 2. If equal, writes `0x40000000` into `[esp+0x4]` and tail-jumps directly to `CMinigameBaseEntity::HandleEvent` (0x00685fc0).
 * 3. Otherwise returns `false` (`xor al, al; ret 0x4`).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, passing the constant `0x40000000u` to the base class method emits the explicit `mov DWORD PTR [esp+0x4], 0x40000000` followed by a tail-call `jmp`, while the `bool` false path compiles to `xor al, al; ret 0x4`.
 */

class CMinigameBaseEntity {
public:
    bool HandleEvent(unsigned int nEventFlags);
};

class CMinigameFilteredEntity : public CMinigameBaseEntity {
public:
    bool HandleEvent(unsigned int nEventFlags);
};

bool CMinigameFilteredEntity::HandleEvent(unsigned int nEventFlags) {
    if (nEventFlags == 0x40000000u) {
        return CMinigameBaseEntity::HandleEvent(0x40000000u);
    }
    return false;
}
