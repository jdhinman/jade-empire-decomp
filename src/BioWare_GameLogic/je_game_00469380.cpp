// Function: je_game_00469380
// Address:  0x00469380 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:09:32.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00469380
/*
 * Notes:
 * CNWSObjectAction::HandleActionParam (0x00469380, 15 B) delegates a single action parameter to an internal member method and always returns zero.
 * 
 * Subsystem & Role:
 * Part of the Aurora game-object action / command handling subsystem. Adapts a void-like internal mutator at 0x0041fe70 to a status-returning `__thiscall` interface that reports success (`0`) unconditionally after executing the helper.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): preserved untouched and passed to `ApplyActionParam`.
 * - `nParam` (`[esp+0x04]`): 32-bit integer parameter forwarded to `ApplyActionParam(int)`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nParam` from `[esp+0x4]` into `eax` and pushes it onto the stack.
 * 2. Invokes `ApplyActionParam(nParam)` via `__thiscall` (callee cleans its 4-byte argument).
 * 3. Zeroes `eax` (`xor eax, eax`) and returns via `ret 0x4`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits 5 instructions with no frame setup or callee-saved pushes, using `xor eax, eax` after the call to return constant `0`.
 */

class CNWSObjectAction {
public:
    void ApplyActionParam(int nParam);
    int HandleActionParam(int nParam);
};

int CNWSObjectAction::HandleActionParam(int nParam) {
    ApplyActionParam(nParam);
    return 0;
}
