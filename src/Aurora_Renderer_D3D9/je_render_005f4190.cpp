// Function: je_render_005f4190
// Address:  0x005f4190 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:58:19.521Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4190
/*
 * Notes:
 * Subsystem & Role:
 * Aurora D3D9 renderer mesh buffer cleanup method (`CAurMeshBuffers::ReleaseBuffers`). Releases up to six heap-allocated geometry/attribute buffers owned by a mesh object and clears each pointer to `NULL` to prevent dangling references or double frees.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CAurMeshBuffers` instance.
 *   - `+0x3C`: `void* m_pPositionBuf`.
 *   - `+0x40`: `void* m_pNormalBuf`.
 *   - `+0x44`: `void* m_pColorBuf`.
 *   - `+0x48`: `void* m_pTexCoord0Buf`.
 *   - `+0x4C`: `void* m_pTexCoord1Buf`.
 *   - `+0x50`: `void* m_pIndexBuf`.
 * - External helper `FreeRenderBuffer(void*)` (`0x599690`, `__cdecl`): frees a renderer-allocated buffer block.
 * 
 * Algorithm & Side Effects:
 * - Sequentially checks each of the six buffer pointers at offsets `+0x3C` through `+0x50`. For every non-null pointer, invokes `FreeRenderBuffer(ptr)` and resets the member field to `NULL`.
 * - Safe to call repeatedly (idempotent) or on partially initialized mesh objects.
 * 
 * Compiler Codegen Details:
 * - MSVC preserves `esi` (`this`) and `edi` (`0`, via `xor edi, edi`), reusing `edi` for all six null comparisons (`cmp eax, edi`) and all six null-clearing stores (`mov [esi+0xXX], edi`), with `add esp, 0x4` after each `__cdecl` `FreeRenderBuffer` call.
 */

extern void FreeRenderBuffer(void* pBuffer);

class CAurMeshBuffers {
public:
    unsigned char m_pad00[0x3C];
    void* m_pPositionBuf;
    void* m_pNormalBuf;
    void* m_pColorBuf;
    void* m_pTexCoord0Buf;
    void* m_pTexCoord1Buf;
    void* m_pIndexBuf;

    void ReleaseBuffers();
};

void CAurMeshBuffers::ReleaseBuffers() {
    if (m_pPositionBuf != 0) {
        FreeRenderBuffer(m_pPositionBuf);
        m_pPositionBuf = 0;
    }
    if (m_pNormalBuf != 0) {
        FreeRenderBuffer(m_pNormalBuf);
        m_pNormalBuf = 0;
    }
    if (m_pColorBuf != 0) {
        FreeRenderBuffer(m_pColorBuf);
        m_pColorBuf = 0;
    }
    if (m_pTexCoord0Buf != 0) {
        FreeRenderBuffer(m_pTexCoord0Buf);
        m_pTexCoord0Buf = 0;
    }
    if (m_pTexCoord1Buf != 0) {
        FreeRenderBuffer(m_pTexCoord1Buf);
        m_pTexCoord1Buf = 0;
    }
    if (m_pIndexBuf != 0) {
        FreeRenderBuffer(m_pIndexBuf);
        m_pIndexBuf = 0;
    }
}
