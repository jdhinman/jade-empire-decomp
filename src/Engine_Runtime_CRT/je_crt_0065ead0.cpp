// Function: je_crt_0065ead0
// Address:  0x0065ead0 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:05:53.503Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065ead0
/*
 * Notes:
 * CPathMeshData::ClearMeshBuffers releases all dynamically allocated geometry and pathfinding layer buffers owned by a path-mesh data object and resets their pointers and element counts to zero.
 * 
 * Parameters and struct layout:
 * - `this` (`CPathMeshData*`, ECX): mesh container holding five element counts at `+0x24..+0x34` (`m_nLayer0Count`, `m_nLayer1Count`, `m_nLayer2Count`, `m_nFaceCount`, `m_nVertexCount`) and fourteen heap array pointers at `+0x38..+0x6C`.
 * - Three pointers (`+0x50`, `+0x54`, `+0x64`) reference arrays of a 12-byte `CExoVector` type (`float x, y, z`) with a non-trivial destructor (`0x5a1a50`), while the remaining eleven pointers (`+0x38..+0x4C`, `+0x58..+0x60`, `+0x68..+0x6C`) reference POD arrays.
 * 
 * Algorithm and side effects:
 * 1. Frees the vertex group (`+0x64`, `+0x68`, `+0x6C`) and zeroes `m_nVertexCount` (`+0x34`).
 * 2. Frees the face group (`+0x50`, `+0x54`, `+0x58`, `+0x5C`, `+0x60`) and zeroes `m_nFaceCount` (`+0x30`).
 * 3. Frees the three paired layer-table groups (`+0x40`/`+0x4C` with count `+0x2C`, `+0x3C`/`+0x48` with count `+0x28`, and `+0x38`/`+0x44` with count `+0x24`).
 * 4. Safe to call repeatedly or on partially initialized instances because every pointer is nulled after deletion and both `__ehvec_dtor` guards and `operator delete[]` handle null pointers cleanly.
 * 
 * Compiler codegen notes:
 * - Giving `CExoVector` a 12-byte size and non-trivial `~CExoVector()` causes MSVC 7.1 to emit null-guarded `__ehvec_dtor(ptr, 0xC, count, dtor)` followed by `operator delete(ptr - 4)` for `+0x64`, `+0x50`, and `+0x54`.
 * - The eleven POD `delete[]` calls invoke `operator delete` (`0x6b2306`) directly without null checks, coalescing stack cleanup into `add esp, 0x8` and `add esp, 0x24` while reusing zeroed `edi` for every store.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

struct CExoVector {
    float x;
    float y;
    float z;

    ~CExoVector();
};

class CPathMeshData {
public:
    unsigned char m_pad00[0x24];
    int32_t m_nLayer0Count;
    int32_t m_nLayer1Count;
    int32_t m_nLayer2Count;
    int32_t m_nFaceCount;
    int32_t m_nVertexCount;
    int32_t* m_pLayer1Primary;
    int32_t* m_pLayer2Primary;
    int32_t* m_pLayer3Primary;
    int32_t* m_pLayer0Secondary;
    int32_t* m_pLayer1Secondary;
    int32_t* m_pLayer2Secondary;
    CExoVector* m_pFaceNormals;
    CExoVector* m_pFaceCenters;
    int32_t* m_pFaceMaterials;
    int32_t* m_pFaceAdjacency;
    int32_t* m_pFaceFlags;
    CExoVector* m_pVertices;
    int32_t* m_pVertexIndices;
    int32_t* m_pVertexFlags;

    void ClearMeshBuffers();
};

void CPathMeshData::ClearMeshBuffers() {
    delete[] m_pVertices;
    m_pVertices = 0;
    delete[] m_pVertexIndices;
    m_pVertexIndices = 0;
    delete[] m_pVertexFlags;
    m_pVertexFlags = 0;
    m_nVertexCount = 0;

    delete[] m_pFaceNormals;
    m_pFaceNormals = 0;
    delete[] m_pFaceCenters;
    m_pFaceCenters = 0;
    delete[] m_pFaceMaterials;
    m_pFaceMaterials = 0;
    delete[] m_pFaceAdjacency;
    m_pFaceAdjacency = 0;
    delete[] m_pFaceFlags;
    m_pFaceFlags = 0;
    m_nFaceCount = 0;

    delete[] m_pLayer3Primary;
    m_pLayer3Primary = 0;
    delete[] m_pLayer2Secondary;
    m_pLayer2Secondary = 0;
    m_nLayer2Count = 0;

    delete[] m_pLayer2Primary;
    m_pLayer2Primary = 0;
    delete[] m_pLayer1Secondary;
    m_pLayer1Secondary = 0;
    m_nLayer1Count = 0;

    delete[] m_pLayer1Primary;
    m_pLayer1Primary = 0;
    delete[] m_pLayer0Secondary;
    m_pLayer0Secondary = 0;
    m_nLayer0Count = 0;
}
