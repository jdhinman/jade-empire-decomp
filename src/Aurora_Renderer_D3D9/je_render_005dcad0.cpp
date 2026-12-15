// Function: je_render_005dcad0
// Address:  0x005dcad0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:59:49.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dcad0
/*
 * Notes:
 * Render stream/cache reset method (`CRenderMeshCache::ResetStream`) in `Aurora_Renderer_D3D9.cpp` that frees an existing render buffer, reinitializes an embedded resource stream sub-object, and resets five cached index slots to `-1`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, preserved in `esi`): `CRenderMeshCache*` with:
 *   - `+0x04`: `CRenderResourceStream m_stream` (embedded sub-object, addressed via `edi = esi + 4`)
 *   - `+0x40`: `void* m_pBuffer` (heap/render buffer freed via `ReleaseRenderBuffer` when non-null)
 *   - `+0x64..+0x74`: five 32-bit cached index slots (`m_nSlot64`, `m_nSlot68`, `m_nSlot6c`, `m_nSlot70`, `m_nSlot74`)
 * - `pSource` (`[esp+4]`, `[esp+0xc]` after `push esi; push edi`): source handle/pointer forwarded to `m_stream.Initialize(pSource, 0, 0, 0)`.
 * 
 * Algorithm & Side Effects:
 * If `m_pBuffer != 0`, releases it via cdecl `ReleaseRenderBuffer(m_pBuffer)` (note: `m_pBuffer` itself is not nulled here). Calls `m_stream.Clear()` followed by `m_stream.Initialize(pSource, 0, 0, 0)`, then assigns `-1` to `m_nSlot74`, `m_nSlot70`, `m_nSlot6c`, `m_nSlot64`, and `m_nSlot68`.
 * 
 * Compiler Codegen:
 * Compiled as `__thiscall` (`ret 0x4`), saving `esi`/`edi`. MSVC 7.1 caches `&m_stream` in `edi` across both sub-object calls and uses `or eax, 0xffffffff` to load `-1` once for all five trailing field stores.
 */

#include "je_common.h"

extern "C" void ReleaseRenderBuffer(void* pBuffer);

class CRenderResourceStream {
public:
    unsigned char m_pad00[0x3c];

    void Clear();
    void Initialize(void* pSource, int nFlags, int nOffset, int nLength);
};

class CRenderMeshCache {
public:
    unsigned char m_pad00[0x04];
    CRenderResourceStream m_stream;
    void* m_pBuffer;
    unsigned char m_pad44[0x20];
    int m_nSlot64;
    int m_nSlot68;
    int m_nSlot6c;
    int m_nSlot70;
    int m_nSlot74;

    void ResetStream(void* pSource);
};

void CRenderMeshCache::ResetStream(void* pSource) {
    if (m_pBuffer != 0) {
        ReleaseRenderBuffer(m_pBuffer);
    }
    m_stream.Clear();
    m_stream.Initialize(pSource, 0, 0, 0);
    m_nSlot74 = -1;
    m_nSlot70 = -1;
    m_nSlot6c = -1;
    m_nSlot64 = -1;
    m_nSlot68 = -1;
}
