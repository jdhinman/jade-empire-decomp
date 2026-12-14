// Function: je_render_00593180
// Address:  0x00593180 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:24:14.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593180
/*
 * Notes:
 * Subsystem & Role:
 * Linked-list traversal helper (`CAurRenderNodeList::FindLastActiveNode`) in `Aurora_Renderer_D3D9.cpp` (adjacent to `lti_mgspsel` / GUI render list management) that scans a singly-linked list of render/UI nodes starting at offset `+0x28` and returns the last node whose flags byte at `+0x18` has bit 3 (`0x8`) set.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`), returning `SRenderListNode*` in `EAX` (or `NULL` if no matching node is found):
 * - `this + 0x28` (`m_pHead`): head pointer of the singly-linked `SRenderListNode` chain.
 * - `SRenderListNode + 0x04` (`m_pNext`): pointer to next node in the list.
 * - `SRenderListNode + 0x18` (`m_nFlags`): 1-byte flags field tested against mask `0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pHead` (`[ecx+0x28]`) into `ECX` and clears `EAX` (`pLastMatch = NULL`).
 * 2. If `m_pHead == NULL`, returns `NULL` immediately.
 * 3. Hoists the bitmask `0x08` into `DL` and loops over `pNode = pNode->m_pNext` until `NULL`, updating `EAX = ECX` whenever `(pNode->m_nFlags & 0x08) != 0`.
 * 4. Returns `pLastMatch` in `EAX`.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, a `for` loop scanning `m_pHead` and testing `(pNode->m_nFlags & 8)` hoists `mov dl, 0x8` before the aligned loop body, emitting this exact frameless 31-byte function with zero stack delta.
 */

struct SRenderListNode {
    unsigned char m_pad00[0x4];
    SRenderListNode* m_pNext;
    unsigned char m_pad08[0x10];
    unsigned char m_nFlags;
};

class CAurRenderNodeList {
public:
    unsigned char m_pad00[0x28];
    SRenderListNode* m_pHead;

    SRenderListNode* FindLastActiveNode();
};

SRenderListNode* CAurRenderNodeList::FindLastActiveNode() {
    SRenderListNode* pLastMatch = 0;
    for (SRenderListNode* pNode = m_pHead; pNode != 0; pNode = pNode->m_pNext) {
        if (pNode->m_nFlags & 8) {
            pLastMatch = pNode;
        }
    }
    return pLastMatch;
}
