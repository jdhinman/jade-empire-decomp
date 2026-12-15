// Function: je_audio_006735b0
// Address:  0x006735b0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:34:30.202Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006735b0
/*
 * Notes:
 * RemoveAudioStreamNode (Audio_Vorbis_Sound.cpp) is a file-local static helper that unlinks a specified node from the global singly linked list of active audio stream entries and releases its heap allocation via free().
 * 
 * Parameters and struct layout:
 * - Uses an MSVC 7.1 internal custom-register calling convention (internal linkage): pNode (SAudioStreamNode*) is passed in ESI with no stack arguments.
 * - SAudioStreamNode::m_pNext (SAudioStreamNode*) resides at offset +0x14.
 * - g_pStreamListHead (SAudioStreamNode*) is the file-static singly linked list head pointer.
 * 
 * Algorithm and side effects:
 * - Walks the singly linked list starting at g_pStreamListHead while tracking the previous node pointer (pPrev, initially null).
 * - When pCurr == pNode:
 *   1. If pPrev is non-null, links pPrev->m_pNext = pCurr->m_pNext.
 *   2. If pNode == g_pStreamListHead, advances g_pStreamListHead = pNode->m_pNext.
 *   3. Calls CRT free(pNode) and returns immediately.
 * - If the list is empty or pNode is not present in the list, returns without modifying the list or freeing memory.
 * 
 * Edge cases and invariants:
 * - Safely handles removing the head node, a middle/tail node, or a singleton list (both pPrev == null and pNode == head).
 * - Called from the audio stream update loop while holding the audio stream critical section.
 * 
 * Compiler codegen details:
 * - Because the function has internal static linkage, MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) automatically assigns pNode to the callee-saved register ESI so it survives the call to free() without prologue push/pop overhead, and aligns the traversal loop with a two-byte `mov edi, edi` NOP.
 */

#include "je_common.h"

struct SAudioStreamNode {
    unsigned char m_pad00[0x14];
    SAudioStreamNode* m_pNext;
};

static SAudioStreamNode* g_pStreamListHead;

extern "C" void free(void* pBlock);

static __declspec(noinline) void RemoveAudioStreamNode(SAudioStreamNode* pNode) {
    SAudioStreamNode* pPrev = 0;
    SAudioStreamNode* pCurr = g_pStreamListHead;
    while (pCurr != 0) {
        if (pCurr == pNode) {
            if (pPrev != 0) {
                pPrev->m_pNext = pCurr->m_pNext;
            }
            if (pNode == g_pStreamListHead) {
                g_pStreamListHead = pNode->m_pNext;
            }
            free(pNode);
            return;
        }
        pPrev = pCurr;
        pCurr = pCurr->m_pNext;
    }
}

void FlushAudioStreamNode(SAudioStreamNode* pNode) {
    RemoveAudioStreamNode(pNode);
}
