// Function: je_render_005945f0
// Address:  0x005945f0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:14:37.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005945f0
/*
 * Notes:
 * CExoInput::GetControlActionName (VA 0x005945f0, 28 bytes, Aurora_Renderer_D3D9.cpp) is a bounds-checked string lookup helper invoked by the UI keybinding/control configuration menus (callers at 0x00546620 and 0x00546c80) to retrieve the human-readable name for a gameplay control action index.
 * 
 * Parameters & Table Layout:
 * - `int nActionIndex` (`[esp+0x4]`): 0-based control action ID (valid range `0..19`, i.e. `< 0x14`).
 * - `g_pControlActionNames[20]` (static table at VA `0x0075c2e0`): 20 `const char*` pointers mapping indices 0..19 to:
 *   `0: "Movement L/R"`, `1: "Movement U/D"`, `2: "Look L/R"`, `3: "Look U/D"`, `4: "Menu"`, `5: "Combat Pause"`, `6..9: "Fight Style 1".."Fight Style 4"`, `10: "Attack"`, `11: "Block"`, `12: "Strong Attack"`, `13: "Focus"`, `14: "Chi Strike"`, `15: "Chi Heal"`, `16: "Target Left"`, `17: "Target Right"`, `18: "No Target"`, `19: "Free Look"`.
 * - Returns `const char*` in EAX, or `NULL` (`0`) when `nActionIndex` is negative or `>= 20`.
 * 
 * Codegen Notes:
 * MSVC 7.1 emits signed range checks (`test eax, eax; jl; cmp eax, 0x14; jge`) falling through to the indexed table load (`mov eax, [eax*4 + g_pControlActionNames]; ret 0x4`) with the `xor eax, eax; ret 0x4` failure epilogue placed at the tail.
 */

#include "je_common.h"

extern const char* g_pControlActionNames[20];

class CExoInput {
public:
    const char* GetControlActionName(int nActionIndex);
};

const char* CExoInput::GetControlActionName(int nActionIndex) {
    if (nActionIndex >= 0 && nActionIndex < 20) {
        return g_pControlActionNames[nActionIndex];
    }
    return 0;
}
