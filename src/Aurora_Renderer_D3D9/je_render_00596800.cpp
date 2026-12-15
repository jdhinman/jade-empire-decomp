// Function: je_render_00596800
// Address:  0x00596800 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:02:56.127Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596800
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraDisplayConfig::CAuroraDisplayConfig` (`Aurora_Renderer_D3D9.cpp`) is the default constructor for the D3D9 renderer's display and graphics configuration struct, invoked during static initialization and UI display-options setup.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`, returned in `EAX`): pointer to `CAuroraDisplayConfig` (36 bytes):
 *   - `+0x00`: `m_nDisplayMode` (`int`, initialized to `0`).
 *   - `+0x04`: `m_nWidth` (`int`, initialized to `640` / `0x280`).
 *   - `+0x08`: `m_nHeight` (`int`, initialized to `480` / `0x1E0`).
 *   - `+0x0C`: `m_nBackBufferCount` (`int`, initialized to `1`).
 *   - `+0x10`: `m_nRefreshRate` (`int`, initialized to `60` / `0x3C`).
 *   - `+0x14..+0x18`: five 1-byte `bool` flags initialized to `false, false, false, true, false` (followed by 3 bytes of natural struct alignment padding before `+0x1C`).
 *   - `+0x1C`: `m_nAntiAliasLevel` (`int`, initialized to `0`).
 *   - `+0x20..+0x23`: four 1-byte `bool` flags initialized to `true, true, true, false`.
 * 
 * Algorithm & Side Effects:
 * Populates all fields with safe baseline defaults (`640x480` at `60 Hz`, single back buffer, default feature toggles) and returns `this` in `EAX` per C++ constructor ABI.
 * 
 * Edge Cases & Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` hoists `0` into `ECX` (`xor ecx, ecx`) and `1` into `EDX` (`mov edx, 1`), reusing `ECX`/`CL` and `EDX`/`DL` across all zero/one integer and boolean stores without touching the stack, yielding an exact 19-instruction match.
 */

#include "je_common.h"

struct CAuroraDisplayConfig {
    int m_nDisplayMode;
    int m_nWidth;
    int m_nHeight;
    int m_nBackBufferCount;
    int m_nRefreshRate;
    bool m_bVSync;
    bool m_bWindowed;
    bool m_bTripleBuffer;
    bool m_bHardwareTnL;
    bool m_bSoftShadows;
    int m_nAntiAliasLevel;
    bool m_bFrameBufferEffects;
    bool m_bBloom;
    bool m_bVertexShaders;
    bool m_bForceLowDetail;

    CAuroraDisplayConfig();
};

CAuroraDisplayConfig::CAuroraDisplayConfig() {
    m_nDisplayMode = 0;
    m_nWidth = 640;
    m_nHeight = 480;
    m_nBackBufferCount = 1;
    m_nRefreshRate = 60;
    m_bVSync = false;
    m_bWindowed = false;
    m_bTripleBuffer = false;
    m_bHardwareTnL = true;
    m_bSoftShadows = false;
    m_nAntiAliasLevel = 0;
    m_bFrameBufferEffects = true;
    m_bBloom = true;
    m_bVertexShaders = true;
    m_bForceLowDetail = false;
}
