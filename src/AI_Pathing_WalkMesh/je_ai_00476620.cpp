// Function: je_ai_00476620
// Address:  0x00476620 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:36.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476620
/*
 * Notes:
 * Freelist pop at 0x00476620. this is ECX. The list stores the head node at +0 and a live count at +4. Each node stores its successor at +8. If the head is null the function returns null in EAX and leaves the count unchanged. Otherwise it unlinks the head, decrements the count with add -1, and returns the unlinked node. The successor is loaded before the count decrement. Caller 0x004C94A0 consumes the returned node. Modders must keep the +8 next offset and the count at +4; a void unlink that drops the returned node would break callers that recycle the popped object. The function does not clear the popped node's next pointer.
 */

struct CFreeNode {
    char m_pad[8];
    CFreeNode* m_pNext;
};
struct CFreeList {
    CFreeNode* m_pHead;
    int m_nCount;
    CFreeNode* Pop();
};
CFreeNode* CFreeList::Pop() {
    CFreeNode* pNode = m_pHead;
    if (pNode) {
        CFreeNode* pNext = pNode->m_pNext;
        m_nCount--;
        m_pHead = pNext;
    }
    return pNode;
}
