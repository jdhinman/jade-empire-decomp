// Function: je_crt_00642a00
// Address:  0x00642a00 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:10:38.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642a00
/*
 * Notes:
 * Role & Subsystem:
 * CRenderList::Clear (VA 0x00642a00, 50 bytes, __thiscall) frees every node of a singly-linked list embedded in a renderer resource object (invoked at offset +0x20 during resource teardown in 0x00646dd0 after releasing its COM/Direct3D interface) and resets both list endpoints to null.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> EDI): CRenderList pointer.
 *   - +0x00 (CRenderListNode* m_pHead): head pointer of the singly-linked list.
 *   - +0x04 (CRenderListNode* m_pTail): tail pointer (or secondary list field) cleared to 0 upon completion.
 * - CRenderListNode:
 *   - +0x00 (void* m_pData): node payload pointer (not destroyed by Clear; node itself is POD).
 *   - +0x04 (CRenderListNode* m_pNext): link to the next node in the list.
 * - Callee operator delete (VA 0x006b450d, __cdecl): deallocates each CRenderListNode with caller stack cleanup (`add esp, 4`).
 * 
 * Algorithm & Edge Cases:
 * 1. Loads m_pHead into ESI; if the list is already empty (ESI == 0), skips the loop directly to the reset writes.
 * 2. Iterates while pNode != nullptr: saves the current node pointer in EAX, advances pNode = pNode->m_pNext (+0x04) before freeing so there is no use-after-free, and calls operator delete(pDelete).
 * 3. After freeing all nodes, writes 0 to both m_pHead (+0x00) and m_pTail (+0x04). Safe to call on an empty list or repeatedly (idempotent).
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) preserves ESI/EDI, emits a 6-byte `lea ebx, [ebx+0x0]` loop-alignment NOP before the 16-byte-aligned loop body, keeps `pNode` in ESI across the cdecl delete call, and resets `[edi]` and `[edi+4]` to 0 before epilogue.
 */

#include "je_common.h"

struct CRenderListNode {
    void* m_pData;
    CRenderListNode* m_pNext;
};

class CRenderList {
public:
    CRenderListNode* m_pHead;
    CRenderListNode* m_pTail;

    void Clear();
};

void CRenderList::Clear() {
    CRenderListNode* pNode = m_pHead;
    while (pNode != 0) {
        CRenderListNode* pDelete = pNode;
        pNode = pNode->m_pNext;
        delete pDelete;
    }
    m_pHead = 0;
    m_pTail = 0;
}
