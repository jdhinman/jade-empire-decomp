// Function: je_render_00593f20
// Address:  0x00593f20 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:32:25.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593f20
/*
 * Notes:
 * Role & Subsystem:
 * Dynamic vertex stream attribute writer (CAuroraVertexStream::SetVertexData2f) in the Aurora D3D9 renderer (Aurora_Renderer_D3D9.cpp). Writes a 2-component float attribute (e.g., UV texture coordinates) into the current locked vertex buffer pointer before vertex commit.
 * 
 * Parameters & Key Struct Layout:
 * - this (ECX): CAuroraVertexStream instance: +0x00 vtable, +0x08 (float* m_pCurrentVertex) current vertex write pointer (advanced by m_nVertexStride at +0x0C on commit, tracked against m_nVertexCount at +0x10 and m_nVertexCapacity at +0x14).
 * - nStreamMode (int, [esp+4]): stream mode selector; only mode 1 is valid here.
 * - fValue0, fValue1 (float, [esp+8], [esp+12]): two 32-bit floats stored at vertex offsets +0x0C and +0x10 (indices 3 and 4, after the 3-float position at +0x00..+0x08).
 * 
 * Algorithm & Side Effects:
 * Switches on nStreamMode. In case 1, caches m_pCurrentVertex and writes fValue0/fValue1 to offsets +0x0C/+0x10. For any unexpected mode, logs "SetVertexData2f(): Unexpected stream mode!\n" via the renderer error logger (0x00596CE0) without modifying vertex memory.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) compiles the single-case switch to `sub eax, 1; je`, copies both float arguments with 32-bit integer register moves (`ecx`/`edx`) without x87 FPU ops, and avoids reloading `this->m_pCurrentVertex` when cached in a local pointer.
 */

#include "je_common.h"

extern "C" void AuroraRenderLogError(const char* pszFormat, ...);

class CAuroraVertexStream {
public:
    void* m_pVTable;
    uint32_t m_nStreamFlags;
    float* m_pCurrentVertex;
    uint32_t m_nVertexStride;
    uint32_t m_nVertexCount;
    uint32_t m_nVertexCapacity;

    void SetVertexData2f(int nStreamMode, float fValue0, float fValue1);
};

void CAuroraVertexStream::SetVertexData2f(int nStreamMode, float fValue0, float fValue1) {
    switch (nStreamMode) {
    case 1: {
        float* pVertex = m_pCurrentVertex;
        pVertex[3] = fValue0;
        pVertex[4] = fValue1;
        break;
    }
    default:
        AuroraRenderLogError("SetVertexData2f(): Unexpected stream mode!\n");
        break;
    }
}
