// Function: je_ui_00527800
// Address:  0x00527800 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:06:48.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527800
/*
 * Notes:
 * CGuiWidgetContainer::QueryActiveChildState (0x00527800, 17 B) checks whether the active child widget pointer at offset +0x58 is non-null; if present, it tail-calls virtual slot 19 (vtable offset +0x4c) on that child, otherwise it returns 0.
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiWidgetContainer instance storing IGuiChildWidget* m_pActiveChild at offset +0x58.
 * - No stack parameters; returns int in eax.
 * 
 * Behavior & Invariants:
 * 1. Tests this->m_pActiveChild (+0x58) against null.
 * 2. If non-null, loads m_pActiveChild into ecx, fetches its vftable, and tail-jumps to [eax+0x4c].
 * 3. If null, clears eax to 0 and returns safely.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 7-instruction conditional virtual tail-call (cmp dword ptr [ecx+0x58],0; je; mov ecx,[ecx+0x58]; mov eax,[ecx]; jmp [eax+0x4c]; xor eax,eax; ret) in 17 bytes.
 */

struct IGuiChildWidget {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18();
    virtual int QueryState();
};

struct CGuiWidgetContainer {
    unsigned char m_pad00[0x58];
    IGuiChildWidget* m_pActiveChild;

    int QueryActiveChildState();
};

int CGuiWidgetContainer::QueryActiveChildState() {
    if (m_pActiveChild != 0) {
        return m_pActiveChild->QueryState();
    }
    return 0;
}
