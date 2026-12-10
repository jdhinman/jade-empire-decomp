// Function: je_crt_004fff40
// Address:  0x004fff40 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:38:06.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fff40
/*
 * Notes:
 * Subsystem: Engine Runtime / Indexed 4-Channel Property Setter (Engine_Runtime_CRT.cpp).
 * Role: CRuntimeChannelState::SetChannelValue(int nChannelIndex, int nValue) sets one of four contiguous 32-bit channel/slot property fields (at offsets +0x58, +0x5c, +0x60, and +0x64) selected by an integer index in [0..3].
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CRuntimeChannelState* object.
 * - +0x58: int m_nChannel0 (selected by nChannelIndex == 0).
 * - +0x5c: int m_nChannel1 (selected by nChannelIndex == 1).
 * - +0x60: int m_nChannel2 (selected by nChannelIndex == 2).
 * - +0x64: int m_nChannel3 (selected by nChannelIndex == 3).
 * - nChannelIndex (int): channel selector [0..3].
 * - nValue (int): 32-bit value to store into the selected channel field.
 * 
 * Algorithm & Side Effects:
 * 1. Switches on nChannelIndex across cases 0, 1, 2, and 3.
 * 2. For each valid case, writes nValue into the corresponding member field (+0x58, +0x5c, +0x60, or +0x64) and returns 1.
 * 3. For any index outside 0..3 (negative or > 3), leaves all fields unchanged and returns 0.
 * 
 * Edge Cases & Modding Notes:
 * - Safely bounds-checked via unsigned range check (`cmp eax, 3; ja default`) so negative indices also fall through to return 0.
 * - Compiler codegen: MSVC 7.1 lowers the 4-case dense switch with per-case `return 1` into a 4-entry direct jump table (`jmp DWORD PTR [eax*4 + table]`) with alternating EAX/EDX loads and inline `mov eax, 1; ret 8` epilogues, matching all 22 instructions verbatim.
 */

class CRuntimeChannelState {
public:
    unsigned char m_pad00[0x58];
    int m_nChannel0;
    int m_nChannel1;
    int m_nChannel2;
    int m_nChannel3;

    int SetChannelValue(int nChannelIndex, int nValue);
};

int CRuntimeChannelState::SetChannelValue(int nChannelIndex, int nValue) {
    switch (nChannelIndex) {
    case 0:
        m_nChannel0 = nValue;
        return 1;
    case 1:
        m_nChannel1 = nValue;
        return 1;
    case 2:
        m_nChannel2 = nValue;
        return 1;
    case 3:
        m_nChannel3 = nValue;
        return 1;
    default:
        return 0;
    }
}
