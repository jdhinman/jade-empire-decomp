// Function: je_render_0062fb10
// Address:  0x0062fb10 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:45.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fb10
/*
 * Notes:
 * Purpose: Marks bit 2 (mask 0x04) in a state or dirty-tracking byte of the Direct3D 9 renderer instance (CAuroraRendererD3D9) in Aurora_Renderer_D3D9.cpp, called from je_render_005baa00 to flag deferred renderer state invalidation or update. Struct layout: offset 0x1e5 (485 bytes) holds a uint8_t flags field (or the second byte of a 32-bit flags word at 0x1e4 corresponding to mask 0x400). ABI and codegen rationale: As a non-static member function with zero parameters, MSVC .NET 2003 (/O2 /Oy) passes the instance pointer in ECX using __thiscall and emits a single memory-immediate byte OR instruction followed by a plain near return (ret), requiring no prologue, epilogue, or stack cleanup. Edge cases: Assumes ECX points to a valid CAuroraRendererD3D9 object; the operation is idempotent and preserves all other bits in the flags byte.
 */

#include "je_common.h"

struct CAuroraRendererD3D9 {
    uint8_t m_pad[0x1e5];
    uint8_t m_nDirtyFlags;

    void sub_0062fb10();
};

void CAuroraRendererD3D9::sub_0062fb10() {
    m_nDirtyFlags |= 0x04;
}
