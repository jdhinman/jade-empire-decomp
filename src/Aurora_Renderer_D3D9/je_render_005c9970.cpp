// Function: je_render_005c9970
// Address:  0x005c9970 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:31:13.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9970
/*
 * Notes:
 * Guarded reset for the renderer's global mode dword. The read-before-write matters: skipping the store when the value is already zero keeps change-detection flags and cache lines quiet, and any code that polls the global to detect transitions will not see a spurious write. Callers therefore cannot use this function to force a transition, which is why the guarded form is deliberate rather than an optimisation. Turning it into an unconditional clear is a two-instruction patch, and because the compare reads the same global that the store writes, this is the natural place to hook a mode reset back to the default after a level unload or a device loss. There are no parameters, no return value and no other side effects.
 */

extern int g_mode;
void ClearMode(void) { if (g_mode) g_mode = 0; }
