// Function: je_render_006293c0
// Address:  0x006293c0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:06:10.900Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006293c0
/*
 * Notes:
 * Role & Subsystem: Destructor for a four-buffer renderer data container in Aurora_Renderer_D3D9.cpp, invoked during mesh/geometry teardown (called from 0x5bf120) to release four heap-allocated render stream arrays.
 * 
 * Parameters & Struct Layout: Standard __thiscall destructor (object pointer in ECX, zero stack arguments, plain ret). Operates on four consecutive 32-bit raw buffer pointers at offsets +0x0 (m_pVertexData), +0x4 (m_pNormalData), +0x8 (m_pTexCoordData), and +0xC (m_pIndexData).
 * 
 * Algorithm & Side Effects: Releases each of the four owned heap allocations in ascending offset order (+0x0, +0x4, +0x8, +0xC) via CRT operator delete[] (which thunks to free at 0x6b450d). Does not zero out the member pointers afterward, as the containing object is being destroyed.
 * 
 * Edge Cases & Invariants: Because CRT operator delete[] / free safely ignores null pointers, any unallocated stream slots set to NULL are harmlessly skipped without branching. Calling this destructor twice without nulling the fields would double-free the underlying buffers.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) preserves this in ESI, cycles scratch registers round-robin across the four pointer loads (EAX, ECX, EDX, EAX) before each push/call to operator delete[], coalesces all four __cdecl argument cleanups into a single deferred add esp, 0x10 at the end of the function, and exits with pop esi, ret.
 */

#include "je_common.h"

class CAuroraRenderBuffers {
public:
    void* m_pVertexData;
    void* m_pNormalData;
    void* m_pTexCoordData;
    void* m_pIndexData;

    ~CAuroraRenderBuffers();
};

CAuroraRenderBuffers::~CAuroraRenderBuffers() {
    delete[] static_cast<unsigned char*>(m_pVertexData);
    delete[] static_cast<unsigned char*>(m_pNormalData);
    delete[] static_cast<unsigned char*>(m_pTexCoordData);
    delete[] static_cast<unsigned char*>(m_pIndexData);
}
