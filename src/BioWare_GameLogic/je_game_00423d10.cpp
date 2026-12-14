// Function: je_game_00423d10
// Address:  0x00423d10 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:43.444Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423d10
/*
 * Notes:
 * Subsystem & Role:
 * Interactive object/UI node setter CUIInteractiveNode::SetTagValue in BioWare_GameLogic.cpp. Stores the new integer tag value at offset +0xD0 and immediately tail-calls virtual OnStateChanged (vtable +0x3C, slot 15) with bit 1 of the flags bitfield at offset +0x48.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIInteractiveNode* containing:
 *   - +0x00: vtable pointer with virtual void OnStateChanged(int) at +0x3C (slot 15).
 *   - +0x48: packed unsigned int bitfield (bit 1 = m_bActive, extracted via shr 1; and 1).
 *   - +0xD0: int m_nTagValue updated from nValue.
 * - nValue ([esp+0x04]): int value written to m_nTagValue.
 * 
 * Algorithm & Side Effects:
 * 1. Writes nValue into m_nTagValue (+0xD0).
 * 2. Extracts m_bActive ((flags >> 1) & 1), overwrites the incoming stack slot [esp+0x04] with it, and tail-jumps directly to vtable slot 15 (jmp DWORD PTR [edx+0x3C]).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 applies sibling tail-call optimization on the virtual method call by reusing the 4-byte stack argument slot, matching all 8 instructions identically.
 */

class CUIInteractiveNode {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual void OnStateChanged(int bActive);

    unsigned char m_pad04[0x44];
    unsigned int m_bBit0 : 1;
    unsigned int m_bActive : 1;
    unsigned char m_pad4c[0x84];
    int m_nTagValue;

    void SetTagValue(int nValue);
};

void CUIInteractiveNode::SetTagValue(int nValue) {
    m_nTagValue = nValue;
    OnStateChanged(m_bActive);
}
