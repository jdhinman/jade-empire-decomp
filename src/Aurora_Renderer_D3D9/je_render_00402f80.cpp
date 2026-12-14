// Function: je_render_00402f80
// Address:  0x00402f80 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:53:36.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402f80
/*
 * Notes:
 * CAurWalkmeshSet::IntersectActiveWalkmesh (Aurora_Renderer_D3D9.cpp) is a __thiscall forwarding wrapper on a walkmesh/geometry collection that validates the active entry index and dispatches a segment-intersection query to the currently selected 0xC4-byte mesh entry.
 * 
 * Struct layout (this in ECX):
 * - +0x00: CAurWalkmesh* m_pWalkmeshes — contiguous array of 196-byte (0xC4) walkmesh/mesh objects.
 * - +0x04: int m_nWalkmeshCount — number of entries in m_pWalkmeshes.
 * - +0x08: int m_nActiveIndex — currently active entry index; negative or >= m_nWalkmeshCount means no active mesh.
 * 
 * Parameters and behavior:
 * - Takes 6 stack arguments (0x18 bytes, callee-cleaned via ret 0x18): start/end query handles or face indices, start/end Vector3 pointers, a pointer to a 32-bit flags/parameter value (fifth stack argument at [esp+0x14]), and a trailing boolean/control flag.
 * - If m_nActiveIndex < 0 or m_nActiveIndex >= m_nWalkmeshCount, returns 1 immediately as a fallback/error sentinel without dereferencing m_pWalkmeshes or the fifth argument.
 * - Otherwise, dereferences the fifth argument (*pFlags), computes &m_pWalkmeshes[m_nActiveIndex], and delegates directly to CAurWalkmesh::IntersectSegment.
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Computes the 0xC4 (196 = 49 * 4) stride without imul using lea edx,[eax+eax*2]; shl edx,4; add edx,eax; lea ecx,[eax+edx*4].
 * - Rewrites [esp+0x14] in place with *pFlags and performs a sibling tail-call jump (jmp) directly into the target member function, avoiding an extra stack frame and preserving ret 0x18 cleanup.
 */

#include "je_common.h"

class CAurWalkmesh {
public:
    unsigned char m_pad00[0xC4];

    int IntersectSegment(
        int nStartFace,
        int nEndFace,
        Vector3* pStartPos,
        Vector3* pEndPos,
        unsigned int nFlags,
        int bCheckAll);
};

class CAurWalkmeshSet {
public:
    CAurWalkmesh* m_pWalkmeshes;
    int m_nWalkmeshCount;
    int m_nActiveIndex;

    int IntersectActiveWalkmesh(
        int nStartFace,
        int nEndFace,
        Vector3* pStartPos,
        Vector3* pEndPos,
        const unsigned int* pFlags,
        int bCheckAll);
};

int CAurWalkmeshSet::IntersectActiveWalkmesh(
    int nStartFace,
    int nEndFace,
    Vector3* pStartPos,
    Vector3* pEndPos,
    const unsigned int* pFlags,
    int bCheckAll)
{
    if (m_nActiveIndex >= 0 && m_nActiveIndex < m_nWalkmeshCount) {
        return m_pWalkmeshes[m_nActiveIndex].IntersectSegment(
            nStartFace,
            nEndFace,
            pStartPos,
            pEndPos,
            *pFlags,
            bCheckAll);
    }
    return 1;
}
