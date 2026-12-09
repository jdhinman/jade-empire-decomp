// Function: je_render_006248a0
// Address:  0x006248a0 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:57:03.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006248a0
/*
 * Notes:
 * Free function SimulateTriangleVertexCache(SMeshTriangle* pTriangle, int nMaxCacheSize, int bLruMode, CVertexCacheList* pCache) in the mesh/render optimization subsystem (0x006248a0, 198 bytes, __cdecl, 0x0c-byte local frame).
 * 
 * Role and Algorithm:
 * Simulates post-transform vertex cache hits and misses for a single triangle's three 16-bit signed vertex indices stored at pTriangle + 0x14 (m_aVertexIndices[0..2]) against a dynamic integer cache list pCache (m_pData at +0x00, m_nCount at +0x04).
 * For each of the 3 vertices:
 * 1. Sign-extends the 16-bit vertex index into local nVertex and linearly searches pCache->m_pData[0..m_nCount-1] for a match (returning its index or -1).
 * 2. Increments nMisses whenever nFound == -1.
 * 3. Updates the cache according to replacement policy:
 *    - When bLruMode != 0 (LRU): if found, removes the existing entry by shifting elements left and decrementing m_nCount; then inserts nVertex at index 0 via InsertAt(&nVertex, 0) (0x00617d90) and trims m_nCount by 1 if it exceeds nMaxCacheSize.
 *    - When bLruMode == 0 (FIFO): only inserts nVertex at index 0 and trims m_nCount when nFound == -1.
 * Returns the total miss count (0..3) for the triangle.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 lowers the 3-iteration loop with a countdown slot at [esp+0x18], caches pTriangle->m_aVertexIndices in ebx (+2 per iteration), and tail-merges the InsertAt(0) + capacity-trim sequence across both replacement branches.
 */

class CVertexCacheList {
public:
    int* m_pData;
    int m_nCount;

    void InsertAt(int* pValue, int nIndex);

    int Find(int nValue) {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pData[i] == nValue) {
                return i;
            }
        }
        return -1;
    }

    void RemoveAt(int nIndex) {
        m_nCount--;
        for (int i = nIndex; i < m_nCount; ++i) {
            m_pData[i] = m_pData[i + 1];
        }
    }
};

struct SMeshTriangle {
    unsigned char m_pad00[0x14];
    short m_aVertexIndices[3];
};

int SimulateTriangleVertexCache(SMeshTriangle* pTriangle, int nMaxCacheSize, int bLruMode, CVertexCacheList* pCache) {
    int nMisses = 0;

    for (int i = 0; i < 3; ++i) {
        int nVertex = pTriangle->m_aVertexIndices[i];
        int nFound = pCache->Find(nVertex);
        if (nFound == -1) {
            nMisses++;
        }

        if (bLruMode) {
            if (nFound != -1) {
                pCache->RemoveAt(nFound);
            }
            pCache->InsertAt(&nVertex, 0);
            if (pCache->m_nCount > nMaxCacheSize) {
                pCache->m_nCount--;
            }
        } else {
            if (nFound == -1) {
                pCache->InsertAt(&nVertex, 0);
                if (pCache->m_nCount > nMaxCacheSize) {
                    pCache->m_nCount--;
                }
            }
        }
    }

    return nMisses;
}
