// Function: je_render_005e7f40
// Address:  0x005e7f40 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:38:25.257Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7f40
/*
 * Notes:
 * Function role and subsystem:
 * Member setter `CAuroraScene::SetRenderQualityMode` in the Aurora D3D9 renderer subsystem (adjacent to `.lyt` layout loading, `roomcount`, `trackcount`, and `Dx9_State.h` routines). It validates a power-of-two mode selector (`1`, `2`, or `4`) and stores it in a global renderer setting.
 * 
 * Parameters and globals:
 * Uses `__thiscall` with `this` (`CAuroraScene*`) in `ecx` (unused) and a single 32-bit integer parameter `nMode` (`[esp+0x4]`, callee-cleaned via `ret 0x4`).
 * - `g_nRenderQualityMode` (VA 0x0075ED54): global 32-bit integer initialized to `1`.
 * 
 * Algorithm and side effects:
 * 1. Loads `nMode` into `eax` and compares it sequentially against `1`, `2`, and `4` (`cmp eax, 1; je`, `cmp eax, 2; je`, `cmp eax, 4; je`).
 * 2. If any match succeeds, writes `eax` to `g_nRenderQualityMode`, sets `al = 1` (`true`), and returns (`ret 0x4`).
 * 3. Otherwise zeroes `al` (`xor al, al`, `false`) and returns without modifying the global.
 * 
 * Edge cases and compiler codegen:
 * Any value other than `1`, `2`, or `4` is rejected cleanly. Under MSVC 7.1 `/O2 /Oy`, the method is frameless and emits two `ret 0x4` epilogues in 12 instructions.
 */

extern int g_nRenderQualityMode;

class CAuroraScene {
public:
    bool SetRenderQualityMode(int nMode);
};

bool CAuroraScene::SetRenderQualityMode(int nMode) {
    if (nMode == 1 || nMode == 2 || nMode == 4) {
        g_nRenderQualityMode = nMode;
        return true;
    }
    return false;
}
