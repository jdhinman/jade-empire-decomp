// Function: je_crt_00587b50
// Address:  0x00587b50 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:18:23.349Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00587b50
/*
 * Notes:
 * CGuiPanelController::HandleNavigationAction (Engine_Runtime_CRT.cpp) is a UI input/navigation callback that filters incoming action codes and forwards matching directional/cancellation codes to an embedded event-sink subobject.
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): CGuiPanelController instance embedding a polymorphic CGuiPanelEventSink subobject (m_eventSink) at byte offset +0x1248.
 * - nSourceId (int, stack arg [esp+0x4]): unused source control identifier.
 * - nActionCode (int, stack arg [esp+0x8]): action/direction code checked against -1 (0xffffffff) and -3 (0xfffffffd).
 * - m_eventSink vtable slot 6 (+0x18): virtual void DispatchPanelEvent(int nEventId, int nEventParam).
 * 
 * Algorithm and side effects:
 * - Tests whether nActionCode equals -1 or -3; for all other values, returns immediately without modifying state (ret 8).
 * - When nActionCode matches either value, forwards the event to m_eventSink.DispatchPanelEvent(0xD, nActionCode) (event ID 13, passing the original action code as the second parameter). Sibling callbacks in the same panel class forward positive codes (1 and 3) to event ID 0x19 via the same embedded subobject at +0x1248.
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /Oy), because the virtual call is in tail position with identical 2-DWORD __thiscall stack layout, the compiler performs sibling tail-call optimization: it loads the vtable pointer from [ecx+0x1248] into EDX, adjusts ECX by +0x1248, overwrites [esp+0x8] and [esp+0x4] in place with nActionCode and 13, and transfers control via "jmp DWORD PTR [edx+0x18]".
 */

#include "je_common.h"

class CGuiPanelEventSink {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void DispatchPanelEvent(int nEventId, int nEventParam);
};

class CGuiPanelController {
public:
    unsigned char m_pad0[0x1248];
    CGuiPanelEventSink m_eventSink;

    void HandleNavigationAction(int nSourceId, int nActionCode);
};

void CGuiPanelController::HandleNavigationAction(int nSourceId, int nActionCode) {
    if (nActionCode == -1 || nActionCode == -3) {
        m_eventSink.DispatchPanelEvent(13, nActionCode);
    }
}
