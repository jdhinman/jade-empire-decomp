// Function: je_audio_006734f0
// Address:  0x006734f0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:34:46.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006734f0
/*
 * Notes:
 * Function Role & Subsystem:
 * Internal singly-linked list unlinking and deallocation helper in Audio_Vorbis_Sound.cpp (RemoveAudioStreamNode) that locates a target audio stream node in the global active-stream list, removes it from the chain, and frees its memory.
 * 
 * Parameters & Data Structures:
 * - pTarget (SAudioStreamNode*, custom register ABI in esi): Pointer to the node to unlink and free.
 * - SAudioStreamNode:
 *   - +0x14: SAudioStreamNode* m_pNext (next pointer in the singly-linked list).
 * - Global g_pAudioStreamList (SAudioStreamNode* at 0x821B64): Head pointer of the global audio stream list.
 * 
 * Algorithm & Side Effects:
 * Caches g_pAudioStreamList in pHead and traverses from pHead with a trailing pPrev pointer until pCur == pTarget or pCur == NULL. If found, links pPrev->m_pNext = pCur->m_pNext when pPrev is non-null, updates g_pAudioStreamList = pTarget->m_pNext when pTarget == pHead, calls free(pTarget) (0x6B2306), and returns. If not found or the list is empty, returns without side effects.
 * 
 * Edge Cases & Codegen Notes:
 * Safely handles an empty list, removing the head node, removing a middle/tail node, and a target not present in the list. Because RemoveAudioStreamNode is a TU-local static function whose address is never taken, MSVC 7.1 /O2 automatically selects a custom register ABI passing pTarget in esi while keeping pHead in edx, pPrev in ecx, and pCur in eax, with 2-byte `mov edi, edi` loop alignment.
 */

struct SAudioStreamNode {
    unsigned char m_pad00[0x14];
    SAudioStreamNode* m_pNext;
};

extern SAudioStreamNode* g_pAudioStreamList;
extern "C" void free(void* pBlock);

static __declspec(noinline) void RemoveAudioStreamNode(SAudioStreamNode* pTarget) {
    SAudioStreamNode* pHead = g_pAudioStreamList;
    SAudioStreamNode* pPrev = 0;
    SAudioStreamNode* pCur = pHead;
    while (pCur != 0) {
        if (pCur == pTarget) {
            if (pPrev != 0) {
                pPrev->m_pNext = pCur->m_pNext;
            }
            if (pTarget == pHead) {
                g_pAudioStreamList = pTarget->m_pNext;
            }
            free(pTarget);
            return;
        }
        pPrev = pCur;
        pCur = pCur->m_pNext;
    }
}

void CloseAudioStreamNode(SAudioStreamNode* pNode) {
    if (pNode != 0) {
        RemoveAudioStreamNode(pNode);
    }
}
