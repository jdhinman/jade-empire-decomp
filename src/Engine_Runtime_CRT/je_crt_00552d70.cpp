// Function: je_crt_00552d70
// Address:  0x00552d70 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:07.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552d70
/*
 * Notes:
 * Subsystem & Role:
 * UI panel focus/command forwarding handler CPanelInventory::OnFocusChild in the UI menu subsystem. Clears flag bit 10 (0x400, byte offset +0x49 mask 0x04) in the panel's flags field and tail-calls virtual HandleCommand(0x2E) (vtable +0x18, slot 6) on the embedded child widget at offset +0x35A8.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelInventory* containing uint32_t m_nFlags at +0x48 and embedded CUIWidget m_childControl at +0x35A8.
 * - nUnused ([esp+0x04]): int parameter slot overwritten with 0x2E for tail-call forwarding.
 * 
 * Algorithm & Side Effects:
 * 1. Clears bit 0x400 in m_nFlags via and BYTE PTR [ecx+0x49], 0xFB.
 * 2. Adjusts ECX to &m_childControl (+0x35A8), sets [esp+0x04] = 0x2E, and tail-jumps directly to vtable slot 6.
 * 
 * Compiler Codegen Notes:
 * Matches all 5 instructions of the MSVC 7.1 /O2 byte-narrowed flag clear and virtual sibling tail call with zero stack delta.
 */

class CUIWidget {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual void HandleCommand(int nCommandId);
};

class CPanelInventory {
public:
    unsigned char m_pad00[0x48];
    uint32_t m_nFlags;
    unsigned char m_pad4c[0x355c];
    CUIWidget m_childControl;

    void OnFocusChild(int nUnused);
};

void CPanelInventory::OnFocusChild(int nUnused) {
    m_nFlags &= ~0x400;
    ((CUIWidget*)&m_childControl)->HandleCommand(0x2e);
}
