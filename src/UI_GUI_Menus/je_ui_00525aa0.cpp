// Function: je_ui_00525aa0
// Address:  0x00525aa0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:03:24.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525aa0
/*
 * Notes:
 * Subsystem: UI / GUI Menus & Controls (UI_GUI_Menus.cpp).
 * 
 * Role: Compiler-generated scalar deleting destructor thunk for CGuiScrollBar (GUI control widget in the 0x00525xxx UI control module). Dispatched via vtable slot 0 during polymorphic destruction of a CGuiScrollBar or derived GUI control.
 * 
 * Parameters & ABI:
 * - this (ecx, __thiscall): Pointer to the CGuiScrollBar instance being destroyed.
 * - uFlags (unsigned int, stack +0x04, callee-cleaned ret 0x4): MSVC deleting-destructor bitmask; bit 0 (0x1) requests heap deallocation via operator delete (0x006b2306) after destructor teardown.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in esi and invokes DestroyScrollBar (0x00525960) to release scrollbar child widgets, textures, and base GUI control state.
 * 2. Checks bit 0 of uFlags (test BYTE PTR [esp+0x8], 1). If set, calls operator delete / FreeGuiControlMemory (0x006b2306) on this and pops the 4-byte cdecl argument.
 * 3. Returns this in eax per the MSVC x86 virtual deleting destructor calling convention.
 * 
 * Compiler Codegen Notes:
 * Produces the exact 11-instruction / 30-byte MSVC 7.1 /O2 scalar deleting destructor sequence with zero stack delta.
 */

extern void FreeGuiControlMemory(void* pBlock);

class CGuiScrollBar {
public:
    void DestroyScrollBar();
    void* ScalarDeletingDestructor(unsigned int uFlags);
};

void* CGuiScrollBar::ScalarDeletingDestructor(unsigned int uFlags) {
    DestroyScrollBar();
    if (uFlags & 1) {
        FreeGuiControlMemory(this);
    }
    return this;
}
