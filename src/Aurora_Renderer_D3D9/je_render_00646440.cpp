// Function: je_render_00646440
// Address:  0x00646440 (621 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:47:48.239Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646440
/*
 * Notes:
 * CShaderStateHashMap::Insert implements the Dinkumware VC7.1 stdext::_Hash::insert(const value_type&) method for a 36-byte renderer state hash map keyed by a 24-bit composite key (uint16_t m_nLowId at +0x00, uint8_t m_nHighId at +0x02) with custom hash and lexicographic comparator.
 * 
 * Struct layout (stdext::_Hash):
 * - +0x00: empty comparator traits (padded to 4 bytes).
 * - +0x04: doubly-linked list m_list (allocator pad +0x04, sentinel node m_pHead +0x08, element count m_nSize +0x0c); each node is 44 bytes (m_pNext +0x00, m_pPrev +0x04, ShaderStateEntry m_val +0x08).
 * - +0x10: bucket pointer vector m_vec (allocator pad +0x10, m_pFirst +0x14, m_pLast +0x18, m_pEnd +0x1c).
 * - +0x20: uint32_t m_nMask (power-of-two bitmask minus 1).
 * - +0x24: uint32_t m_nMaxIdx (active bucket count, split incrementally when m_nMaxIdx <= m_list.m_nSize / 4).
 * 
 * Algorithm:
 * 1. If m_nMaxIdx <= (m_list.m_nSize >> 2), grows m_vec via Assign when full or widens m_nMask, then splits the oldest bucket (m_nMaxIdx - (m_nMask >> 1) - 1) by splicing nodes whose masked hash moved to m_nMaxIdx to the end of m_list and updating bucket boundaries.
 * 2. Computes target bucket from ((m_nHighId << 16) + m_nLowId) & m_nMask, folded below m_nMaxIdx, and walks backward from m_vec[nBucket + 1] to m_vec[nBucket] using lexicographic (m_nHighId, m_nLowId) ordering.
 * 3. Returns {existing, false} on duplicate key; otherwise allocates a new node via BuyNode, increments m_nSize via IncSize(1), links it before pWhere, updates affected bucket heads, and returns {inserted, true} via hidden sret pointer.
 */

#include "je_common.h"

struct ShaderStateKey {
    uint16_t m_nLowId;
    uint8_t m_nHighId;
    uint8_t m_nPad;
};

struct ShaderStateEntry {
    ShaderStateKey m_key;
    uint32_t m_aData[8];
};

struct ShaderStateNode {
    ShaderStateNode* m_pNext;
    ShaderStateNode* m_pPrev;
    ShaderStateEntry m_val;
};

struct ShaderStateIter {
    ShaderStateNode* _Ptr;

    ShaderStateIter() : _Ptr(0) {}
    ShaderStateIter(ShaderStateNode* p) : _Ptr(p) {}

    bool operator==(const ShaderStateIter& rhs) const { return _Ptr == rhs._Ptr; }
    bool operator!=(const ShaderStateIter& rhs) const { return _Ptr != rhs._Ptr; }
    ShaderStateIter& operator++() { _Ptr = _Ptr->m_pNext; return *this; }
    ShaderStateIter& operator--() { _Ptr = _Ptr->m_pPrev; return *this; }
    ShaderStateEntry& operator*() const { return _Ptr->m_val; }
};

struct ShaderStatePair {
    ShaderStateIter first;
    bool second;
    ShaderStatePair(ShaderStateIter it, bool bInserted) : first(it), second(bInserted) {}
};

struct ShaderStateList {
    uint32_t m_nAllocPad;
    ShaderStateNode* m_pHead;
    uint32_t m_nSize;

    ShaderStateNode* BuyNode(ShaderStateNode* pNext, ShaderStateNode* pPrev, const ShaderStateEntry& val);
    void IncSize(uint32_t nCount);

    ShaderStateIter End() { return ShaderStateIter(m_pHead); }

    void InsertBefore(ShaderStateIter where, const ShaderStateEntry& val) {
        ShaderStateNode* pWhere = where._Ptr;
        ShaderStateNode* pNew = BuyNode(pWhere, pWhere->m_pPrev, val);
        IncSize(1);
        pWhere->m_pPrev = pNew;
        pNew->m_pPrev->m_pNext = pNew;
    }

    void SpliceRange(ShaderStateIter where, ShaderStateList& right, ShaderStateIter first, ShaderStateIter last, uint32_t nCount) {
        ShaderStateNode* pWhere = where._Ptr;
        ShaderStateNode* pFirst = first._Ptr;
        ShaderStateNode* pLast = last._Ptr;
        if (this != &right) {
            IncSize(nCount);
            right.m_nSize -= nCount;
        }
        pFirst->m_pPrev->m_pNext = pLast;
        pLast->m_pPrev->m_pNext = pWhere;
        pWhere->m_pPrev->m_pNext = pFirst;
        ShaderStateNode* pOldWherePrev = pWhere->m_pPrev;
        pWhere->m_pPrev = pLast->m_pPrev;
        pLast->m_pPrev = pFirst->m_pPrev;
        pFirst->m_pPrev = pOldWherePrev;
    }
};

