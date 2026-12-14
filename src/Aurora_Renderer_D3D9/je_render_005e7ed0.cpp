// Function: je_render_005e7ed0
// Address:  0x005e7ed0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:30:18.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7ed0
/*
 * Notes:
 * Bitmask flag mutator (`CAurD3D9Renderer::SetRenderPassBit`) in `Aurora_Renderer_D3D9.cpp` (VA 0x005e7ed0, 40 bytes) that sets or clears a single indexed bit inside a 32-bit renderer state/pass bitmask at offset `+0x49c`.
 * 
 * Calling convention & layout: Standard `__thiscall` (`this` in `ECX`) taking two stack parameters (`uint32_t nBitIndex` at `[esp+0x4]` and `bool bEnabled` at `[esp+0x8]`) and cleaning 8 bytes on return (`ret 0x8`). Mutates the 32-bit unsigned bitfield `m_nRenderPassMask` located at `this + 0x49c`.
 * 
 * Algorithm & side effects: Saves `this` into `EDX` so `ECX` can hold the shift count `nBitIndex`, computes the single-bit mask `nMask = 1 << nBitIndex` in `EAX`, and tests `bEnabled`. If `bEnabled != false`, sets the bit with `m_nRenderPassMask |= nMask` and returns. Otherwise inverts `nMask` (`~nMask`) and clears the bit with `m_nRenderPassMask &= ~nMask`, then returns. No other object or global state is modified.
 * 
 * Edge cases & invariants: Expects `nBitIndex` in `[0, 31]`; on x86, `shl eax, cl` masks the shift count modulo 32 (`nBitIndex & 31`), so out-of-range indices wrap around rather than producing a zero mask.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), hoisting `uint32_t nMask = 1 << nBitIndex` before the `if (bEnabled)` branch emits `mov edx, ecx; mov ecx, [esp+4]; mov eax, 1; shl eax, cl; cmp BYTE PTR [esp+8], 0; je`, followed by two separate `ret 0x8` epilogues for the `or` and `not`/`and` paths.
 */

#include "je_common.h"

class CAurD3D9Renderer {
public:
    uint8_t m_aPad000[0x49c];
    uint32_t m_nRenderPassMask;

    void SetRenderPassBit(uint32_t nBitIndex, bool bEnabled);
};

void CAurD3D9Renderer::SetRenderPassBit(uint32_t nBitIndex, bool bEnabled) {
    uint32_t nMask = 1 << nBitIndex;
    if (bEnabled) {
        m_nRenderPassMask |= nMask;
    } else {
        m_nRenderPassMask &= ~nMask;
    }
}
