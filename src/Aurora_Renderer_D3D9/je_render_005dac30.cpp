// Function: je_render_005dac30
// Address:  0x005dac30 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:17:43.701Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dac30
/*
 * Notes:
 * CAuroraScreenCoord::GetNormalizedPosition (VA 0x005dac30, 73 bytes, Aurora_Renderer_D3D9.cpp) converts integer pixel coordinates stored on a renderer/UI coordinate object into normalized floating-point screen coordinates relative to the active display mode resolution.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CAuroraScreenCoord*`): Coordinate/viewport object storing `int32_t m_nPixelX` at offset `+0x4` and `int32_t m_nPixelY` at offset `+0x8`.
 * - `pfOutX` (`[esp+0x8]`, `float*`): Output pointer receiving the normalized horizontal coordinate `m_nPixelX / width`.
 * - `pfOutY` (`[esp+0xc]`, `float*`): Output pointer receiving the normalized vertical coordinate `m_nPixelY / height`.
 * - Globals:
 *   - `g_nCurrentDisplayMode` (`0x0079bf60`, `int16_t`): Active index into the renderer's display/viewport mode table.
 *   - `g_aDisplayModes` (`0x0079df6c`, array of 10-byte `SDisplayModeInfo` records): Indexed by `g_nCurrentDisplayMode * 10` (`lea r, [eax+eax*4]; [r*2 + base]`), with `int16_t m_nWidth` at `+0x0` (`0x0079df6c`) and `int16_t m_nHeight` at `+0x2` (`0x0079df6e`).
 * 
 * Algorithm & Edge Cases:
 * - Computes `*pfOutX = (float)m_nPixelX / (float)g_aDisplayModes[g_nCurrentDisplayMode].m_nWidth` and `*pfOutY = (float)m_nPixelY / (float)g_aDisplayModes[g_nCurrentDisplayMode].m_nHeight`.
 * - Performs no null-pointer validation on `pfOutX`/`pfOutY` and no divide-by-zero guard on the active mode dimensions; callers must ensure a valid display mode is selected and both output pointers are non-null.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy`) allocates a 4-byte scratch slot via `push ecx`, loads `m_nPixelX`/`m_nPixelY` directly with `fild DWORD PTR`, sign-extends the 16-bit table dimensions to 32-bit stack temps (`[esp]` and dead argument slot `[esp+0x8]`) for `fidiv DWORD PTR`, and reloads `g_nCurrentDisplayMode` after `*pfOutX` due to conservative pointer aliasing.
 */

#include "je_common.h"

struct SDisplayModeInfo {
    int16_t m_nWidth;
    int16_t m_nHeight;
    int16_t m_nBitDepth;
    int16_t m_nRefreshRate;
    int16_t m_nFlags;
};

extern int16_t g_nCurrentDisplayMode;
extern SDisplayModeInfo g_aDisplayModes[];

class CAuroraScreenCoord {
public:
    int32_t m_nReserved;
    int32_t m_nPixelX;
    int32_t m_nPixelY;

    void GetNormalizedPosition(float* pfOutX, float* pfOutY);
};

void CAuroraScreenCoord::GetNormalizedPosition(float* pfOutX, float* pfOutY) {
    *pfOutX = (float)m_nPixelX / (float)g_aDisplayModes[g_nCurrentDisplayMode].m_nWidth;
    *pfOutY = (float)m_nPixelY / (float)g_aDisplayModes[g_nCurrentDisplayMode].m_nHeight;
}
