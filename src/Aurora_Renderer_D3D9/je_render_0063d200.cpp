// Function: je_render_0063d200
// Address:  0x0063d200 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:44:29.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d200
/*
 * Notes:
 * CAurD3D9BufferManager::GetBufferSize (Aurora_Renderer_D3D9.cpp, 0x0063D200, 41B) returns the allocated byte size of a Direct3D 9 buffer identified by a packed 32-bit handle.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): D3D9 buffer manager singleton (accessed via 0x0063DBD0).
 *   - `+0x00`: first-pool capacity; `+0x18`: `uint32_t* m_pStaticBufferSizes` (handles with bit 31 set).
 *   - `+0x20`: second-pool capacity; `+0x30`: D3D9 COM buffer array (released via `IUnknown::Release`); `+0x38`: `uint32_t* m_pDynamicBufferSizes` (handles with bit 31 clear); `+0x44`: shadow data array.
 * - `nHandle` (`[esp+0x4]`, `uint32_t`): `0xFFFFFFFF` is the invalid sentinel; bit 31 (`0x80000000`) selects the pool; bits 0..30 give the zero-based slot index.
 * 
 * Algorithm & Callers:
 * Returns `0` if `nHandle == 0xFFFFFFFF`. If `(nHandle & 0x80000000u)` is set, masks with `0x7FFFFFFFu` and reads `m_pStaticBufferSizes[index]`; otherwise reads `m_pDynamicBufferSizes[nHandle]`. Called by the buffer reservation path (0x005C8180) to verify whether the active buffer covers `count * 12` bytes before reallocating.
 * 
 * Edge Cases & Codegen:
 * No bounds check is performed against pool capacity. Testing bit 31 via `uint32_t` mask `(nHandle & 0x80000000u)` causes MSVC 7.1 `/O2` to emit `test eax, eax; jns` rather than `jge` (signed `< 0`), with inline `ret 4` epilogues for all three paths.
 */

#include "je_common.h"

class CAurD3D9BufferManager {
public:
    uint32_t m_nStaticPoolCapacity;
    uint32_t m_aStaticPoolState[5];
    uint32_t* m_pStaticBufferSizes;
    void** m_pStaticBufferData;
    uint32_t m_nDynamicPoolCapacity;
    uint32_t m_aDynamicPoolState[3];
    void** m_pDynamicD3DBuffers;
    uint32_t m_nDynamicPoolMeta;
    uint32_t* m_pDynamicBufferSizes;
    uint32_t m_aDynamicPoolTail[2];
    void** m_pDynamicShadowData;

    uint32_t GetBufferSize(uint32_t nHandle);
};

uint32_t CAurD3D9BufferManager::GetBufferSize(uint32_t nHandle) {
    if (nHandle == 0xFFFFFFFFu) {
        return 0;
    }
    if (nHandle & 0x80000000u) {
        return m_pStaticBufferSizes[nHandle & 0x7FFFFFFFu];
    }
    return m_pDynamicBufferSizes[nHandle];
}
