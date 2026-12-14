// Function: je_game_00497f70
// Address:  0x00497f70 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:55:46.487Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497f70
/*
 * Notes:
 * CGameScriptDispatcher::ExecuteCommand (VA 0x00497f70, 30 bytes) is a `__thiscall` NWScript/engine command handler in `BioWare_GameLogic.cpp` that dispatches command ID 0x39A (922) to `BeginSpecialRenderPass()` (0x005d4b20) and any other command ID to `EndSpecialRenderPass()` (0x005d4b30), always returning 0 (success) to the script virtual machine.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the script command dispatcher instance (unused directly by this handler).
 * - `nCommandId` (`[esp+0x4]`, `int`): 32-bit Aurora script command identifier; `0x39A` (922) selects the begin/enable path and all other values select the end/disable path.
 * - `nParam` (`[esp+0x8]`, `int`): Second command parameter (unused here; cleaned via `ret 0x8`).
 * 
 * Algorithm and Side Effects:
 * 1. Compares `nCommandId` (`[esp+0x4]`) against `0x39A`.
 * 2. If equal, calls `BeginSpecialRenderPass()` (0x005d4b20), sets `eax = 0`, and returns via `ret 0x8`.
 * 3. Otherwise calls `EndSpecialRenderPass()` (0x005d4b30), sets `eax = 0`, and returns via `ret 0x8`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, placing an explicit `return 0;` inside the `if` branch keeps both `xor eax, eax; ret 0x8` epilogues inline rather than merging them, matching all 8 instructions cleanly.
 */

void BeginSpecialRenderPass();
void EndSpecialRenderPass();

class CGameScriptDispatcher {
public:
    int ExecuteCommand(int nCommandId, int nParam);
};

int CGameScriptDispatcher::ExecuteCommand(int nCommandId, int nParam) {
    if (nCommandId == 0x39a) {
        BeginSpecialRenderPass();
        return 0;
    }
    EndSpecialRenderPass();
    return 0;
}