struct ShaderStateVecIter {
    ShaderStateIter* _Myptr;
    ShaderStateVecIter(ShaderStateIter* p) : _Myptr(p) {}
    ShaderStateIter& operator*() const { return *_Myptr; }
    ShaderStateVecIter& operator+=(int nOff) { _Myptr += nOff; return *this; }
    ShaderStateVecIter operator+(int nOff) const { ShaderStateVecIter tmp = *this; return (tmp += nOff); }
};

struct ShaderStateBucketVec {
    uint32_t m_nAllocPad;
    ShaderStateIter* m_pFirst;
    ShaderStateIter* m_pLast;
    ShaderStateIter* m_pEnd;

    uint32_t Size() const {
        return m_pFirst == 0 ? 0 : (uint32_t)(m_pLast - m_pFirst);
    }

    ShaderStateVecIter Begin() { return ShaderStateVecIter(m_pFirst); }

    ShaderStateIter& operator[](uint32_t nIdx) {
        return *(Begin() + (int)nIdx);
    }

    void Assign(uint32_t nCount, ShaderStateIter val);
};

struct CShaderStateHashMap {
    uint32_t m_nTraitsPad;
    ShaderStateList m_list;
    ShaderStateBucketVec m_vec;
    uint32_t m_nMask;
    uint32_t m_nMaxIdx;

    static uint32_t HashKey(const ShaderStateKey& key) {
        return ((uint32_t)key.m_nHighId << 16) + (uint32_t)key.m_nLowId;
    }

    static bool LessKey(const ShaderStateKey& lhs, const ShaderStateKey& rhs) {
        if (lhs.m_nHighId < rhs.m_nHighId) {
            return true;
        }
        if (lhs.m_nHighId > rhs.m_nHighId) {
            return false;
        }
        if (lhs.m_nLowId < rhs.m_nLowId) {
            return true;
        }
        return false;
    }

    uint32_t HashBucket(const ShaderStateKey& key) const {
        uint32_t nMask = m_nMask;
        uint32_t nBucket = HashKey(key) & nMask;
        if (m_nMaxIdx <= nBucket) {
            nBucket -= (nMask >> 1) + 1;
        }
        return nBucket;
    }

    ShaderStatePair Insert(const ShaderStateEntry& val);
};

ShaderStatePair CShaderStateHashMap::Insert(const ShaderStateEntry& val) {
    if (m_nMaxIdx <= (m_list.m_nSize >> 2)) {
        if (m_vec.Size() - 1 <= m_nMaxIdx) {
            m_nMask = ((m_vec.Size() - 1) << 1) - 1;
            m_vec.Assign(m_nMask + 2, m_list.End());
        } else if (m_nMask < m_nMaxIdx) {
            m_nMask = (m_nMask << 1) + 1;
        }

        uint32_t nBucket = m_nMaxIdx - (m_nMask >> 1) - 1;
        for (ShaderStateIter pNode = m_vec[nBucket]; pNode != m_vec[nBucket + 1]; ) {
            if ((HashKey((*pNode).m_key) & m_nMask) == nBucket) {
                ++pNode;
            } else {
                ShaderStateIter pNext = pNode;
                ++pNext;
                if (pNext != m_list.End()) {
                    for (uint32_t idx = nBucket; pNode == m_vec[idx]; --idx) {
                        m_vec[idx] = pNext;
                        if (idx == 0) {
                            break;
                        }
                    }
                    m_list.SpliceRange(m_list.End(), m_list, pNode, pNext, 0);
                    pNode = m_list.End();
                    --pNode;
                    m_vec[m_nMaxIdx + 1] = m_list.End();
                }
                for (uint32_t idx = m_nMaxIdx; nBucket < idx; --idx) {
                    if (m_vec[idx] != m_list.End()) {
                        break;
                    }
                    m_vec[idx] = pNode;
                }
                if (pNext == m_list.End()) {
                    break;
                }
                pNode = pNext;
            }
        }
        ++m_nMaxIdx;
    }

    uint32_t nBucket = HashBucket(val.m_key);
    ShaderStateIter pWhere = m_vec[nBucket + 1];
    while (pWhere != m_vec[nBucket]) {
        --pWhere;
        if (!LessKey(val.m_key, (*pWhere).m_key)) {
            if (LessKey((*pWhere).m_key, val.m_key)) {
                ++pWhere;
                break;
            }
            return ShaderStatePair(pWhere, false);
        }
    }

    m_list.InsertBefore(pWhere, val);
    ShaderStateIter pInserted = pWhere;
    --pInserted;

    for (; pWhere == m_vec[nBucket]; --nBucket) {
        m_vec[nBucket] = pInserted;
        if (nBucket == 0) {
            break;
        }
    }

    return ShaderStatePair(pInserted, true);
}
