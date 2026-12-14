// Function: je_crt_0055d570
// Address:  0x0055d570 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:14:58.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d570
/*
 * Notes:
 * Role & Subsystem: Event/input routing member function in Engine_Runtime_CRT.cpp (companion to the forward-mode router at 0x55d540) that filters negative mode notifications (-1 and -3) and forwards qualifying events to an embedded polymorphic subhandler with event identifier 0x2C (44).
 * 
 * Parameters & Struct Layout: Standard __thiscall (router instance in ECX, two 32-bit stack parameters: unused first parameter at [esp+0x4] and signed integer mode nMode at [esp+0x8], callee cleans 8 bytes via ret 0x8). Accesses the embedded CEventSubHandler subobject at offset +0x4C4 (vtable pointer at +0x4C4, virtual method DispatchEvent(int, int) at vtable slot 6, offset +0x18).
 * 
 * Algorithm & Side Effects: Checks whether nMode equals -1 (0xffffffff) or -3 (0xfffffffd). When matched, dispatches DispatchEvent(44, nMode) on the embedded subhandler at this + 0x4C4. For all other values of nMode, returns immediately with no side effects.
 * 
 * Edge Cases & Invariants: The first stack argument is ignored and overwritten with constant event ID 0x2C before forwarding. Because the subhandler is embedded directly inside CEventRouter at +0x4C4, no null check is performed, though its vtable pointer must be initialized whenever nMode is -1 or -3.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) detects the identical 8-byte __thiscall frame and transforms the virtual call into a sibling tail-call: adjusts ECX by +0x4C4, overwrites [esp+0x8] with nMode and [esp+0x4] with 0x2C, and executes jmp DWORD PTR [edx+0x18] with no prologue or saved registers.
 */

#include "je_common.h"

class CEventSubHandler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void DispatchEvent(int nEventId, int nMode);
};

class CEventRouter {
public:
    unsigned char m_pad00[0x4C4];
    CEventSubHandler m_SubHandler;  // +0x4C4

    void OnReverseModeEvent(int nUnused, int nMode);
};

void CEventRouter::OnReverseModeEvent(int nUnused, int nMode) {
    (void)nUnused;
    if (nMode == -1 || nMode == -3) {
        CEventSubHandler* pHandler = &m_SubHandler;
        pHandler->DispatchEvent(44, nMode);
    }
}
