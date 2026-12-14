// Function: je_render_0059ce80
// Address:  0x0059ce80 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:49:15.137Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ce80
/*
 * Notes:
 * CAuroraRenderBuffer::Clear (Aurora_Renderer_D3D9.cpp, 47 bytes, __thiscall) releases the backing heap allocation of a D3D9 renderer buffer descriptor and resets all eight 32-bit fields of the 32-byte object to zero.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a 32-byte CAuroraRenderBuffer instance:
 *   - +0x00 (m_pData): Owning pointer to a heap-allocated 72-byte (0x12 DWORD) data block, copied by the companion copy routine at 0x0059ceb0.
 *   - +0x04 (m_pSection0): Sub-pointer into the backing buffer.
 *   - +0x08..+0x14 (m_pChannel0..m_pChannel3): Four channel pointers indexed by the companion setter at 0x0059cee0 (cases 0..3).
 *   - +0x18 (m_nFlags), +0x1c (m_nState): Two 32-bit metadata/state fields preserved across buffer copies.
 * 
 * Behavior & Invariants:
 * If m_pData is non-null, the routine frees it via operator delete[] (CRT delete helper at 0x006b2306). Regardless of whether m_pData was allocated, all eight DWORD fields (+0x00 through +0x1c) are unconditionally zeroed so the descriptor is left in a clean, re-initializable empty state and safe against double-free on subsequent Clear or destructor calls.
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 caches zero in edi (xor edi, edi) before the null check (cmp eax, edi; je), keeping edi live across the cdecl delete call to emit eight compact mov DWORD PTR [esi+offset], edi stores before popping edi/esi and returning.
 */

#include "je_common.h"

struct CAuroraRenderBuffer {
    void* m_pData;
    void* m_pSection0;
    void* m_pChannel0;
    void* m_pChannel1;
    void* m_pChannel2;
    void* m_pChannel3;
    uint32_t m_nFlags;
    uint32_t m_nState;

    void Clear();
};

void CAuroraRenderBuffer::Clear() {
    if (m_pData != 0) {
        delete[] static_cast<uint8_t*>(m_pData);
    }
    m_pData = 0;
    m_pSection0 = 0;
    m_pChannel0 = 0;
    m_pChannel1 = 0;
    m_pChannel2 = 0;
    m_pChannel3 = 0;
    m_nFlags = 0;
    m_nState = 0;
}
