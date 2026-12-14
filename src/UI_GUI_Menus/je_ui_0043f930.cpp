// Function: je_ui_0043f930
// Address:  0x0043f930 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:28:14.707Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f930
/*
 * Notes:
 * Subsystem & Role:
 * Conditional queue pop helper (`CGuiQueueContainer::PopNextItem`) in `UI_GUI_Menus.cpp` that checks whether the embedded queue at offset `+0x14` is non-empty and, if so, pops and returns its front item; otherwise returns `NULL`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`), returning `void*` in `EAX`:
 * - `this + 0x14` (`m_ItemQueue`): embedded `CGuiItemQueue` sub-object.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and `EDI`, computes `ESI = &this->m_ItemQueue` (`ecx + 0x14`), sets `ECX = ESI`, and clears `EDI = 0`.
 * 2. Calls `CGuiItemQueue::HasItems()` (`0x00435b50`).
 * 3. If non-zero, restores `EDI` and `ESI`, sets `ECX = &this->m_ItemQueue`, and tail-calls `CGuiItemQueue::PopFront()` (`jmp 0x00436420`).
 * 4. If zero, moves `EDI` (`0`) into `EAX`, restores `EDI` and `ESI`, and returns `NULL`.
 * 
 * Compiler Codegen Notes:
 * Initializing `void* pResult = 0;` before `if (m_ItemQueue.HasItems()) pResult = m_ItemQueue.PopFront(); return pResult;` causes MSVC 7.1 `/O2 /Oy` to keep `0` in `EDI` across the first call and emit a sibling tail-call `jmp` on the true branch, matching all 16 instructions (32 bytes) with zero stack delta.
 */

class CGuiItemQueue {
public:
    int HasItems();
    void* PopFront();
};

class CGuiQueueContainer {
public:
    unsigned char m_pad00[0x14];
    CGuiItemQueue m_ItemQueue;

    void* PopNextItem();
};

void* CGuiQueueContainer::PopNextItem() {
    void* pResult = 0;
    if (m_ItemQueue.HasItems()) {
        pResult = m_ItemQueue.PopFront();
    }
    return pResult;
}
