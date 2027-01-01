// Function: je_crt_00643390
// Address:  0x00643390 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:11:46.188Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643390
/*
 * Notes:
 * List sentinel allocator at 0x00643390. cdecl, no arguments, result in EAX. The function allocates a 0x2C-byte node, writes the node pointer into offset +0 and offset +4 so the node points at itself in both directions, and returns the node. Caller 0x00646090 uses this as the empty-list sentinel. The 0x24-byte tail is payload or unused header space; only the two link fields are initialized here. A failed malloc is not checked, so a null return would fault on the first store. Modders replacing the allocator must keep the 0x2C size and the self-linked empty state, otherwise list walks that stop at the sentinel will run off the ring.
 */

extern "C" void* malloc(unsigned int nSize);
struct SListNode {
    SListNode* m_pNext;
    SListNode* m_pPrev;
    unsigned char m_pad08[0x24];
};
SListNode* AllocListSentinelNode() {
    SListNode* pNode = (SListNode*)malloc(0x2c);
    SListNode** ppNext = &pNode->m_pNext;
    SListNode** ppPrev = &pNode->m_pPrev;
    *ppNext = pNode;
    *ppPrev = pNode;
    return pNode;
}
