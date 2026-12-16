// Function: je_crt_00643a90
// Address:  0x00643a90 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:36:59.699Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643a90
/*
 * Notes:
 * MSVC .NET 2003 Dinkumware STL stdext::_Hash::lower_bound (used as hash_map::find) at VA 0x00643a90 (175 bytes, 76 instructions) in Engine_Runtime_CRT / Aurora D3D9 font glyph cache (CAurFontCache::m_glyphMap, called by je_crt_00643e00, je_render_00644f00, je_render_00646140, je_render_00646e60, je_render_00647060). Calling convention: __thiscall with `this` in ECX, hidden 4-byte sret iterator pointer at [esp+0x4] (due to user-defined copy constructor on SHashIterator), and `const SCompoundKey& rKey` at [esp+0x8], callee-cleaned via `ret 0x8`, returning the sret pointer in EAX. Struct layouts: SCompoundKey (4 bytes) stores UTF-16 code point `m_nWord` (+0x00, uint16) and font index `m_nByte` (+0x02, uint8); SHashNode stores `m_pNext` (+0x00), `m_pPrev` (+0x04), and `m_Key` (+0x08, with font byte at +0x0a). CCompoundHashMap matches MSVC 7.1 stdext::_Hash layout: sentinel `m_pEndNode` (_List._Myhead) at +0x08, `std::vector<SHashIterator> m_Vec` at +0x10 (buffer pointer `_Myfirst` at +0x14), `m_nMask` at +0x20, and `m_nMaxIdx` at +0x24. Algorithm & invariants: computes bucket index `((rKey.m_nByte << 16) + rKey.m_nWord) & m_nMask`, folds bucket down by `(m_nMask >> 1) + 1` whenever `nBucket >= m_nMaxIdx` (linear hashing split invariant), then linearly scans `m_Vec[nBucket] .. m_Vec[nBucket + 1]` in sorted key order (primary ascending `m_nByte`, secondary ascending `m_nWord`), returning `end()` (`m_pEndNode`) on empty bucket, miss, or strict key inequality, and the matched iterator on exact key match. MSVC 7.1 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: modeling the bucket table as real `std::vector<SHashIterator>` with default-constructed `it` assigned in the `for` header and `SHashIterator` inheriting `operator!=` (via `!(*this == rhs)`) from `SHashConstIterator` matches Dinkumware <xhash> alias/CSE behavior, preventing the backend from hoisting `mov esi, [esi+4]` ahead of the initial empty-bucket guard (`cmp eax, [esi+4]; mov [esp+0x1c], eax; je`) and reproducing all 76/76 instructions identically.
 */

#include "je_common.h"
#include <vector>

struct SCompoundKey {
    unsigned short m_nWord;
    unsigned char m_nByte;
    unsigned char m_nPad;
};

struct SHashNode {
    SHashNode* m_pNext;
    SHashNode* m_pPrev;
    SCompoundKey m_Key;
};

struct SHashConstIterator {
    SHashNode* m_pNode;
    SHashConstIterator() {}
    SHashConstIterator(SHashNode* pNode) : m_pNode(pNode) {}
    bool operator==(const SHashConstIterator& rhs) const { return m_pNode == rhs.m_pNode; }
    bool operator!=(const SHashConstIterator& rhs) const { return !(*this == rhs); }
};

struct SHashIterator : public SHashConstIterator {
    SHashIterator() {}
    SHashIterator(SHashNode* pNode) : SHashConstIterator(pNode) {}
    SHashIterator(const SHashIterator& rhs) : SHashConstIterator(rhs.m_pNode) {}
    SHashIterator& operator++() { m_pNode = m_pNode->m_pNext; return *this; }
};

class CCompoundHashMap {
public:
    SHashIterator Find(const SCompoundKey& rKey);

    unsigned char m_padA[0x8];
    SHashNode* m_pEndNode;
    unsigned char m_padB[0x4];
    std::vector<SHashIterator> m_Vec;
    unsigned int m_nMask;
    unsigned int m_nMaxIdx;
};

static inline bool KeyLess(const SCompoundKey& a, const SCompoundKey& b) {
    return (a.m_nByte < b.m_nByte) || (a.m_nByte <= b.m_nByte && a.m_nWord < b.m_nWord);
}

SHashIterator CCompoundHashMap::Find(const SCompoundKey& rKey) {
    unsigned int nBucket = (((unsigned int)rKey.m_nByte << 16) + rKey.m_nWord) & m_nMask;
    if (m_nMaxIdx <= nBucket) {
        nBucket -= (m_nMask >> 1) + 1;
    }

    SHashIterator it;
    for (it = m_Vec[nBucket]; it != m_Vec[nBucket + 1]; ++it) {
        if (!KeyLess(it.m_pNode->m_Key, rKey)) {
            return KeyLess(rKey, it.m_pNode->m_Key) ? SHashIterator(m_pEndNode) : it;
        }
    }
    return SHashIterator(m_pEndNode);
}
