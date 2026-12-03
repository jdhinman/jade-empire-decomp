// Function: je_game_0047a350
// Address:  0x0047a350 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:56.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a350
/*
 * Notes:
 * Purpose: CGameScreen::sub_0047a350 (BioWare_GameLogic.cpp, 139 bytes) dynamically instantiates a 0xe70-byte UI sub-panel object (CGameSubPanel), binds it to the owning screen, registers it with the UI hierarchy via je_ui_0051d6e0(panel, 1, 1), marks it active, and synchronizes its state through a virtual callback.
 * 
 * Struct offsets: On CGameScreen (this in ecx/esi), offset +0x74 holds CGameSubPanel* m_pSubPanel. On CGameSubPanel (sizeof == 0xe70), offset +0x00 is the vtable pointer (with SetPanelState at vtable offset +0x3c, slot index 15), offset +0x48 is a 32-bit flags bitfield whose bit 1 ((m_flags >> 1) & 1) supplies the argument to SetPanelState, and offset +0xd0 is a 32-bit active/enabled flag written to 1.
 * 
 * ABI and codegen rationale: Compiled as a __thiscall member function with one 32-bit stack parameter (ret 0x4) under MSVC .NET 2003 (/O2 /EHsc). The fs:0x0 SEH frame is emitted automatically for operator new(0xe70) (je_crt_006b27aa) guarding the potentially-throwing constructor (je_crt_005817b0), transitioning EH state from 0 to -1 once construction finishes so operator delete unwinds on exception. Calling an inline CGameSubPanel::Activate() ensures [esi+0x74] is reloaded only once after RegisterSubPanel and allows MSVC to allocate eax/edx for m_flags/vtable while scheduling mov [ecx+0xd0], 1 directly before call [edx+0x3c].
 * 
 * Edge cases: If operator new returns NULL, the constructor call is bypassed and NULL is written to [esi+0x74] and passed to RegisterSubPanel; however, the subsequent Activate() call dereferences [esi+0x74] unconditionally, assuming non-null allocation or initialization by RegisterSubPanel. Modders hooking sub-panel creation should intercept je_crt_005817b0 or override vtable slot 15 (+0x3c) rather than patching the inline activation block.
 */

#include "je_common.h"

class CGameScreen;

class CGameSubPanel {
public:
    CGameSubPanel(CGameScreen* pParent, int32_t param);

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
    virtual void SetPanelState(int32_t state);

    void Activate() {
        m_activeFlag = 1;
        SetPanelState((m_flags >> 1) & 1);
    }

    uint8_t m_pad04[0x44];
    uint32_t m_flags;
    uint8_t m_pad4C[0x84];
    int32_t m_activeFlag;
    uint8_t m_padD4[0xd9c];
};

class CGameScreen {
public:
    uint8_t m_pad00[0x74];
    CGameSubPanel* m_pSubPanel;

    void RegisterSubPanel(CGameSubPanel* pPanel, int32_t flagA, int32_t flagB);
    void sub_0047a350(int32_t param);
};

void CGameScreen::sub_0047a350(int32_t param) {
    m_pSubPanel = new CGameSubPanel(this, param);
    RegisterSubPanel(m_pSubPanel, 1, 1);
    m_pSubPanel->Activate();
}
