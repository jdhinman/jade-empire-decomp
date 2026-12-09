// Function: je_render_006450a0
// Address:  0x006450a0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:21:00.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006450a0
/*
 * Notes:
 * Inserts a unique `(int, SRenderMapValue16)` key-value pair into a red-black tree map (`std::_Tree::insert`), returning an iterator to the inserted or existing element and a boolean indicating whether insertion occurred.
 * 
 * Subsystem & Role:
 * Part of the rendering subsystem's STL red-black tree container (`CRenderIntTreeMap::Insert`, instantiated from MSVC 7.1 Dinkumware `<xtree>` for an `int`-keyed map with a 16-byte mapped payload).
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderIntTreeMap*` with sentinel head pointer `m_pHead` at `+0x04` (where `m_pHead->m_pLeft` is `begin()` and `m_pHead->m_pParent` is root).
 * - Hidden sret return pointer (`[esp+0x14]`): `SRenderIntInsertResult*` (`+0x00` node iterator, `+0x04` `bool m_bInserted`).
 * - `val` (`const SRenderIntMapPair&`): 20-byte pair (`int m_nKey` at `+0x00`, 16-byte value at `+0x04`).
 * - Tree node layout (`SRenderIntTreeNode`): `+0x00` left, `+0x04` parent, `+0x08` right, `+0x0c` pair (key at `+0x0c`), `+0x20` color, `+0x21` `m_bIsNil`.
 * 
 * Algorithm & Side Effects:
 * 1. Descends from root (`m_pHead->m_pParent`) until reaching a nil sentinel (`m_bIsNil != 0`), tracking parent `pWhereNode` and last comparison direction `bAddLeft = (val.m_nKey < pTryNode->m_pair.m_nKey)`.
 * 2. If `bAddLeft` is true and `pWhereNode == m_pHead->m_pLeft` (`begin()`), calls `InsertNode` (`0x643e40`) with `bAddLeft = true` and returns `{iter, true}`. Otherwise decrements `whereIter` (`0x642d90`).
 * 3. If `whereIter->m_nKey < val.m_nKey`, calls `InsertNode` with `bAddLeft` and returns `{iter, true}`; otherwise the key already exists and returns `{whereIter, false}`.
 * 
 * Edge Cases & Invariants:
 * - Empty tree (`root->m_bIsNil != 0`) leaves `bAddLeft = true` and `pWhereNode == m_pHead == m_pHead->m_pLeft`, taking the fast `begin()` insertion path.
 * 
 * Compiler Codegen:
 * MSVC 7.1 stores `bAddLeft` in a 4-byte stack slot (`push ecx`), reuses the `val` argument slot (`[esp+0x18]`) for `whereIter` and both `InsertNode` sret destinations, and hoists `lea ecx, [esp+0x18]` before `jne` to serve both `InsertNode` and `operator--`.
 */

struct SRenderMapValue16 {
    int m_nData[4];
};

struct SRenderIntMapPair {
    int m_nKey;
    SRenderMapValue16 m_val;
};

struct SRenderIntTreeNode {
    SRenderIntTreeNode* m_pLeft;
    SRenderIntTreeNode* m_pParent;
    SRenderIntTreeNode* m_pRight;
    SRenderIntMapPair m_pair;
    char m_cColor;
    char m_bIsNil;
};

struct SRenderIntTreeIter {
    SRenderIntTreeNode* m_pNode;

    SRenderIntTreeIter(SRenderIntTreeNode* pNode) : m_pNode(pNode) {}
    SRenderIntTreeIter& operator--();
    bool operator==(const SRenderIntTreeIter& rhs) const {
        return m_pNode == rhs.m_pNode;
    }
};

struct SRenderIntInsertResult {
    SRenderIntTreeIter m_iter;
    bool m_bInserted;

    SRenderIntInsertResult(const SRenderIntTreeIter& iter, const bool& bInserted)
        : m_iter(iter), m_bInserted(bInserted) {}
};

class CRenderIntTreeMap {
public:
    unsigned char m_pad00[4];
    SRenderIntTreeNode* m_pHead;
    unsigned int m_nSize;

    SRenderIntTreeIter* InsertNode(SRenderIntTreeIter* pOut, bool bAddLeft, SRenderIntTreeNode* pWhereNode, const SRenderIntMapPair& val);
    SRenderIntInsertResult Insert(const SRenderIntMapPair& val);
};

SRenderIntInsertResult CRenderIntTreeMap::Insert(const SRenderIntMapPair& val) {
    SRenderIntTreeNode* pTryNode = m_pHead->m_pParent;
    SRenderIntTreeNode* pWhereNode = m_pHead;
    bool bAddLeft = true;

    while (!pTryNode->m_bIsNil) {
        pWhereNode = pTryNode;
        bAddLeft = (val.m_nKey < pTryNode->m_pair.m_nKey);
        pTryNode = bAddLeft ? pTryNode->m_pLeft : pTryNode->m_pRight;
    }

    SRenderIntTreeIter whereIter(pWhereNode);
    if (!bAddLeft) {
    } else if (whereIter == SRenderIntTreeIter(m_pHead->m_pLeft)) {
        return SRenderIntInsertResult(*InsertNode(&whereIter, true, pWhereNode, val), true);
    } else {
        --whereIter;
    }

    if (whereIter.m_pNode->m_pair.m_nKey < val.m_nKey) {
        return SRenderIntInsertResult(*InsertNode(&whereIter, bAddLeft, pWhereNode, val), true);
    } else {
        return SRenderIntInsertResult(whereIter, false);
    }
}
