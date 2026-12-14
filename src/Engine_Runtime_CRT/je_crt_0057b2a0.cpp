// Function: je_crt_0057b2a0
// Address:  0x0057b2a0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:09:09.222Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b2a0
/*
 * Notes:
 * Subsystem & Role:
 * CExoEventHost::NotifyEventType13() is an event-forwarding callback in Engine_Runtime_CRT.cpp (paired with sibling NotifyEventType46 at 0x0057b2d0). When invoked with a non-null payload pointer, it dispatches event ID 0x0d (13) through an embedded polymorphic dispatcher subobject at offset +0xc74.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 2 stack arguments nUnused at [esp+0x4] and void* pPayload at [esp+0x8], callee cleans 8 bytes via ret 0x8, void return).
 * - CExoEventHost layout:
 *   - +0xc74: embedded polymorphic subobject CExoEventDispatcher m_Dispatcher (vftable pointer at [this+0xc74]).
 * - CExoEventDispatcher vtable: slot 6 (byte offset +0x18) is DispatchEvent(int nEventId, void* pPayload), a 2-argument __thiscall virtual method.
 * 
 * Algorithm & Side Effects:
 * Checks whether pPayload is non-null. If null, returns immediately without side effects. Otherwise invokes this->m_Dispatcher.DispatchEvent(0x0d, pPayload).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) checks pPayload via test eax, eax; je ret 0x8, loads the embedded subobject's vtable from [ecx+0xc74] into EDX, adjusts ECX by +0xc74, overwrites the incoming two stack argument slots [esp+0x8] and [esp+0x4] with pPayload and 0x0d, and converts the trailing virtual call into a sibling tail jump (jmp dword ptr [edx+0x18]).
 */

class CExoEventDispatcher {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void DispatchEvent(int nEventId, void* pPayload);
};

class CExoEventHost {
public:
    void NotifyEventType13(int nUnused, void* pPayload);

    unsigned char m_pad00[0xc74];
    CExoEventDispatcher m_Dispatcher;
};

void CExoEventHost::NotifyEventType13(int nUnused, void* pPayload) {
    if (pPayload != 0) {
        m_Dispatcher.DispatchEvent(0x0d, pPayload);
    }
}
