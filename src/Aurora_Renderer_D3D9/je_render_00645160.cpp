// Function: je_render_00645160
// Address:  0x00645160 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:21:55.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645160
/*
 * Notes:
 * Inserts a unique `(unsigned char, SRenderMapValue12)` key-value pair into a red-black tree map (`std::_Tree::insert`), returning an iterator to the inserted or existing element and a boolean indicating whether insertion occurred.
 * 
 * Subsystem & Role:
 * Part of the rendering subsystem's STL red-black tree container (`CRenderByteTreeMap::Insert`, instantiated from MSVC 7.1 Dinkumware `<xtree>` for an `unsigned char`-keyed map with a 12-byte mapped payload).
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderByteTreeMap*` with sentinel head pointer `m_pHead` at `+0x04`.
 * - Hidden sret return pointer (`[esp+0x14]`): `SRenderByteInsertResult*` (`+0x00` iterator, `+0x04` `bool m_bInserted`).
 * - `val` (`const SRenderByteMapPair&`): 16-byte pair (`unsigned char m_nKey` at `+0x00`, 3-byte alignment pad, 12-byte value at `+0x04`).
 * - Tree node layout (`SRenderByteTreeNode`): `+0x00` left, `+0x04` parent, `+0x08` right, `+0x0c` pair (key at `+0x0c`), `+0x1c` color, `+0x1d` `m_bIsNil`.
 * 
 * Algorithm & Side Effects:
 * 1. Descends from root (`m_pHead->m_pParent`) until hitting a nil sentinel (`m_bIsNil != 0`), comparing unsigned byte keys (`setb cl`) and recording parent `pWhereNode` and direction `bAddLeft`.
 * 2. If `bAddLeft` is true and `pWhereNode == m_pHead->m_pLeft`, inserts immediately via `InsertNode` (`0x644020`) and returns `{iter, true}`; otherwise decrements `whereIter` (`0x643460`).
 * 3. If `whereIter->m_nKey < val.m_nKey` (unsigned), inserts via `InsertNode` and returns `{iter, true}`; otherwise returns `{whereIter, false}` without modifying the tree.
 * 
 * Edge Cases & Invariants:
 * - Empty tree takes the `begin()` fast path with `bAddLeft = true`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 emits unsigned byte comparisons (`cmp dl, BYTE PTR [eax+0xc]; setb cl` and `jae`), allocates a 4-byte stack slot (`push ecx`) for `bAddLeft`, and shares the `val` parameter stack slot (`[esp+0x18]`) for `whereIter` and both `InsertNode` sret buffers.
 */

struct SRenderMapValue12 {
    int m_nData[3];
};

struct SRenderByteMapPair {
    unsigned char m_nKey;
    SRenderMapValue12 m_val;
};

struct SRenderByteTreeNode {
    SRenderByteTreeNode* m_pLeft;
    SRenderByteTreeNode* m_pParent;
    SRenderByteTreeNode* m_pRight;
    SRenderByteMapPair m_pair;
    char m_cColor;
    char m_bIsNil;
};

struct SRenderByteTreeIter {
    SRenderByteTreeNode* m_pNode;

    SRenderByteTreeIter(SRenderByteTreeNode* pNode) : m_pNode(pNode) {}
    SRenderByteTreeIter& operator--();
    bool operator==(const SRenderByteTreeIter& rhs) const {
        return m_pNode == rhs.m_pNode;
    }
};

struct SRenderByteInsertResult {
    SRenderByteTreeIter m_iter;
    bool m_bInserted;

    SRenderByteInsertResult(const SRenderByteTreeIter& iter, const bool& bInserted)
        : m_iter(iter), m_bInserted(bInserted) {}
};

class CRenderByteTreeMap {
public:
    unsigned char m_pad00[4];
    SRenderByteTreeNode* m_pHead;
    unsigned int m_nSize;

    SRenderByteTreeIter* InsertNode(SRenderByteTreeIter* pOut, bool bAddLeft, SRenderByteTreeNode* pWhereNode, const SRenderByteMapPair& val);
    SRenderByteInsertResult Insert(const SRenderByteMapPair& val);
};

SRenderByteInsertResult CRenderByteTreeMap::Insert(const SRenderByteMapPair& val) {
    SRenderByteTreeNode* pTryNode = m_pHead->m_pParent;
    SRenderByteTreeNode* pWhereNode = m_pHead;
    bool bAddLeft = true;

    while (!pTryNode->m_bIsNil) {
        pWhereNode = pTryNode;
        bAddLeft = (val.m_nKey < pTryNode->m_pair.m_nKey);
        pTryNode = bAddLeft ? pTryNode->m_pLeft : pTryNode->m_pRight;
    }

    SRenderByteTreeIter whereIter(pWhereNode);
    if (!bAddLeft) {
    } else if (whereIter == SRenderByteTreeIter(m_pHead->m_pLeft)) {
        return SRenderByteInsertResult(*InsertNode(&whereIter, true, pWhereNode, val), true);
    } else {
        --whereIter;
    }

    if (whereIter.m_pNode->m_pair.m_nKey < val.m_nKey) {
        return SRenderByteInsertResult(*InsertNode(&whereIter, bAddLeft, pWhereNode, val), true);
    } else {
        return SRenderByteInsertResult(whereIter, false);
    }
}
