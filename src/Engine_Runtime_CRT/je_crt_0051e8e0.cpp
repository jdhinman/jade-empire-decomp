// Function: je_crt_0051e8e0
// Address:  0x0051e8e0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:41.460Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e8e0
/*
 * Notes:
 * Subsystem & Role:
 * UI button input filter CUIButton::HandleInput. Blocks input handling (returning 0) when global disabled-input override g_bAllowDisabledButtonInput (0x0075B568) is zero and the button's disabled flag bit (bit 2, mask 0x04 at offset +0x38) is set; otherwise tail-calls CUIControl::HandleInput (0x0051B770).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIButton* with uint32_t m_nFlags at +0x38 (bit 0x04 = disabled).
 * - g_bAllowDisabledButtonInput (0x0075B568): global int override flag.
 * - nEvent, nParam: 8 bytes of input arguments forwarded via sibling tail call or cleaned via ret 0x8.
 * 
 * Algorithm & Side Effects:
 * 1. Tests g_bAllowDisabledButtonInput == 0 and (m_nFlags & 0x04) != 0.
 * 2. If both hold, returns 0 immediately (xor eax, eax; ret 0x8).
 * 3. Otherwise jumps directly to CUIControl::HandleInput via tail-call optimization.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits test BYTE PTR [ecx+0x38], 0x4 and sibling tail call jmp 0x0051B770, matching all 7 instructions identically.
 */

extern int g_bAllowDisabledButtonInput;

class CUIControl {
public:
    int HandleInput(int nEvent, int nParam);
};

class CUIButton : public CUIControl {
public:
    unsigned char m_pad00[0x38];
    uint32_t m_nFlags;

    int HandleInput(int nEvent, int nParam);
};

int CUIButton::HandleInput(int nEvent, int nParam) {
    if (g_bAllowDisabledButtonInput == 0 && (m_nFlags & 4)) {
        return 0;
    }
    return CUIControl::HandleInput(nEvent, nParam);
}
