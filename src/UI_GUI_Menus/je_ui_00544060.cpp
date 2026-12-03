// Function: je_ui_00544060
// Address:  0x00544060 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:21:03.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00544060
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall GUI menu event handler (VA 0x00544060, 132 bytes, 2 stack arguments, callee cleanup ret 0x8), called by je_ui_005440f0. Purpose: handles a menu interaction event for a passed GuiControl pointer ([esp+0x4]) and event identifier/tag ([esp+0x8]). Guard checks: first verifies eventType matches either (const void*)1 or the relocated global sentinel address (&g_nAltEventTag), returning early otherwise; next invokes control vtable slot +0x5c (24th virtual method, returning a 32-bit int tested via test eax, eax) and returns early if non-zero (disabled/blocked state). Main path: dereferences this->m_pContainer at offset +0x28, calls its vtable slot +0x00 with argument 1 to obtain a MenuPanel pointer, and calls je_ui_0051bf00() on that returned object. It then loads the global EngineApp pointer and its MenuSubsystem pointer at offset +0xb4, calling je_crt_005613a0 twice with immediate arguments 0x6b (107) and 0x7 (7). Finally, it checks MenuSubsystem::m_nActiveState at offset +0x88; if zero, it invokes TriggerAction(0xd, 0) on the same MenuSubsystem pointer. ABI and codegen notes: MSVC 2003 /O2 schedules push esi and mov esi, ecx between cmp eax, 0x1 and je (flags preserved), reloads g_pEngineApp across calls into eax/ecx/edx due to aliasing across external calls, and applies sibling tail-call optimization on TriggerAction(0xd, 0) because both functions return void with 8-byte __thiscall stack cleanup (pop esi; mov [esp+8], 0; mov [esp+4], 0xd; jmp). Edge cases: null control, null container (+0x28), or null MenuSubsystem (+0xb4) are not checked and are assumed valid by callers.
 */

#include "je_common.h"

struct GuiControl {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual int32_t IsDisabled();
};

struct MenuPanel {
    void ResetState();
};

struct MenuContainer {
    virtual MenuPanel *GetPanel(int32_t index);
};

struct MenuSubsystem {
    uint8_t m_pad00[0x88];
    int32_t m_nActiveState;

    void PostEvent(int32_t eventId);
    void TriggerAction(int32_t actionId, int32_t param);
};

struct EngineApp {
    uint8_t m_pad00[0xb4];
    MenuSubsystem *m_pMenuSubsystem;
};

extern EngineApp *g_pEngineApp;
extern uint32_t g_nAltEventTag;

struct GuiMenuHandler {
    uint8_t m_pad00[0x28];
    MenuContainer *m_pContainer;

    void sub_00544060(GuiControl *control, const void *eventType);
};

void GuiMenuHandler::sub_00544060(GuiControl *control, const void *eventType) {
    if (eventType != (const void *)1 && eventType != &g_nAltEventTag) {
        return;
    }
    if (control->IsDisabled() != 0) {
        return;
    }
    m_pContainer->GetPanel(1)->ResetState();
    g_pEngineApp->m_pMenuSubsystem->PostEvent(0x6b);
    g_pEngineApp->m_pMenuSubsystem->PostEvent(0x7);
    if (g_pEngineApp->m_pMenuSubsystem->m_nActiveState == 0) {
        g_pEngineApp->m_pMenuSubsystem->TriggerAction(0xd, 0);
    }
}
