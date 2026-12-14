// Function: je_crt_0054a210
// Address:  0x0054a210 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:06.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054a210
/*
 * Notes:
 * Subsystem & Role:
 * UI panel focus/command forwarding handler CPanelCharacter::OnFocusChild in the UI menu subsystem. Clears flag bit 10 (0x400, byte offset +0x49 mask 0x04) in the panel's flags field and tail-calls virtual HandleCommand(0x2E) (vtable +0x18, slot 6) on the embedded child widget at offset +0x4B8.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelCharacter* containing uint32_t m_nFlags at +0x48 and embedded CUIWidget m_childControl at +0x4B8.
 * - nUnused ([esp+0x04]): int parameter slot reused to pass command ID 0x2E via sibling tail call.
 * 
 * Algorithm & Side Effects:
 * 1. Clears bit 0x400 in m_nFlags via and BYTE PTR [ecx+0x49], 0xFB.
 * 2. Loads the vtable of m_childControl (+0x4B8), adjusts ECX to &m_childControl, writes 0x2E to [esp+0x04], and tail-jumps to vtable slot 6.
 * 
 * Compiler Codegen Notes:
 * Matches all 5 instructions of the MSVC 7.1 /O2 byte-narrowed bitmask clear and sibling virtual tail call cleanly.
 */

class CUIWidget {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual void HandleCommand(int nCommandId);
};

class CPanelCharacter {
public:
    unsigned char m_pad00[0x48];
    uint32_t m_nFlags;
    unsigned char m_pad4c[0x46c];
    CUIWidget m_childControl;

    void OnFocusChild(int nUnused);
};

void CPanelCharacter::OnFocusChild(int nUnused) {
    m_nFlags &= ~0x400;
    ((CUIWidget*)&m_childControl)->HandleCommand(0x2e);
}
