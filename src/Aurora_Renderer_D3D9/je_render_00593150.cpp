// Function: je_render_00593150
// Address:  0x00593150 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:12.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593150
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CGuiListBox::GetNodeAt` in the GUI list/menu subsystem (adjacent to `lti_mgspsel`, `LabelSelected`, `ListAvailable`, `TGuiLabel`, and `ListDesc` widget references). It traverses a singly linked list of GUI list nodes starting from `m_pHead` and returns the node at unsigned index `nIndex`, or `NULL` if the list terminates early.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CGuiListBox*`) in `ecx` and a single unsigned 32-bit index parameter `nIndex` (`[esp+0x4]`, callee-cleaned via `ret 0x4`).
 * - `this + 0x38`: `CGuiListNode* m_pHead` (head pointer of the singly linked list).
 * - `node + 0x04`: `CGuiListNode* m_pNext` (pointer to the next node in the list).
 * 
 * Algorithm and side effects:
 * 1. Loads `pNode = m_pHead` into `eax`, `nIndex` into `ecx`, and initializes loop counter `edx = 0`.
 * 2. If `nIndex == 0` (`test ecx, ecx; jbe`), returns `m_pHead` immediately.
 * 3. Loops `nIndex` times: increments `edx`, breaks if `pNode == NULL` (`test eax, eax; je`), compares `edx` against `ecx`, advances `pNode = pNode->m_pNext`, and branches back (`jb`) while `edx < nIndex`.
 * 4. Returns `pNode` in `eax`.
 * 
 * Edge cases and compiler codegen:
 * If `nIndex` exceeds the list length, the null check stops traversal safely and returns `NULL`. Under MSVC 7.1 `/O2 /Oy`, the loop header is 16-byte aligned with `lea ecx, [ecx+0x0]` and `mov eax, DWORD PTR [eax+0x4]` is scheduled between `cmp` and `jb` since `mov` preserves flags.
 */

struct CGuiListNode {
    void* m_pData;
    CGuiListNode* m_pNext;
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x38];
    CGuiListNode* m_pHead;

    CGuiListNode* GetNodeAt(unsigned int nIndex);
};

CGuiListNode* CGuiListBox::GetNodeAt(unsigned int nIndex) {
    unsigned int i = 0;
    CGuiListNode* pNode = m_pHead;
    while (i++ < nIndex) {
        if (!pNode) {
            break;
        }
        pNode = pNode->m_pNext;
    }
    return pNode;
}
