// Function: je_game_00448870
// Address:  0x00448870 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:52:51.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448870
/*
 * Notes:
 * Purpose: CGameMenu::sub_00448870 (0x00448870, 139 bytes, BioWare_GameLogic.cpp) initializes and attaches a child UI sub-panel to a parent game menu/screen object, then activates it based on its internal visibility/state flag.
 * 
 * Struct Offsets & Layout:
 * - Parent class (CGameMenu, passed in ECX): offset +0x78 holds CMenuSubPanel* m_pSubPanel.
 * - Child panel class (CMenuSubPanel, sizeof == 0xA30 / 2608 bytes): offset +0x00 holds the vtable pointer (slot 15 at +0x3C is a 1-arg __thiscall virtual state/visibility setter), offset +0x48 holds a 32-bit flags word whose bit 1 ((m_nFlags >> 1) & 1) is forwarded to vtable[15], and offset +0xD0 holds an int32_t active/enabled state field set to 1 prior to the virtual dispatch.
 * 
 * ABI & Codegen Rationale:
 * - Non-static member function uses MSVC __thiscall (this in ECX, 1 stack argument pContext cleaned via ret 0x4).
 * - Compiled with /EHsc, the standard `new CMenuSubPanel(this, pContext)` expression emits an SEH frame (fs:0x0) with state 0 guarding the constructor call (je_crt_005262f0) after operator new(0xA30) (je_crt_006b27aa) so operator delete runs if construction throws; state transitions back to -1 before storing into [esi+0x78] and calling AddSubPanel(m_pSubPanel, 0, 1) (je_ui_0051d6e0).
 * - After AddSubPanel returns, [esi+0x78] is reloaded once into ECX via the inline CMenuSubPanel::Activate() call; MSVC schedules the store to [ecx+0xD0] immediately before the indirect virtual call [edx+0x3C].
 * 
 * Edge Cases & Modding Notes:
 * - If operator new returns NULL, construction is skipped and NULL is stored at this+0x78 and passed to AddSubPanel(NULL, 0, 1); the subsequent dereference of m_pSubPanel assumes allocation succeeded or AddSubPanel did not leave m_pSubPanel NULL. Modders extending CMenuSubPanel must preserve sizeof == 0xA30, vtable slot 15 at +0x3C, flags at +0x48, and the state field at +0xD0.
 */

#include "je_common.h"

class CGameMenu;

class CMenuSubPanel {
public:
    CMenuSubPanel(CGameMenu* pParent, void* pContext);

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void SetVisibleState(int32_t bState);

    void Activate() {
        m_nFieldD0 = 1;
        SetVisibleState((m_nFlags >> 1) & 1);
    }

    uint8_t m_pad04[0x44];
    uint32_t m_nFlags;
    uint8_t m_pad4C[0x84];
    int32_t m_nFieldD0;
    uint8_t m_padD4[0x95C];
};

class CGameMenu {
public:
    uint8_t m_pad00[0x78];
    CMenuSubPanel* m_pSubPanel;

    void AddSubPanel(CMenuSubPanel* pPanel, int32_t nArg2, int32_t nArg3);
    void sub_00448870(void* pContext);
};

void CGameMenu::sub_00448870(void* pContext) {
    m_pSubPanel = new CMenuSubPanel(this, pContext);
    AddSubPanel(m_pSubPanel, 0, 1);
    m_pSubPanel->Activate();
}
