// Function: je_crt_005247c0
// Address:  0x005247c0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:03:04.746Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005247c0
/*
 * Notes:
 * Subsystem: Engine Runtime / GUI Panel Object Lifecycle (Engine_Runtime_CRT.cpp).
 * 
 * Role: Compiler-generated scalar deleting destructor thunk for CGuiPanelBase (GUI panel/widget base class in the 0x00523xxx-0x00524xxx UI module). Invoked through vtable slot 0 whenever a polymorphic CGuiPanelBase-derived object is destroyed via delete or explicit virtual destructor dispatch.
 * 
 * Parameters & ABI:
 * - this (ecx, __thiscall): Pointer to the CGuiPanelBase instance being torn down.
 * - uFlags (unsigned int, stack +0x04, callee-cleaned ret 0x4): MSVC deleting-destructor bitmask; bit 0 (0x1) indicates that heap deallocation via operator delete (0x006b2306) must follow destructor execution.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in esi and calls the non-deleting destructor DestroyPanel (0x00523870) to release owned GUI panel resources and child controls.
 * 2. Tests bit 0 of uFlags (test BYTE PTR [esp+0x8], 1). When set, passes this to operator delete / FreeGuiMemory (0x006b2306) and cleans the 4-byte cdecl argument.
 * 3. Returns the original this pointer in eax as required by the MSVC x86 virtual deleting destructor ABI.
 * 
 * Compiler Codegen Notes:
 * Emits the exact 11-instruction / 30-byte MSVC 7.1 /O2 scalar deleting destructor sequence with zero stack frame overhead beyond saving esi.
 */

extern void FreeGuiMemory(void* pBlock);

class CGuiPanelBase {
public:
    void DestroyPanel();
    void* ScalarDeletingDestructor(unsigned int uFlags);
};

void* CGuiPanelBase::ScalarDeletingDestructor(unsigned int uFlags) {
    DestroyPanel();
    if (uFlags & 1) {
        FreeGuiMemory(this);
    }
    return this;
}
