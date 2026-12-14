// Function: je_render_00647b30
// Address:  0x00647b30 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:32:43.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647b30
/*
 * Notes:
 * CAurD3D9ParamTable::GetParam (Aurora_Renderer_D3D9.cpp, VA 0x00647b30, 32 bytes) performs bounds-checked indexing into an embedded 8-entry array of 16-byte Vector4/parameter structs starting at offset +0x40.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora Direct3D 9 renderer (`Aurora_Renderer_D3D9.cpp`). Provides safe indexed access to an inline fixed-capacity array of 16-byte rendering parameter entries (e.g., shader constants, color/vector slots, or texture stage descriptors) guarded by a signed count field at offset +0xc0.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CAurD3D9ParamTable` instance.
 * - `nIndex` (`[esp+0x4]`, 4 bytes, callee-cleaned via `ret 0x4`): signed integer index into the parameter array.
 * - `+0x40` (`m_aParams`): contiguous array of 8 16-byte (`0x10`) `Vector4` entries spanning offsets `+0x40`..`+0xbf`.
 * - `+0xc0` (`m_nParamCount`): signed 32-bit count of currently valid entries in `m_aParams`.
 * - Returns `Vector4*` in EAX (`&m_aParams[nIndex]`), or `NULL` (`0`) if out of bounds.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nIndex` into EAX and checks `nIndex < 0` (`test eax, eax; jl`) and `nIndex >= m_nParamCount` (`cmp eax, DWORD PTR [ecx+0xc0]; jge`).
 * 2. If either bounds check fails, returns `NULL` (`xor eax, eax; ret 0x4`).
 * 3. Otherwise computes `this + 0x40 + nIndex * 0x10` and returns the pointer (`ret 0x4`). Pure read-only accessor with no side effects.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Because `0x40 == 4 * 0x10`, MSVC factors the base offset `+0x40` inside the shift, emitting `add eax, 0x4; shl eax, 0x4; add eax, ecx` instead of a separate `lea` displacement.
 */

#include "je_common.h"

class CAurD3D9ParamTable {
public:
    unsigned char m_pad00[0x40];
    Vector4 m_aParams[8];
    int m_nParamCount;

    Vector4* GetParam(int nIndex);
};

Vector4* CAurD3D9ParamTable::GetParam(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nParamCount) {
        return 0;
    }
    return &m_aParams[nIndex];
}
