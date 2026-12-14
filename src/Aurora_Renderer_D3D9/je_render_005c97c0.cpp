// Function: je_render_005c97c0
// Address:  0x005c97c0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:18:13.146Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c97c0
/*
 * Notes:
 * GetRenderAmbientState (0x005c97c0, 51 bytes, Aurora_Renderer_D3D9.cpp) is a `__cdecl` getter in the Aurora D3D9 renderer that reads the current global ambient light RGB color vector and its packed 32-bit color/state value into caller-supplied output pointers.
 * 
 * Parameters & Global Data:
 * - `pOutColor` ([esp+0x4]): Optional pointer to a 12-byte `Vector3` receiving the three floating-point color components from `g_vAmbientColor` (`0x0075ec34..0x0075ec3c`, initialized to `(1.0f, 1.0f, 1.0f)`).
 * - `pOutPackedColor` ([esp+0x8]): Optional pointer to a 32-bit `uint32_t` receiving `g_nPackedAmbientColor` (`0x0076f874`, e.g., packed ARGB/D3DCOLOR).
 * 
 * Algorithm & Side Effects:
 * Pure read-only query with independent null guards on both output parameters:
 * 1. If `pOutColor != NULL`, performs a 3-dword copy of `g_vAmbientColor` into `*pOutColor`.
 * 2. If `pOutPackedColor != NULL`, copies `g_nPackedAmbientColor` into `*pOutPackedColor`.
 * 
 * Edge Cases & Codegen:
 * Either or both pointers may safely be null. Under MSVC 7.1 `/O2`, POD `Vector3` assignment emits three alternating `ecx`/`edx` dword loads and stores directly from the global addresses, followed by the second null check and `edx` copy, matching all 15 instructions and 51 bytes with zero stack delta.
 */

#include "je_common.h"

extern Vector3  g_vAmbientColor;
extern uint32_t g_nPackedAmbientColor;

void GetRenderAmbientState(Vector3* pOutColor, uint32_t* pOutPackedColor) {
    if (pOutColor) {
        *pOutColor = g_vAmbientColor;
    }
    if (pOutPackedColor) {
        *pOutPackedColor = g_nPackedAmbientColor;
    }
}
