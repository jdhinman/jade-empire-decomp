// Function: je_render_0059ce30
// Address:  0x0059ce30 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:24:21.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ce30
/*
 * Notes:
 * Constructor (`CAuroraRenderBucket::CAuroraRenderBucket`) for a 32-byte (`0x20`) Aurora renderer container that allocates a single 72-byte (`0x48`) heap slab holding six 12-byte channel/list blocks and initializes six interior pointers to each 12-byte slice.
 * 
 * Signature & ABI (`__thiscall` constructor, `this` in ECX, returns `this` in EAX, plain `ret`):
 * - Allocates `0x48` bytes (`6 * sizeof(CAuroraChannelBlock)`) via `malloc` (`0x006b27aa`).
 * - Populates six consecutive pointer fields at `this+0x00` through `this+0x14` (`m_pChannel0`..`m_pChannel5`) pointing to `pBlocks + 0x00`, `+0x0c`, `+0x18`, `+0x24`, `+0x30`, and `+0x3c`.
 * - Zero-initializes the entire 72-byte heap block via `memset(pBlocks, 0, 0x48)`, which MSVC 7.1 (`/Oi /O2`) expands inline to `xor eax, eax; mov ecx, 0x12; rep stosd` using `edi = pBlocks`.
 * - Clears `m_nActiveFlags` (`+0x18`) and `m_nStateFlags` (`+0x1c`) to `0` using the already-zeroed `eax`, then returns `this` (`esi`) in `eax`.
 * 
 * Note: because all six pointers point into one contiguous `malloc` block rooted at `m_pChannel0`, the destructor only needs to free `m_pChannel0`.
 */

#include "je_common.h"
#include <string.h>

extern "C" void* __cdecl malloc(uint32_t nSize);

struct CAuroraChannelBlock {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
};

class CAuroraRenderBucket {
public:
    CAuroraChannelBlock* m_pChannel0;
    CAuroraChannelBlock* m_pChannel1;
    CAuroraChannelBlock* m_pChannel2;
    CAuroraChannelBlock* m_pChannel3;
    CAuroraChannelBlock* m_pChannel4;
    CAuroraChannelBlock* m_pChannel5;
    uint32_t m_nActiveFlags;
    uint32_t m_nStateFlags;

    CAuroraRenderBucket();
};

CAuroraRenderBucket::CAuroraRenderBucket() {
    CAuroraChannelBlock* pBlocks = (CAuroraChannelBlock*)malloc(sizeof(CAuroraChannelBlock) * 6);
    m_pChannel0 = &pBlocks[0];
    m_pChannel1 = &pBlocks[1];
    m_pChannel2 = &pBlocks[2];
    m_pChannel3 = &pBlocks[3];
    m_pChannel4 = &pBlocks[4];
    m_pChannel5 = &pBlocks[5];
    memset(pBlocks, 0, sizeof(CAuroraChannelBlock) * 6);
    m_nActiveFlags = 0;
    m_nStateFlags = 0;
}
