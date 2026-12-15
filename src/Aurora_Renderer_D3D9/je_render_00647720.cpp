// Function: je_render_00647720
// Address:  0x00647720 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:06:14.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647720
/*
 * Notes:
 * CRenderStateCache::CRenderStateCache (0x00647720, 66 bytes, Aurora_Renderer_D3D9.cpp) is a C++ default constructor that initializes a renderer state/slot table object during static/runtime startup (called from CRT dynamic initializer 0x006dfef0).
 * 
 * Signature & ABI:
 * - __thiscall constructor (this in ECX, 0 stack args, plain `ret`), returning `this` in EAX as required by the MSVC C++ constructor ABI.
 * 
 * Key struct fields and offsets:
 * - this+0x00..0x1F (m_aPrimarySlots[8]): 32-byte array of 8 32-bit slots zero-initialized at construction.
 * - this+0x20..0x3F (m_aSecondarySlots[8]): 32-byte array of 8 32-bit slots zero-initialized before m_aPrimarySlots.
 * - this+0x40..0xBF: 128-byte region left uninitialized by this constructor.
 * - this+0xC0 (m_nActiveCount): 32-bit integer field initialized to 0.
 * 
 * Algorithm & side effects:
 * 1. Sets `m_nActiveCount = 0` at `[this+0xC0]`.
 * 2. Zeroes the 32-byte secondary slot array at `[this+0x20]` using `memset(m_aSecondarySlots, 0, 32)`.
 * 3. Zeroes the 32-byte primary slot array at `[this+0x00]` using `memset(m_aPrimarySlots, 0, 32)`.
 * 4. Returns `this` in EAX.
 * 
 * Codegen notes:
 * Under MSVC 7.1 (/O2 /Oi /Oy), each 32-byte constant-zero `memset` expands inline to 8 unrolled `mov DWORD PTR [edx+offset], ecx` stores using a shared `xor ecx, ecx`, avoiding callee-saved `EDI` spill overhead for `rep stosd`.
 */

#include "je_common.h"
#include <string.h>

class CRenderStateCache {
public:
    uint32_t m_aPrimarySlots[8];
    uint32_t m_aSecondarySlots[8];
    uint8_t m_pad40[0x80];
    int32_t m_nActiveCount;

    CRenderStateCache();
};

CRenderStateCache::CRenderStateCache() {
    m_nActiveCount = 0;
    memset(m_aSecondarySlots, 0, sizeof(m_aSecondarySlots));
    memset(m_aPrimarySlots, 0, sizeof(m_aPrimarySlots));
}
