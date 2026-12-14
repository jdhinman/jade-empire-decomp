// Function: je_ui_0054b9c0
// Address:  0x0054b9c0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:45:23.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054b9c0
/*
 * Notes:
 * CUiControl::SetVisibleDefault is a thin virtual-dispatch wrapper on a UI control that forwards its first argument to the control's virtual method at vtable slot +0x08 while overriding the second parameter to 1.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CUiControl instance (vtable pointer at +0x00).
 * - nParam ([esp+0x04]): forwarded 32-bit parameter passed unchanged to SetVisibleImpl.
 * - bUnused ([esp+0x08]): incoming second 32-bit parameter slot, overwritten in-place with 1 prior to tail-calling vtable +0x08.
 * 
 * Algorithm and side effects:
 * Loads the vtable pointer from [ecx] into eax, overwrites the second stack argument at [esp+0x08] with immediate 1, and tail-jumps directly to [eax+0x08] so the callee receives the same this pointer and cleans up the 8-byte stack frame.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 /O2 /Oy performs sibling tail-call optimization across the virtual call when signatures match (two 4-byte stack arguments), emitting mov eax,[ecx]; mov DWORD PTR [esp+0x8],1; jmp DWORD PTR [eax+0x8] (13 bytes).
 */

struct CUiControl {
    virtual void Pad00();
    virtual void Pad04();
    virtual void SetVisibleImpl(int nParam, int bFlag);

    void SetVisibleDefault(int nParam, int bUnused);
};

void CUiControl::SetVisibleDefault(int nParam, int bUnused) {
    SetVisibleImpl(nParam, 1);
}
