// Function: je_res_0064eac0
// Address:  0x0064eac0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:31:29.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064eac0
/*
 * Notes:
 * CMeshAdjacencyTable::~CMeshAdjacencyTable is the destructor of a mesh triangle-adjacency / stripifier helper class in Resource_Scripting.cpp (immediately following its builder/constructor at 0x0064ea40..0x0064eaba, which initializes three-edge-per-face adjacency and per-face edge visit bitmasks). It frees both dynamically allocated working buffers and zeroes their member pointers.
 * 
 * Parameters and layout: uses __thiscall with the CMeshAdjacencyTable pointer in ECX and zero stack arguments. The class stores int32_t m_nFaceCount at +0x00, int32_t m_nVertexCount at +0x04, the face-adjacency buffer pointer m_pFaceAdjacency at +0x08, and the per-face edge-flag bitmask buffer pointer m_pEdgeVisitFlags at +0x0C.
 * 
 * Algorithm and invariants: unconditionally passes m_pEdgeVisitFlags (+0x0C) and then m_pFaceAdjacency (+0x08) to CRT operator delete[] (0x006b423a), which safely ignores NULL pointers, and clears both pointer fields to NULL afterward. Neither buffer holds elements with non-trivial destructors, so no vector-destructor loop is required.
 * 
 * Codegen: compiled as a 40-byte __thiscall saving only ESI. MSVC 7.1 schedules the load and push of m_pFaceAdjacency before zeroing [esi+0xC], batches both cdecl stack cleanups into a single ADD ESP, 0x8 after the second call, and zeroes [esi+0x8] before returning.
 */

#include "je_common.h"

class CMeshAdjacencyTable {
public:
    int32_t m_nFaceCount;
    int32_t m_nVertexCount;
    void* m_pFaceAdjacency;
    uint32_t* m_pEdgeVisitFlags;

    ~CMeshAdjacencyTable();
};

CMeshAdjacencyTable::~CMeshAdjacencyTable() {
    delete[] m_pEdgeVisitFlags;
    m_pEdgeVisitFlags = 0;
    delete[] static_cast<uint8_t*>(m_pFaceAdjacency);
    m_pFaceAdjacency = 0;
}
