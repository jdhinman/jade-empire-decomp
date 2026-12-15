// Function: je_render_005ff880
// Address:  0x005ff880 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:18:13.686Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff880
/*
 * Notes:
 * TransformVectorRef is a D3D9 Aurora math/renderer adapter wrapper in Aurora_Renderer_D3D9.cpp that accepts a pointer to a 16-byte `Vector4`, dereferences it to pass it by value to an underlying transformation helper, and returns the destination pointer `pOut`.
 * 
 * Signature & ABI:
 * - Calling convention: __cdecl (4 stack parameters: `Vector4* pOut` at `[esp+0x4]`, `const Vector4* pInput` at `[esp+0x8]`, `int nParam1` at `[esp+0xC]`, `int nParam2` at `[esp+0x10]`; returns `Vector4*` in EAX; caller cleans stack).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nParam2`, `nParam1`, and `pInput` into `eax`, `ecx`, `edx`, saves `esi`, and loads `pOut` into `esi`.
 * 2. Pushes `nParam2` and `nParam1`, reserves `0x10` bytes on the stack (`sub esp, 0x10`), and copies all four 32-bit components of `*pInput` (`+0x00..+0x0C`) into the outgoing by-value argument slot.
 * 3. Pushes `pOut` (`esi`), invokes `TransformVectorByMatrix(pOut, *pInput, nParam1, nParam2)`, cleans `0x1C` bytes of arguments (`add esp, 0x1c`), and returns `pOut` in `eax`.
 * 
 * Edge Cases & Codegen:
 * - Dereferences `pInput` unconditionally, assuming a valid non-null source pointer.
 * - Taking `Vector4* pOut` explicitly and returning `pOut` (rather than returning `Vector4` by value) avoids MSVC 7.1's temporary-copy epilogue and matches all 23 instructions including interleaved `push esi` before the final component store.
 */

#include "je_common.h"

extern void TransformVectorByMatrix(Vector4* pOut, Vector4 vInput, int nParam1, int nParam2);

Vector4* TransformVectorRef(Vector4* pOut, const Vector4* pInput, int nParam1, int nParam2) {
    TransformVectorByMatrix(pOut, *pInput, nParam1, nParam2);
    return pOut;
}
