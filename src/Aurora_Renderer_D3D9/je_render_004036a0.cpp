// Function: je_render_004036a0
// Address:  0x004036a0 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:21:44.066Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004036a0
/*
 * Notes:
 * CArtPlaceableMesh::AllocateVertexData (from .\artplaceablemesh.cpp, line 1078 / 0x436, in the Aurora D3D9 renderer subsystem) validates a requested vertex element count against the mesh's stored vertex count and conditionally allocates a 4-byte-per-vertex array when no static buffer is already bound.
 * 
 * Struct layout (CArtPlaceableMesh, __thiscall):
 * - +0x68 (m_pStaticBuffer): pointer to an existing/static vertex buffer or handle; when non-null, dynamic allocation is skipped.
 * - +0xA8 (m_nVertexCount): expected number of vertices on the placeable mesh.
 * - +0xB8 (m_pVertexData): destination pointer receiving the newly allocated nCount * 4 byte buffer.
 * 
 * Globals & callees:
 * - g_pExoBase (ds:0x0076c588) -> m_pDebug (+0x08) -> CExoDebug::Assert(int nLine, const char* szFile, const char* szMessage) (0x006531f0, __thiscall).
 * - operator new(size_t) (0x006b27aa, __cdecl, caller cleans 4 bytes via add esp, 0x4).
 * 
 * Algorithm & edge cases:
 * 1. Compares nCount ([esp+0xC] after pushing esi/edi) against m_nVertexCount (+0xA8). On mismatch, invokes CExoDebug::Assert(0x436, ".\artplaceablemesh.cpp", nullptr) and continues execution.
 * 2. Checks whether m_pStaticBuffer (+0x68) is null. If null, computes nCount * 4 via lea ecx, [edi*4+0x0], calls operator new, and stores the returned pointer into m_pVertexData (+0xB8). If non-null, leaves m_pVertexData untouched.
 * 
 * Compiler codegen: MSVC 7.1 (/O2 /Oy) preserves esi (this) and edi (nCount), emits lea ecx, [edi*4+0x0] for the 4-byte element scaling, and exits with ret 0x4.
 */

#include "je_common.h"
#include <stdlib.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CArtPlaceableMesh {
public:
    uint8_t m_pad00[0x68];
    void* m_pStaticBuffer;
    uint8_t m_pad6C[0x3C];
    int m_nVertexCount;
    uint8_t m_padAC[0xC];
    uint32_t* m_pVertexData;

    void AllocateVertexData(int nCount);
};

void CArtPlaceableMesh::AllocateVertexData(int nCount) {
    if (nCount != m_nVertexCount) {
        g_pExoBase->m_pDebug->Assert(0x436, ".\\artplaceablemesh.cpp", 0);
    }
    if (m_pStaticBuffer == 0) {
        m_pVertexData = static_cast<uint32_t*>(operator new(nCount * sizeof(uint32_t)));
    }
}
