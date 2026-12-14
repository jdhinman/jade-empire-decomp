// Function: je_crt_0055d5a0
// Address:  0x0055d5a0 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:16:04.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d5a0
/*
 * Notes:
 * Role & Subsystem: Event/input routing member function in Engine_Runtime_CRT.cpp (third member of the router family alongside 0x55d540 and 0x55d570) that filters positive mode notifications (1 and 3) and forwards qualifying events to an embedded polymorphic subhandler with event identifier 0x2E (46).
 * 
 * Parameters & Struct Layout: Standard __thiscall (router instance in ECX, two 32-bit stack parameters: unused first parameter at [esp+0x4] and integer mode nMode at [esp+0x8], callee cleans 8 bytes via ret 0x8). Accesses the embedded CEventSubHandler subobject at offset +0x4C4 (vtable pointer at +0x4C4, virtual method DispatchEvent(int, int) at vtable slot 6, offset +0x18).
 * 
 * Algorithm & Side Effects: Checks whether nMode equals 1 or 3. If so, dispatches DispatchEvent(46, nMode) on the embedded subhandler at this + 0x4C4. For any other mode value, returns immediately with no side effects.
 * 
 * Edge Cases & Invariants: The first stack argument is intentionally unused and overwritten with constant event ID 0x2E before forwarding. Because the subhandler is embedded directly inside CEventRouter at +0x4C4, no null check is performed, though its vtable pointer must be initialized whenever nMode is 1 or 3.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) recognizes the matching 8-byte __thiscall frame and lowers the virtual call to a sibling tail-call: adjusts ECX by +0x4C4, overwrites [esp+0x8] with nMode and [esp+0x4] with 0x2E, and executes jmp DWORD PTR [edx+0x18] without a stack frame or saved registers.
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

    void OnSecondaryModeEvent(int nUnused, int nMode);
};

void CEventRouter::OnSecondaryModeEvent(int nUnused, int nMode) {
    (void)nUnused;
    if (nMode == 1 || nMode == 3) {
        CEventSubHandler* pHandler = &m_SubHandler;
        pHandler->DispatchEvent(46, nMode);
    }
}
