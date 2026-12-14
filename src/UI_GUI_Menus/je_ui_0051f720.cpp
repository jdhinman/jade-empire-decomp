// Function: je_ui_0051f720
// Address:  0x0051f720 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:30:55.984Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f720
/*
 * Notes:
 * Role & Subsystem:
 * Polymorphic GUI menu/widget state forwarding helper (CGuiMenuRenderer::DispatchUpdateState) in the BioWare Aurora GUI menu subsystem (UI_GUI_Menus.cpp). Sibling to CGuiPanelRenderer::DispatchDrawState (0x51eb40), unpacking two embedded sub-object addresses from a caller-supplied CGuiWidgetState structure and forwarding them alongside a mode parameter to virtual slot 29 (vtable offset +0x74).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the polymorphic CGuiMenuRenderer instance (vtable at [ECX], target virtual method UpdateWidgetState at vtable offset +0x74).
 * - nMode ([esp+0x4]): Integer mode/flag value forwarded as the first argument to UpdateWidgetState.
 * - pState ([esp+0x8]): Pointer to a CGuiWidgetState structure containing two embedded sub-blocks:
 *   - Offset +0xfc (m_nPrimaryBlock): Passed by address as the second argument.
 *   - Offset +0x1c0 (m_nSecondaryBlock): Passed by address as the third argument.
 * 
 * Algorithm & Side Effects:
 * Loads pState and the vtable pointer of this, computes the addresses (pState + 0x1c0) and (pState + 0xfc), pushes arguments right-to-left (pSecondary, pPrimary, nMode), and invokes virtual method [vtable + 0x74] on this. All state mutations occur inside the overridden virtual method.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) saves ESI, uses lea esi,[eax+0x1c0] for the third argument and add eax,0xfc for the second argument, reloads nMode from [esp+0x10] (adjusted for push esi and two argument pushes), performs the indirect virtual call call DWORD PTR [edx+0x74], restores ESI, and returns via ret 0x8.
 */

struct CGuiWidgetState {
    unsigned char m_pad00[0xfc];
    unsigned int m_nPrimaryBlock;
    unsigned char m_pad100[0xc0];
    unsigned int m_nSecondaryBlock;
};

class CGuiMenuRenderer {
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
    virtual void UpdateWidgetState(int nMode, void* pPrimary, void* pSecondary);

    void DispatchUpdateState(int nMode, CGuiWidgetState* pState);
};

void CGuiMenuRenderer::DispatchUpdateState(int nMode, CGuiWidgetState* pState) {
    UpdateWidgetState(nMode, &pState->m_nPrimaryBlock, &pState->m_nSecondaryBlock);
}
