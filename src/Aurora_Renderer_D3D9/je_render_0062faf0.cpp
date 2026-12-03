// Function: je_render_0062faf0
// Address:  0x0062faf0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:51.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062faf0
/*
 * Notes:
 * Purpose: Marks bit 0x40 (1 << 6) in a 32-bit renderer state or dirty-flag bitmask on the Direct3D 9 renderer object (`CAuroraRendererD3D9`), invoked from `je_render_005baa00` to flag a deferred render/device state update. Struct layout: `m_nStateFlags` (`uint32_t`) resides at byte offset `0x1e4` (484 bytes) relative to `this`. ABI & Codegen: Standard MSVC .NET 2003 `__thiscall` non-static member function taking `this` in `ECX` with zero stack parameters and `void` return, compiling directly under `/O2 /Oy` to an in-place memory-immediate `or DWORD PTR [ecx+0x1e4], 0x40` followed by near `ret` with no frame pointer or stack cookie overhead. Edge cases: Assumes valid non-null `this` pointer in `ECX` and single-threaded renderer access since the read-modify-write `OR` is not `LOCK`-prefixed.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    void sub_0062faf0();
private:
    uint8_t m_pad[0x1e4];
    uint32_t m_nStateFlags;
};

void CAuroraRendererD3D9::sub_0062faf0() {
    m_nStateFlags |= 0x40;
}
