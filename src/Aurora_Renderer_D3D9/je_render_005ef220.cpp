// Function: je_render_005ef220
// Address:  0x005ef220 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:18:38.553Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef220
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRendererD3D9::GetViewportRect (VA 0x005EF220, 51 bytes, Aurora_Renderer_D3D9.cpp) is a const 4-component state getter on the Direct3D 9 Aurora renderer object. It is paired immediately with an identical-structure sibling getter at VA 0x005EF260 reading the next 16-byte block at offsets `+0x330..+0x33C` (e.g., secondary viewport/scissor or render-region bounds).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to the `CAuroraRendererD3D9` renderer instance.
 * - `pX` ([esp+4]): Non-null output pointer receiving the 32-bit value at `this + 0x320` (`m_nViewportX`).
 * - `pY` ([esp+8]): Non-null output pointer receiving the 32-bit value at `this + 0x324` (`m_nViewportY`).
 * - `pWidth` ([esp+12]): Non-null output pointer receiving the 32-bit value at `this + 0x328` (`m_nViewportWidth`).
 * - `pHeight` ([esp+16]): Non-null output pointer receiving the 32-bit value at `this + 0x32C` (`m_nViewportHeight`).
 * 
 * Algorithm & Edge Cases:
 * Unconditionally dereferences all four output pointers in order and copies the four contiguous 32-bit fields from `+0x320..+0x32C`. No null-pointer checks are performed; callers must supply valid writable pointers (or references, which share identical ABI).
 * 
 * Compiler Codegen:
 * Compiled as a leaf `__thiscall` method (`ret 0x10`, zero stack frame) under MSVC .NET 2003 `/O2`. For the first three stores, MSVC loads the member into `eax`, loads the destination pointer into `edx`, and stores `[edx] = eax`. For the final store, because `this` (`ecx`) is dead after reading `[ecx+0x32C]`, MSVC reuses `ecx` to hold `[esp+0x10]` before executing `ret 0x10`.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    unsigned char m_pad000[0x320];
    int m_nViewportX;
    int m_nViewportY;
    int m_nViewportWidth;
    int m_nViewportHeight;

    void GetViewportRect(int* pX, int* pY, int* pWidth, int* pHeight) const;
};

void CAuroraRendererD3D9::GetViewportRect(int* pX, int* pY, int* pWidth, int* pHeight) const {
    *pX = m_nViewportX;
    *pY = m_nViewportY;
    *pWidth = m_nViewportWidth;
    *pHeight = m_nViewportHeight;
}
