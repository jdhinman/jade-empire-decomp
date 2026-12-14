// Function: je_render_00596420
// Address:  0x00596420 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:48:10.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596420
/*
 * Notes:
 * CAurSortedNode::InsertSorted inserts this intrusive doubly-linked list node into a sorted list headed by *ppHead in either ascending or descending order. Using the __thiscall convention with two stack parameters—ppHead (CAurSortedNode**) and bAscending (bool, cleaned via ret 0x8)—the node layout consists of its vtable pointer at +0x00 (with virtual int Compare(CAurSortedNode*) at vtable +0x00), m_pNext at +0x04, m_pPrev at +0x08, and m_ppHead at +0x0C.
 * 
 * If *ppHead is null, the node initializes m_ppHead = ppHead, clears m_pNext and m_pPrev to null, and sets *ppHead = this. Otherwise, it walks from *ppHead along m_pNext calling virtual Compare(pCur): when bAscending is true, it stops at the first node with Compare(pCur) >= 0; when false, it stops at Compare(pCur) <= 0. If the walk reaches the end of the list (pCur == null), it appends this via AppendToList(ppHead). Otherwise, it splices this immediately before pCur by updating m_ppHead, m_pNext, m_pPrev, linking either m_pPrev->m_pNext or *m_ppHead to this, and setting pCur->m_pPrev = this.
 * 
 * Under MSVC 7.1 /O2, structuring the outer guard as if (pCur) { ... } else { ... } places the empty-list initialization block at the tail and duplicates the ret 0x8 epilogues across all 72 instructions.
 */

class CAurSortedNode {
public:
    CAurSortedNode* m_pNext;
    CAurSortedNode* m_pPrev;
    CAurSortedNode** m_ppHead;

    virtual int Compare(CAurSortedNode* pOther);

    void AppendToList(CAurSortedNode** ppHead);
    void InsertSorted(CAurSortedNode** ppHead, bool bAscending);
};

void CAurSortedNode::InsertSorted(CAurSortedNode** ppHead, bool bAscending) {
    CAurSortedNode* pCur = *ppHead;
    if (pCur) {
        if (bAscending) {
            while (pCur) {
                if (Compare(pCur) >= 0) {
                    break;
                }
                pCur = pCur->m_pNext;
            }
        } else {
            while (pCur) {
                if (Compare(pCur) <= 0) {
                    break;
                }
                pCur = pCur->m_pNext;
            }
        }

        if (pCur) {
            m_ppHead = pCur->m_ppHead;
            m_pNext = pCur;
            m_pPrev = pCur->m_pPrev;
            if (m_pPrev) {
                m_pPrev->m_pNext = this;
            } else {
                *m_ppHead = this;
            }
            pCur->m_pPrev = this;
        } else {
            AppendToList(ppHead);
        }
    } else {
        m_ppHead = ppHead;
        m_pNext = 0;
        m_pPrev = 0;
        *ppHead = this;
    }
}
