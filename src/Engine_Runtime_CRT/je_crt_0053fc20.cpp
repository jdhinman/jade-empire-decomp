// Function: je_crt_0053fc20
// Address:  0x0053fc20 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:04.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053fc20
/*
 * Notes:
 * Subsystem & Role:
 * UI panel focus/command forwarding handler CPanelJournal::OnFocusChild in the UI menu subsystem. Clears flag bit 10 (0x400, byte offset +0x49 mask 0x04) in the panel's flags field and tail-calls virtual HandleCommand(0x2E) (vtable +0x18, slot 6) on the embedded child widget at offset +0x23B4.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelJournal* containing uint32_t m_nFlags at +0x48 and embedded CUIWidget m_childControl at +0x23B4.
 * - nUnused ([esp+0x04]): int parameter whose stack slot is overwritten with command constant 0x2E (46) for sibling tail-call dispatch.
 * 
 * Algorithm & Side Effects:
 * 1. Clears bit 0x400 in m_nFlags via and BYTE PTR [ecx+0x49], 0xFB.
 * 2. Loads the vtable pointer of m_childControl (+0x23B4), advances ECX to &m_childControl, replaces [esp+0x04] with 0x2E, and tail-jumps to vtable slot 6.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 narrows m_nFlags &= ~0x400 to a byte-level and at +0x49 and applies sibling virtual tail-call optimization across all 5 instructions.
 */

class CUIWidget {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual void HandleCommand(int nCommandId);
};

class CPanelJournal {
public:
    unsigned char m_pad00[0x48];
    uint32_t m_nFlags;
    unsigned char m_pad4c[0x2368];
    CUIWidget m_childControl;

    void OnFocusChild(int nUnused);
};

void CPanelJournal::OnFocusChild(int nUnused) {
    m_nFlags &= ~0x400;
    ((CUIWidget*)&m_childControl)->HandleCommand(0x2e);
}
