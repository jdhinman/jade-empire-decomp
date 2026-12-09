// Function: je_render_006454d0
// Address:  0x006454d0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:22:14.280Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006454d0
/*
 * Notes:
 * Inserts a unique `(unsigned int, unsigned int)` key-value pair into a red-black tree map (`std::_Tree::insert`), returning an iterator to the inserted or existing element and a boolean indicating whether insertion occurred.
 * 
 * Subsystem & Role:
 * Part of the rendering subsystem's STL red-black tree container (`CRenderUintTreeMap::Insert`, instantiated from MSVC 7.1 Dinkumware `<xtree>` for an `unsigned int`-keyed map with a 4-byte mapped value).
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderUintTreeMap*` with sentinel head pointer `m_pHead` at `+0x04`.
 * - Hidden sret return pointer (`[esp+0x14]`): `SRenderUintInsertResult*` (`+0x00` iterator, `+0x04` `bool m_bInserted`).
 * - `val` (`const SRenderUintMapPair&`): 8-byte pair (`unsigned int m_nKey` at `+0x00`, `unsigned int m_nValue` at `+0x04`).
 * - Tree node layout (`SRenderUintTreeNode`): `+0x00` left, `+0x04` parent, `+0x08` right, `+0x0c` pair (key at `+0x0c`, value at `+0x10`), `+0x14` color, `+0x15` `m_bIsNil`.
 * 
 * Algorithm & Side Effects:
 * 1. Descends from root (`m_pHead->m_pParent`) until hitting a nil sentinel (`m_bIsNil != 0`), comparing unsigned 32-bit keys (`setb cl`) and tracking parent `pWhereNode` and direction `bAddLeft`.
 * 2. If `bAddLeft` is true and `pWhereNode == m_pHead->m_pLeft`, inserts immediately via `InsertNode` and returns `{iter, true}`; otherwise decrements `whereIter`.
 * 3. If `whereIter->m_nKey < val.m_nKey` (unsigned), inserts via `InsertNode` and returns `{iter, true}`; otherwise returns `{whereIter, false}` without inserting a duplicate.
 * 
 * Edge Cases & Invariants:
 * - Empty tree (`root->m_bIsNil != 0`) inserts directly at `begin()` with `bAddLeft = true`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 emits unsigned 32-bit comparisons (`setb cl`, `jae`), places `bAddLeft` in a 4-byte stack slot (`push ecx`), and reuses the `val` argument slot (`[esp+0x18]`) for `whereIter` and both `InsertNode` sret destinations.
 */

struct SRenderUintMapPair {
    unsigned int m_nKey;
    unsigned int m_nValue;
};

struct SRenderUintTreeNode {
    SRenderUintTreeNode* m_pLeft;
    SRenderUintTreeNode* m_pParent;
    SRenderUintTreeNode* m_pRight;
    SRenderUintMapPair m_pair;
    char m_cColor;
    char m_bIsNil;
};

struct SRenderUintTreeIter {
    SRenderUintTreeNode* m_pNode;

    SRenderUintTreeIter(SRenderUintTreeNode* pNode) : m_pNode(pNode) {}
    SRenderUintTreeIter& operator--();
    bool operator==(const SRenderUintTreeIter& rhs) const {
        return m_pNode == rhs.m_pNode;
    }
};

struct SRenderUintInsertResult {
    SRenderUintTreeIter m_iter;
    bool m_bInserted;

    SRenderUintInsertResult(const SRenderUintTreeIter& iter, const bool& bInserted)
        : m_iter(iter), m_bInserted(bInserted) {}
};

class CRenderUintTreeMap {
public:
    unsigned char m_pad00[4];
    SRenderUintTreeNode* m_pHead;
    unsigned int m_nSize;

    SRenderUintTreeIter* InsertNode(SRenderUintTreeIter* pOut, bool bAddLeft, SRenderUintTreeNode* pWhereNode, const SRenderUintMapPair& val);
    SRenderUintInsertResult Insert(const SRenderUintMapPair& val);
};

SRenderUintInsertResult CRenderUintTreeMap::Insert(const SRenderUintMapPair& val) {
    SRenderUintTreeNode* pTryNode = m_pHead->m_pParent;
    SRenderUintTreeNode* pWhereNode = m_pHead;
    bool bAddLeft = true;

    while (!pTryNode->m_bIsNil) {
        pWhereNode = pTryNode;
        bAddLeft = (val.m_nKey < pTryNode->m_pair.m_nKey);
        pTryNode = bAddLeft ? pTryNode->m_pLeft : pTryNode->m_pRight;
    }

    SRenderUintTreeIter whereIter(pWhereNode);
    if (!bAddLeft) {
    } else if (whereIter == SRenderUintTreeIter(m_pHead->m_pLeft)) {
        return SRenderUintInsertResult(*InsertNode(&whereIter, true, pWhereNode, val), true);
    } else {
        --whereIter;
    }

    if (whereIter.m_pNode->m_pair.m_nKey < val.m_nKey) {
        return SRenderUintInsertResult(*InsertNode(&whereIter, bAddLeft, pWhereNode, val), true);
    } else {
        return SRenderUintInsertResult(whereIter, false);
    }
}
