// Function: je_render_00645060
// Address:  0x00645060 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:04:26.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645060
/*
 * Notes:
 * Resource cleanup / destructor routine (CRenderBatchBuffer::Clear) in the BioWare Aurora D3D9 renderer subsystem (Aurora_Renderer_D3D9). Deallocates an embedded dynamic array buffer at +0x14..+0x1c and tail-calls cleanup on a sibling sub-object at +0x04.
 * 
 * Parameters & Layout:
 * Uses __thiscall (this in ECX, 0 stack arguments, void return):
 * - 0x04..0x13: CRenderSubBuffer m_subBuffer - embedded 16-byte sub-object released via 0x00643180.
 * - 0x14: void* m_pElements - heap-allocated array pointer (STL vector _Myfirst or CExoArrayList m_pElements).
 * - 0x18: uint32_t m_nCount - element count / _Mylast pointer, reset to 0.
 * - 0x1c: uint32_t m_nCapacity - allocated capacity / _Myend pointer, reset to 0.
 * Callees:
 * - 0x006b450d: CRT operator delete / free (__cdecl, caller cleans 4 bytes with add esp, 4).
 * - 0x00643180: CRenderSubBuffer::Release() (__thiscall on this + 0x04).
 * 
 * Algorithm & Codegen:
 * Saves this in ESI, checks m_pElements != NULL, and frees it via 0x006b450d if non-null. Unconditionally zeroes m_pElements, m_nCount, and m_nCapacity (offsets +0x14, +0x18, +0x1c), computes lea ecx, [esi+0x4], restores ESI, and performs a sibling tail-call jmp 0x00643180 with no SEH frame overhead.
 */

extern "C" void free(void* pBlock);

class CRenderSubBuffer {
public:
    uint8_t m_data[0x10];
    void Release();
};

class CRenderBatchBuffer {
public:
    uint32_t         m_nHeader;    // 0x00
    CRenderSubBuffer m_subBuffer;  // 0x04..0x13
    void*            m_pElements;  // 0x14
    uint32_t         m_nCount;     // 0x18
    uint32_t         m_nCapacity;  // 0x1c

    void Clear();
};

void CRenderBatchBuffer::Clear() {
    if (m_pElements != 0) {
        free(m_pElements);
    }
    m_pElements = 0;
    m_nCount    = 0;
    m_nCapacity = 0;
    m_subBuffer.Release();
}
