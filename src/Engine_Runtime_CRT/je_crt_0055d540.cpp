// Function: je_crt_0055d540
// Address:  0x0055d540 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:13:50.890Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d540
/*
 * Notes:
 * Role & Subsystem: Event/input routing member function in Engine_Runtime_CRT.cpp that filters incoming mode notifications and forwards qualifying events (modes 1 and 3) to an embedded polymorphic subhandler with event identifier 0x2B (43).
 * 
 * Parameters & Struct Layout: Standard __thiscall (router instance in ECX, two 32-bit stack parameters: unused first parameter at [esp+0x4] and integer mode nMode at [esp+0x8], callee cleans 8 bytes via ret 0x8). Accesses an embedded CEventSubHandler subobject at offset +0x4C4 (vtable pointer at +0x4C4, virtual method DispatchEvent(int, int) at vtable slot 6, offset +0x18).
 * 
 * Algorithm & Side Effects: Checks whether nMode equals 1 or 3. If so, invokes DispatchEvent(43, nMode) on the embedded subhandler at this + 0x4C4. For any other mode value, returns immediately without modifying object state or calling any helper.
 * 
 * Edge Cases & Invariants: The first stack parameter is intentionally ignored (replaced by the constant event ID 0x2B on the forwarded call). Because the subhandler is embedded directly at +0x4C4, no null check is performed, though its vtable pointer must be valid whenever nMode is 1 or 3.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) recognizes the matching 8-byte __thiscall frame and converts the virtual call into a sibling tail-call: it adjusts ECX by +0x4C4, overwrites the incoming stack slots in place ([esp+0x8] = nMode, [esp+0x4] = 0x2B), and jumps directly to [edx+0x18] with zero frame setup or callee-saved pushes.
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

    void OnModeEvent(int nUnused, int nMode);
};

void CEventRouter::OnModeEvent(int nUnused, int nMode) {
    (void)nUnused;
    if (nMode == 1 || nMode == 3) {
        CEventSubHandler* pHandler = &m_SubHandler;
        pHandler->DispatchEvent(43, nMode);
    }
}
