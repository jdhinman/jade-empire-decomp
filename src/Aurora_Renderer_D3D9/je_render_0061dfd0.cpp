// Function: je_render_0061dfd0
// Address:  0x0061dfd0 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:10:01.377Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061dfd0
/*
 * Notes:
 * Member function CMeshSkin::RemapVertexIndices(const CIndexMap* pMap) in the skinned-mesh/render geometry subsystem (0x0061dfd0, 200 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Applies a vertex-index remapping table (pMap->m_pRemapTable at offset +0x00) across the base mesh and three skin-specific index arrays after vertex reordering or welding:
 * 1. Calls RemapBaseIndices(pMap) (0x0061df60) on this.
 * 2. Iterates i = 0..m_nPrimaryPairCount - 1 (array at offset 0x130, count at 0x134, 12-byte SIndexPair stride) and remaps both m_nFirst (+0x00) and m_nSecond (+0x04) through pMap->m_pRemapTable.
 * 3. Iterates i = 0..m_nSecondaryPairCount - 1 (array at offset 0x148, count at 0x14C, 12-byte SIndexPair stride) and remaps both m_nFirst and m_nSecond.
 * 4. Iterates i = 0..m_nWeightCount - 1 (array at offset 0x13C, count at 0x140, 0x30-byte SVertexWeight stride) and remaps m_nVertexIndex (+0x00).
 * 
 * Compiler Codegen Notes:
 * Caching SIndexPair* pPair = &m_pPrimaryPairs[i] (and likewise for m_pSecondaryPairs) inside each loop lets MSVC 7.1 load the array base pointer once into eax, synthesize byte-offset induction variables in edx (+0x0C / +0x30), and keep the counter in ecx with exact loop-alignment padding.
 */

struct CIndexMap {
    int* m_pRemapTable;
};

struct SIndexPair {
    int m_nFirst;
    int m_nSecond;
    int m_nExtra;
};

struct SVertexWeight {
    int m_nVertexIndex;
    unsigned char m_pad04[0x2c];
};

class CMeshSkin {
public:
    unsigned char m_pad00[0x130];
    SIndexPair* m_pPrimaryPairs;
    int m_nPrimaryPairCount;
    unsigned char m_pad138[0x4];
    SVertexWeight* m_pWeights;
    int m_nWeightCount;
    unsigned char m_pad144[0x4];
    SIndexPair* m_pSecondaryPairs;
    int m_nSecondaryPairCount;

    void RemapBaseIndices(const CIndexMap* pMap);
    void RemapVertexIndices(const CIndexMap* pMap);
};

void CMeshSkin::RemapVertexIndices(const CIndexMap* pMap) {
    RemapBaseIndices(pMap);

    for (int i = 0; i < m_nPrimaryPairCount; ++i) {
        SIndexPair* pPair = &m_pPrimaryPairs[i];
        pPair->m_nFirst = pMap->m_pRemapTable[pPair->m_nFirst];
        pPair->m_nSecond = pMap->m_pRemapTable[pPair->m_nSecond];
    }

    for (int i = 0; i < m_nSecondaryPairCount; ++i) {
        SIndexPair* pPair = &m_pSecondaryPairs[i];
        pPair->m_nFirst = pMap->m_pRemapTable[pPair->m_nFirst];
        pPair->m_nSecond = pMap->m_pRemapTable[pPair->m_nSecond];
    }

    for (int i = 0; i < m_nWeightCount; ++i) {
        m_pWeights[i].m_nVertexIndex = pMap->m_pRemapTable[m_pWeights[i].m_nVertexIndex];
    }
}
