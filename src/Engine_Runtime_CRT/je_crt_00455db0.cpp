// Function: je_crt_00455db0
// Address:  0x00455db0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:00.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00455db0
/*
 * Notes:
 * Subsystem & Role:
 * Linked-list teardown helper (`CExoLinkedList::ClearAndDeleteElements`) in `Engine_Runtime_CRT.cpp` (adjacent to `cengineanimation.cpp` and `cfactions.cpp`), draining an intrusive/pointer-owning `CExoLinkedList` and freeing each popped element via global `::operator delete`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`):
 * - `this + 0x00` (`m_pHead`): pointer to the head node of the linked list (`NULL` when empty).
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Checks whether `m_pHead` (`[esi]`) is `NULL`; if empty, skips the loop and returns immediately.
 * 3. In a loop while `m_pHead != NULL`, sets `ECX = this`, calls `CExoLinkedList::RemoveHead()` (`0x00654cb0`) to unlink and return the head payload pointer in `EAX`, pushes `EAX`, and frees it via `::operator delete` (`0x006b2306`) with `__cdecl` stack cleanup (`add esp, 0x4`).
 * 4. Restores `ESI` and returns.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, a `while (m_pHead != 0)` loop calling `::operator delete(RemoveHead())` compiles to a head-guarded `do-while` loop of 13 instructions (31 bytes) with zero stack delta.
 */

class CExoLinkedList {
public:
    void* m_pHead;

    void* RemoveHead();
    void ClearAndDeleteElements();
};

void CExoLinkedList::ClearAndDeleteElements() {
    while (m_pHead != 0) {
        ::operator delete(RemoveHead());
    }
}
