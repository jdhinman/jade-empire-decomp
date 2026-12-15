// Function: je_render_00611250
// Address:  0x00611250 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:06:20.280Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611250
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraGeometryResource::ReleaseGeometryResources tears down allocated CPU and GPU buffers owned by an Aurora D3D9 geometry/mesh resource (Aurora_Renderer_D3D9.cpp) when its resident flag is set, resetting all handles to invalid sentinel values.
 * 
 * Parameters & Data Structures:
 * - this (ECX): Pointer to CAuroraGeometryResource with the following fields:
 *   - +0x02: unsigned char m_nStateFlags (bit 0x04 indicates allocated geometry buffers are active)
 *   - +0x4c: int m_nVertexBufferHandle (D3D9 device resource handle; -1 when unassigned)
 *   - +0x50: int m_nIndexBufferHandle (D3D9 device resource handle; -1 when unassigned)
 *   - +0x54: void* m_pSystemMemoryData (heap-allocated system memory buffer; NULL when freed)
 * 
 * Algorithm & Side Effects:
 * Tests bit 0x04 of m_nStateFlags (+0x02). If cleared, returns immediately. Otherwise, frees m_pSystemMemoryData via the CRT free/delete routine (VA 0x006b2306) and zeroes the pointer, releases m_nVertexBufferHandle and m_nIndexBufferHandle via AuroraReleaseDeviceResource (VA 0x005c80a0) resetting each handle to -1, and clears bit 0x04 of m_nStateFlags (&= ~0x04).
 * 
 * Edge Cases & Codegen:
 * Idempotent once called because bit 0x04 is cleared on teardown. Compiled under MSVC 2003 (/O2) as a __thiscall method preserving ESI, deferring stack cleanup across all three __cdecl calls into a single add esp, 0xc, and scheduling m_nStateFlags &= ~0x04 ahead of the final -1 store.
 */

extern "C" void AuroraFreeMemory(void* pPtr);
extern "C" void AuroraReleaseDeviceResource(int nHandle);

class CAuroraGeometryResource {
public:
    unsigned char m_pad00[0x2];
    unsigned char m_nStateFlags;
    unsigned char m_pad03[0x49];
    int m_nVertexBufferHandle;
    int m_nIndexBufferHandle;
    void* m_pSystemMemoryData;

    void ReleaseGeometryResources();
};

void CAuroraGeometryResource::ReleaseGeometryResources() {
    if ((m_nStateFlags & 0x4) != 0) {
        AuroraFreeMemory(m_pSystemMemoryData);
        m_pSystemMemoryData = 0;
        AuroraReleaseDeviceResource(m_nVertexBufferHandle);
        m_nVertexBufferHandle = -1;
        AuroraReleaseDeviceResource(m_nIndexBufferHandle);
        m_nIndexBufferHandle = -1;
        m_nStateFlags &= ~0x4;
    }
}
