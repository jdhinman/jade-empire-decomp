// Function: je_res_0064cc80
// Address:  0x0064cc80 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:40:55.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064cc80
/*
 * Notes:
 * CRenderBucketCollector::CollectActiveEntries populates a source render-entry list for the given filter and extracts all entries whose detail record has a positive priority into a secondary filtered array.
 * 
 * Parameters: void* pFilter (query/filter criteria forwarded to m_aSource.BuildList).
 * 
 * Key fields: CRenderBucketCollector::m_aSource (+0x0C, CAuroraArray<SRenderEntry*> with m_pElements at +0x0C and m_nCount at +0x10) and m_aFiltered (+0x6C, CAuroraArray<SRenderEntry*> with m_pElements at +0x6C, m_nCount at +0x70, m_nAllocated at +0x74). Each SRenderEntry has SNodeDetail* m_pDetail at +0x04 with int m_nPriority at +0x68.
 * 
 * Algorithm: Calls m_aSource.BuildList(pFilter) and resets m_aFiltered.m_nCount to 0. Iterates i from 0 to m_aSource.m_nCount - 1; for each entry whose m_pDetail->m_nPriority > 0, appends it to m_aFiltered, doubling capacity (or allocating 8 slots initially) via Allocate when full.
 * 
 * Compiler codegen details: MSVC 7.1 shrink-wraps push/pop ebx and esi inside the m_aSource.m_nCount > 0 guard and re-reads m_aSource.m_nCount from [edi+0x10] on every loop iteration because Allocate may alias memory.
 */

struct SNodeDetail {
    int m_nPad0[26];
    int m_nPriority;
};

struct SRenderEntry {
    int m_nPad0;
    SNodeDetail* m_pDetail;
};

template <class T>
class CAuroraArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void BuildList(void* pFilter);
    void Allocate(int nSize);

    void Add(T elem) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated != 0 ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount] = elem;
        m_nCount++;
    }
};

class CRenderBucketCollector {
public:
    int m_nPad0[3];
    CAuroraArray<SRenderEntry*> m_aSource;
    int m_nPad18[21];
    CAuroraArray<SRenderEntry*> m_aFiltered;

    void CollectActiveEntries(void* pFilter);
};

void CRenderBucketCollector::CollectActiveEntries(void* pFilter) {
    m_aSource.BuildList(pFilter);
    m_aFiltered.m_nCount = 0;
    for (int i = 0; i < m_aSource.m_nCount; ++i) {
        SRenderEntry* pEntry = m_aSource.m_pElements[i];
        if (pEntry->m_pDetail->m_nPriority > 0) {
            m_aFiltered.Add(pEntry);
        }
    }
}
