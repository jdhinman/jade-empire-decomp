// Function: je_crt_00694ef0
// Address:  0x00694ef0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:36.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694ef0
/*
 * Notes:
 * Subsystem & Role:
 * NWScript virtual machine debugger attachment setter CVirtualMachine::SetDebugger in Engine_Runtime_CRT.cpp. Stores the provided CVMDebugger* pointer at offset +0x3B8 and, if non-null, immediately invokes its virtual OnAttach() notification at vtable offset +0x04 (slot 1).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CVirtualMachine* with CVMDebugger* m_pDebugger at +0x3B8.
 * - pDebugger ([esp+0x04]): CVMDebugger* nullable debugger interface pointer.
 * - CVMDebugger vtable +0x04 (slot 1): virtual void OnAttach().
 * 
 * Algorithm & Side Effects:
 * 1. Writes pDebugger into m_pDebugger (+0x3B8) unconditionally (allowing detachment when NULL).
 * 2. If pDebugger != NULL, invokes virtual slot 1 (vtable +0x04) on pDebugger.
 * 3. Returns and cleans 4 bytes via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 schedules test eax, eax before the store to [ecx+0x3b8] and dispatches directly via [edx+0x4] across all 8 instructions.
 */

class CVMDebugger {
public:
    virtual void VFunc0();
    virtual void OnAttach();
};

class CVirtualMachine {
public:
    unsigned char m_pad00[0x3b8];
    CVMDebugger* m_pDebugger;

    void SetDebugger(CVMDebugger* pDebugger);
};

void CVirtualMachine::SetDebugger(CVMDebugger* pDebugger) {
    m_pDebugger = pDebugger;
    if (pDebugger != 0) {
        pDebugger->OnAttach();
    }
}
