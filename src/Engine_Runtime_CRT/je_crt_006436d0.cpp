// Function: je_crt_006436d0
// Address:  0x006436d0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:54:06.518Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006436d0
/*
 * Notes:
 * Role/Subsystem:
 * Standard Dinkumware/MSVC 7.1 STL red-black tree iterator distance helper (`std::_Distance2` / `ComputeTreeDistance` in `Engine_Runtime_CRT.cpp`). Counts the number of in-order elements in the half-open range `[itFirst, itLast)` of a `std::map` / `std::set` red-black tree and accumulates the count into `nDistance`.
 * 
 * Parameters & Key Struct Offsets:
 * - `itFirst` (`CRedBlackIterator`, `[esp+0x4]`, held in `ecx`): starting tree node pointer.
 * - `itLast` (`CRedBlackIterator`, `[esp+0x8]`, preserved in `esi`): sentinel/end tree node pointer.
 * - `nDistance` (`unsigned int&`, `[esp+0xc]`, held in `edx`): output accumulator incremented once per visited node (`cdecl` `ret`).
 * - `CRedBlackNode` offsets: `+0x00` (`m_pLeft`), `+0x04` (`m_pParent`), `+0x08` (`m_pRight`), `+0x21` (`m_bIsNil`, `unsigned char`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops while `itFirst.m_pNode != itLast.m_pNode`, incrementing `*pnDistance` by `1` on each step.
 * 2. Advances `itFirst` via standard RB-tree in-order successor: ignores nil nodes (`m_bIsNil != 0`), descends to the leftmost node of `m_pRight` when a non-nil right child exists, or climbs `m_pParent` links while the current node is a right child.
 * 3. Only mutates `*pnDistance`; tree structure is read-only.
 * 
 * Modding & Codegen Notes:
 * Inlined Dinkumware `_Tree::iterator::operator++` inside `std::_Distance2`. Because `CRedBlackNode::m_bIsNil` sits at `+0x21`, this instantiation corresponds to a `std::map`/`std::set` with a 20-byte value payload (`+0x0c`..`+0x1f`, color byte at `+0x20`).
 */

struct CRedBlackNode {
    CRedBlackNode* m_pLeft;
    CRedBlackNode* m_pParent;
    CRedBlackNode* m_pRight;
    unsigned char m_pad0C[0x15];
    unsigned char m_bIsNil;
};

struct CRedBlackIterator {
    CRedBlackNode* m_pNode;

    void Increment() {
        if (!m_pNode->m_bIsNil) {
            if (!m_pNode->m_pRight->m_bIsNil) {
                CRedBlackNode* pMin = m_pNode->m_pRight;
                while (!pMin->m_pLeft->m_bIsNil) {
                    pMin = pMin->m_pLeft;
                }
                m_pNode = pMin;
            } else {
                CRedBlackNode* pParent;
                while (!(pParent = m_pNode->m_pParent)->m_bIsNil && m_pNode == pParent->m_pRight) {
                    m_pNode = pParent;
                }
                m_pNode = pParent;
            }
        }
    }
};

void ComputeTreeDistance(CRedBlackIterator itFirst, CRedBlackIterator itLast, unsigned int& nDistance) {
    for (; itFirst.m_pNode != itLast.m_pNode; itFirst.Increment()) {
        ++nDistance;
    }
}
