// Function: je_render_0059cf20
// Address:  0x0059cf20 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:13:07.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cf20
/*
 * Notes:
 * Default constructor (`CAuroraRenderObject::CAuroraRenderObject`) in the Direct3D 9 Aurora renderer subsystem (`Aurora_Renderer_D3D9.cpp`, located near normalization cube map initialization). Initializes core state fields and increments a global live-instance counter.
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Pointer to the render object instance being constructed (at least 20 bytes).
 * - `+0x00`, `+0x04`, `+0x08` (`m_nField0`, `m_nField4`, `m_nField8`): Three 32-bit state/handle fields zero-initialized in the member initializer list.
 * - `+0x0C` (`m_nFieldC`): Unmodified by this constructor (left to derived initialization or runtime setup).
 * - `+0x10` (`m_nField10`): 32-bit state/pointer field zeroed after the global counter increment.
 * - Global `g_nAuroraRenderObjectCount` (`0x0076ED10`): 32-bit global instance counter incremented by 1 on construction.
 * 
 * Algorithm and Side Effects:
 * - Preserves `this` in `EAX` per the MSVC `__thiscall` constructor return convention and zeroes `ECX` once (`xor ecx, ecx`) to reuse across all four zero-stores.
 * - Stores `0` to `+0x00`, `+0x04`, `+0x08`, increments `g_nAuroraRenderObjectCount`, stores `0` to `+0x10`, and returns `this`.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC .NET 2003 with `/O2 /Ob2 /Oy /G7` (Pentium 4 tuning), `g_nAuroraRenderObjectCount++` emits `add dword ptr [addr], 1` instead of `inc` to avoid partial EFLAGS stalls, and zero CSE across four stores emits `xor ecx, ecx` for an exact 8-instruction, 23-byte match.
 */

#include "je_common.h"

extern uint32_t g_nAuroraRenderObjectCount;

struct CAuroraRenderObject {
    uint32_t m_nField0;
    uint32_t m_nField4;
    uint32_t m_nField8;
    uint32_t m_nFieldC;
    uint32_t m_nField10;

    CAuroraRenderObject();
};

CAuroraRenderObject::CAuroraRenderObject()
    : m_nField0(0), m_nField4(0), m_nField8(0) {
    g_nAuroraRenderObjectCount++;
    m_nField10 = 0;
}
