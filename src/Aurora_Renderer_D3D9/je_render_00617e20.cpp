// Function: je_render_00617e20
// Address:  0x00617e20 (1534 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:41:11.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617e20
/*
 * Notes:
 * CAuroraMeshBuilder::TriangulatePolygon(CAuroraArray<int> aPolygon) triangulates a 2D-projected simple polygon (given as an index ring into `m_pVertices`) via recursive ear-clipping and polygon splitting, appending output triangle vertices to `m_aOutVerts`.
 * 
 * Parameters & Key Offsets:
 * - `aPolygon` (`CAuroraArray<int>`, 12 bytes passed by value: `m_pData`, `m_nNum`, `m_nAllocated`): active ring of vertex indices; destroyed by EH unwind state 0 on return.
 * - `this` (`CAuroraMeshBuilder*`): `m_pVertices` (`+0x6c`, `CVector3*` source vertex buffer) and `m_aOutVerts` (`+0xc8`, `CAuroraArray<CVector3>` output triangle list).
 * - `IntersectLinePolygon(CVector3* pVerts, int nVertCount, CVector3* pStart, CVector3* pEnd, CVector3* pEndOut, CVector3* pHitOut)`: tests whether a vertical segment `(x, y, +1000) -> (x, y, -1000)` intersects the Z-flattened candidate ear triangle.
 * 
 * Algorithm & Edge Cases:
 * 1. Loops while `aPolygon.m_nNum > 2`, scanning for the leftmost vertex (`min x` initialized from `1000000.0f`) at ring index `nMinIdx` and its circular neighbors `nPrev = (nMinIdx + n - 1) % n` and `nNext = (nMinIdx + n + 1) % n` (`nV0, nV1, nV2`).
 * 2. Copies `(nV0, nV1, nV2)` into a local `CAuroraArray<CVector3> aTri` (EH state 1), zeroes their Z coordinates, and tests every other ring vertex via `IntersectLinePolygon`, recording the leftmost interior vertex index `nSplitIdx` (if any).
 * 3. If an interior vertex `nSplitIdx >= 0` is found, replaces `nV0` with `aPolygon[nSplitIdx]`, inserts that vertex after `nMinIdx` (or appends when `nMinIdx == n - 1`), and sets `nSplitVert = nV0` on the insert path; otherwise clips the ear with `aPolygon.DelIndex(nMinIdx)`.
 * 4. Emits `(m_pVertices[nV0], m_pVertices[nV1], m_pVertices[nV2])` to `m_aOutVerts`. If `nSplitVert >= 0`, extracts the split sub-loop into `CAuroraArray<int> aSubPoly` (EH state 2) and recurses `TriangulatePolygon(aSubPoly)`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with `/G7` (Pentium 4 tuning: `add reg, 1`, `add reg, reg` x2).
 * - Defining `CAuroraArray<T>::Allocate` as `__declspec(noinline)` in the same TU enables MSVC 7.1 mod/ref escape analysis so `aPolygon.m_nNum` (`esi`) and `aPolygon.m_pData` (`ebp`) remain register-resident across `aTri.Add` and `IntersectLinePolygon`.
 * - Using `if (aPolygon[i] != nV0 && ...) { CVector3& vVert = m_pVertices[aPolygon[i]]; ... }` keeps `aTri.m_pData` in `ebx` and spills `nSplitIdx` to `[esp+0x24]` (`sub esp, 0x60`), while `DelIndex`'s `while (nIndex < m_nNum)` loop matches the exact `mov eax, ebx` scheduling at L409.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

template <typename T>
struct CAuroraArray {
    T* m_pData;
    int m_nNum;
    int m_nAllocated;

    CAuroraArray() {
        m_nNum = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }

    CAuroraArray(const CAuroraArray<T>& other) {
        m_nNum = 0;
        m_nAllocated = 0;
        m_pData = 0;
        Allocate(other.m_nNum);
        m_nNum = other.m_nNum;
        for (int i = 0; i < other.m_nNum; ++i) {
            m_pData[i] = other.m_pData[i];
        }
    }

    ~CAuroraArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    __declspec(noinline) void Allocate(int nNewSize) {
        T* pOld = m_pData;
        int nCopy = (nNewSize < m_nNum) ? nNewSize : m_nNum;
        if (nNewSize == 0) {
            m_nAllocated = 0;
            m_pData = 0;
        } else {
            m_pData = new T[nNewSize];
            if (!m_pData) {
                m_pData = pOld;
                return;
            }
            m_nAllocated = nNewSize;
        }
        for (int i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void Add(const T& elem) {
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pData[m_nNum] = elem;
        m_nNum++;
    }

    void Insert(const T& elem, int nIndex) {
        if (m_nNum + 1 > m_nAllocated) {
            int nNew = m_nAllocated ? m_nAllocated * 2 : 8;
            while (nNew < m_nNum + 1) {
                nNew *= 2;
            }
            Allocate(nNew);
        }
        int i = m_nNum;
        m_nNum++;
        for (; i > nIndex; --i) {
            m_pData[i] = m_pData[i - 1];
        }
        m_pData[nIndex] = elem;
    }

    void DelIndex(int nIndex) {
        m_nNum--;
        while (nIndex < m_nNum) {
            m_pData[nIndex] = m_pData[nIndex + 1];
            nIndex++;
        }
    }

    int IndexOf(const T& elem) const {
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pData[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    T& operator[](int nIndex) { return m_pData[nIndex]; }
};

extern int __cdecl IntersectLinePolygon(CVector3* pVerts, int nVertCount, CVector3* pStart, CVector3* pEnd, CVector3* pEndOut, CVector3* pHitOut);

struct CAuroraMeshBuilder {
    unsigned char m_pad00[0x6c];
    CVector3* m_pVertices;
    unsigned char m_pad70[0x58];
    CAuroraArray<CVector3> m_aOutVerts;

    void TriangulatePolygon(CAuroraArray<int> aPolygon);
};

void CAuroraMeshBuilder::TriangulatePolygon(CAuroraArray<int> aPolygon) {
    while (aPolygon.m_nNum > 2) {
        float fMinX = 1000000.0f;
        int nMinIdx = -1;
        for (int i = 0; i < aPolygon.m_nNum; ++i) {
            if (m_pVertices[aPolygon[i]].x < fMinX) {
                nMinIdx = i;
                fMinX = m_pVertices[aPolygon[i]].x;
            }
        }

        int nPrev = (nMinIdx + aPolygon.m_nNum - 1) % aPolygon.m_nNum;
        int nNext = (nMinIdx + aPolygon.m_nNum + 1) % aPolygon.m_nNum;
        int nV1 = aPolygon[nMinIdx];
        int nV0 = aPolygon[nPrev];
        int nV2 = aPolygon[nNext];

        CAuroraArray<CVector3> aTri;
        aTri.Add(m_pVertices[nV0]);
        aTri.Add(m_pVertices[nV1]);
        aTri.Add(m_pVertices[nV2]);
        for (int j = 0; j < aTri.m_nNum; ++j) {
            aTri[j].z = 0.0f;
        }

        float fBestX = 1000000.0f;
        int nSplitIdx = -1;
        for (int i = 0; i < aPolygon.m_nNum; ++i) {
            if (aPolygon[i] != nV0 && aPolygon[i] != nV1 && aPolygon[i] != nV2) {
                CVector3& vVert = m_pVertices[aPolygon[i]];
                CVector3 vStart = vVert;
                CVector3 vEnd = vVert;
                vStart.z = 1000.0f;
                vEnd.z = -1000.0f;
                CVector3 vHit;
                vHit.x = 0.0f;
                vHit.y = 0.0f;
                vHit.z = 0.0f;
                if (IntersectLinePolygon(aTri.m_pData, 3, &vStart, &vEnd, &vEnd, &vHit)) {
                    if (vStart.x < fBestX) {
                        nSplitIdx = i;
                        fBestX = vStart.x;
                    }
                }
            }
        }

        int nSplitVert = -1;
        if (nSplitIdx >= 0) {
            nV0 = aPolygon[nSplitIdx];
            if (nMinIdx == aPolygon.m_nNum - 1) {
                aPolygon.Add(nV0);
            } else {
                aPolygon.Insert(nV0, nMinIdx + 1);
                nSplitVert = nV0;
            }
        } else {
            aPolygon.DelIndex(nMinIdx);
        }

        m_aOutVerts.Add(m_pVertices[nV0]);
        m_aOutVerts.Add(m_pVertices[nV1]);
        m_aOutVerts.Add(m_pVertices[nV2]);

        if (nSplitVert >= 0) {
            for (int nPos = 0; nPos < aPolygon.m_nNum; ++nPos) {
                if (aPolygon[nPos] == nSplitVert) {
                    CAuroraArray<int> aSubPoly;
                    int nCur;
                    int nNextPos = nPos + 1;
                    do {
                        nCur = aPolygon[nNextPos];
                        aSubPoly.Add(nCur);
                        aPolygon.DelIndex(nNextPos);
                    } while (nCur != nSplitVert);
                    TriangulatePolygon(aSubPoly);
                    break;
                }
            }
        }
    }
}
