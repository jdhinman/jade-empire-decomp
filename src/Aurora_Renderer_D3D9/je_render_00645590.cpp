// Function: je_render_00645590
// Address:  0x00645590 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:37.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645590
/*
 * Notes:
 * CRbTree::EraseRange implements range erasure (equivalent to std::_Tree::erase(iterator first, iterator last)) on a red-black tree container used by the rendering subsystem, with a fast full-tree clear path when erasing [begin(), end()).
 * 
 * Subsystem & Parameters:
 * - Part of the Aurora rendering subsystem's STL red-black tree container (CRbTree, __thiscall, cleans 0x0C bytes via ret 0xC).
 * - Takes a hidden return-value CRbTreeIterator* sret pointer, CRbTreeIterator itFirst, and CRbTreeIterator itLast; returns the iterator following the last erased element.
 * 
 * Key Struct Layout & Offsets:
 * - CRbTree::m_pHead (sentinel head node) at +0x04; m_nSize at +0x08.
 * - SRbTreeNode: m_pLeft (+0x00), m_pParent (+0x04), m_pRight (+0x08), 0x14-byte value payload (+0x0C..+0x1F), m_nColor (+0x20), and m_bIsNil (+0x21).
 * 
 * Algorithm & Side Effects:
 * - If itFirst == begin() (m_pHead->m_pLeft) and itLast == end() (m_pHead), invokes EraseSubtree(m_pHead->m_pParent) (0x643330), resets m_pHead's parent/left/right pointers to m_pHead, zeroes m_nSize, and returns begin().
 * - Otherwise loops while itFirst != itLast, advancing itFirst in-order (descending right-then-leftmost or ascending while right child) and erasing each previous node via EraseNode (0x6443E0), returning itFirst.
 * 
 * Compiler Codegen Notes:
 * - Implementing the red-black tree iterator's post-increment and in-order Increment() helper inline with m_bIsNil at +0x21 reproduces MSVC 7.1's exact 72-instruction codegen, including the non-POD iterator sret convention.
 */

struct SRbTreeNode {
    SRbTreeNode* m_pLeft;
    SRbTreeNode* m_pParent;
    SRbTreeNode* m_pRight;
    unsigned char m_aValue[0x14];
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

struct CRbTreeIterator {
    SRbTreeNode* m_pNode;

    CRbTreeIterator(SRbTreeNode* pNode) : m_pNode(pNode) {}

    void Increment()
    {
        if (!m_pNode->m_bIsNil)
        {
            if (!m_pNode->m_pRight->m_bIsNil)
            {
                m_pNode = m_pNode->m_pRight;
                while (!m_pNode->m_pLeft->m_bIsNil)
                {
                    m_pNode = m_pNode->m_pLeft;
                }
            }
            else
            {
                SRbTreeNode* pParent;
                while (!(pParent = m_pNode->m_pParent)->m_bIsNil && m_pNode == pParent->m_pRight)
                {
                    m_pNode = pParent;
                }
                m_pNode = pParent;
            }
        }
    }

    CRbTreeIterator operator++(int)
    {
        CRbTreeIterator prev = *this;
        Increment();
        return prev;
    }

    bool operator==(const CRbTreeIterator& rhs) const { return m_pNode == rhs.m_pNode; }
    bool operator!=(const CRbTreeIterator& rhs) const { return m_pNode != rhs.m_pNode; }
};

class CRbTree {
public:
    unsigned char m_pad00[0x4];
    SRbTreeNode* m_pHead;
    unsigned int m_nSize;

    void EraseSubtree(SRbTreeNode* pRoot);
    CRbTreeIterator EraseNode(CRbTreeIterator itWhere);
    CRbTreeIterator EraseRange(CRbTreeIterator itFirst, CRbTreeIterator itLast);
};

CRbTreeIterator CRbTree::EraseRange(CRbTreeIterator itFirst, CRbTreeIterator itLast)
{
    if (itFirst == CRbTreeIterator(m_pHead->m_pLeft) && itLast == CRbTreeIterator(m_pHead))
    {
        EraseSubtree(m_pHead->m_pParent);
        m_pHead->m_pParent = m_pHead;
        m_nSize = 0;
        m_pHead->m_pLeft = m_pHead;
        m_pHead->m_pRight = m_pHead;
        return CRbTreeIterator(m_pHead->m_pLeft);
    }
    else
    {
        while (itFirst != itLast)
        {
            EraseNode(itFirst++);
        }
        return itFirst;
    }
}
