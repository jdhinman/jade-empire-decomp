// Function: je_crt_0051eb40
// Address:  0x0051eb40 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:30:34.471Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051eb40
/*
 * Notes:
 * Role & Subsystem:
 * Polymorphic GUI panel/control state forwarding helper (CGuiPanelRenderer::DispatchDrawState) in the BioWare Aurora GUI rendering subsystem (Engine_Runtime_CRT.cpp). Unpacks two embedded sub-object addresses from a caller-supplied CGuiControlState structure and forwards them alongside a mode parameter to virtual slot 28 (vtable offset +0x70).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the polymorphic CGuiPanelRenderer instance (vtable at [ECX], target virtual method DrawControlState at vtable offset +0x70).
 * - nMode ([esp+0x4]): Integer mode/flag value forwarded as the first argument to DrawControlState.
 * - pState ([esp+0x8]): Pointer to a CGuiControlState structure containing two embedded sub-blocks:
 *   - Offset +0xf0 (m_nPrimaryBlock): Passed by address as the third argument.
 *   - Offset +0x1b8 (m_nSecondaryBlock): Passed by address as the second argument.
 * 
 * Algorithm & Side Effects:
 * Loads pState and the vtable pointer of this, computes the addresses (pState + 0xf0) and (pState + 0x1b8), pushes arguments right-to-left (pPrimary, pSecondary, nMode), and invokes virtual method [vtable + 0x70] on this. All state mutations occur inside the overridden virtual method.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) saves ESI, uses lea esi,[eax+0xf0] for the third argument and add eax,0x1b8 for the second argument, reloads nMode from [esp+0x10] (adjusted for push esi and two argument pushes), performs the indirect virtual call call DWORD PTR [edx+0x70], restores ESI, and returns via ret 0x8.
 */

struct CGuiControlState {
    unsigned char m_pad00[0xf0];
    unsigned int m_nPrimaryBlock;
    unsigned char m_padF4[0xc4];
    unsigned int m_nSecondaryBlock;
};

class CGuiPanelRenderer {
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
    virtual void DrawControlState(int nMode, void* pSecondary, void* pPrimary);

    void DispatchDrawState(int nMode, CGuiControlState* pState);
};

void CGuiPanelRenderer::DispatchDrawState(int nMode, CGuiControlState* pState) {
    DrawControlState(nMode, &pState->m_nSecondaryBlock, &pState->m_nPrimaryBlock);
}
