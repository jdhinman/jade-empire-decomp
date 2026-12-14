// Function: je_game_006893a0
// Address:  0x006893a0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:41.831Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006893a0
/*
 * Notes:
 * Event dispatch helper in `BioWare_GameLogic.cpp` (`CSWGameEventSender::DispatchType3Event`) that forwards a global event parameter (`g_nActiveEventParam`) with constant event type `3` to the receiver object at offset +0x188 via virtual vtable slot 35 (+0x8c).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, takes no stack arguments, returns `void` (`ret`).
 * 
 * Algorithm and side effects:
 * 1. Checks whether `this->m_pReceiver` at `[ecx+0x188]` is null (`cmp dword ptr [ecx+0x188], 0; je done`).
 * 2. When non-null, loads `m_pReceiver` into ECX, loads `g_nActiveEventParam` into EDX, and loads the receiver's vtable pointer `[ecx]` into EAX.
 * 3. Pushes `3` and `edx` (`g_nActiveEventParam`) right-to-left and invokes virtual `NotifyEvent(g_nActiveEventParam, 3)` at vtable offset +0x8c (slot 35, callee cleans 8 bytes).
 * 4. Returns to caller.
 * 
 * Edge cases and codegen notes:
 * - Safely no-ops when `m_pReceiver` is null.
 * - Exact 33-byte, 9-instruction MSVC 7.1 `/O2` match (`stack_delta=0`).
 */

extern int g_nActiveEventParam;

class CSWEventReceiver {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void NotifyEvent(int nEventParam, int nEventType);
};

class CSWGameEventSender {
public:
    unsigned char m_pad00[0x188];
    CSWEventReceiver* m_pReceiver;

    void DispatchType3Event();
};

void CSWGameEventSender::DispatchType3Event() {
    if (m_pReceiver != 0) {
        m_pReceiver->NotifyEvent(g_nActiveEventParam, 3);
    }
}
