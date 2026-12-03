// Function: je_render_0064bc50
// Address:  0x0064bc50 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:46.226Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064bc50
/*
 * Notes:
 * Purpose: Consumes (reads and resets) a 1-byte boolean state flag on a renderer/D3D9 object (or small helper subobject in Aurora_Renderer_D3D9.cpp), returning the previous value before clearing it to false.
 * 
 * Struct offsets: +0x00..+0x07 (8 bytes unknown fields/vptr/header), +0x08 (`bool m_bFlag`, 1 byte).
 * 
 * ABI & Codegen rationale: Compiled as an MSVC .NET 2003 `__thiscall` non-static member function (`this` passed in `ECX`, 0 stack arguments, plain `ret`). Storing the 1-byte `bool` into `AL` before overwriting `[ECX+0x8]` with `0` avoids a branch and emits the exact 8-byte sequence `mov al, [ecx+8]; mov byte ptr [ecx+8], 0; ret` under `/O2 /Oy`.
 * 
 * Edge cases: Not thread-safe (non-atomic read-then-clear); callers must supply a valid non-null `this` pointer in `ECX`, as null `this` will fault on `[ECX+0x8]`. Repeated consecutive calls return `false` after the first call clears the flag.
 */

#include "je_common.h"

struct CAuroraRendererD3D9 {
    uint8_t pad_0[8];
    bool m_bFlag;

    bool sub_0064bc50();
};

bool CAuroraRendererD3D9::sub_0064bc50() {
    bool prev = m_bFlag;
    m_bFlag = false;
    return prev;
}
