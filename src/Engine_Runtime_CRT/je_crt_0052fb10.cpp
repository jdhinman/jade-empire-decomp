// Function: je_crt_0052fb10
// Address:  0x0052fb10 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:37.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052fb10
/*
 * Notes:
 * CGuiJournalPanel::SetTabRangeA sets a pair of strided 32-bit integer configuration fields (start and end bounds for the primary tab range) on a journal UI panel. Using the __thiscall convention with two 32-bit stack parameters—nStart at [esp+0x4] and nEnd at [esp+0x8] (cleaned via ret 0x8)—it writes nStart to offset +0x1754 and nEnd to offset +0x175C, leaving the interleaved fields at +0x1758 and +0x1760 untouched.
 * 
 * No clamping, redraw requests, or side effects occur outside these two 32-bit fields.
 * 
 * Under MSVC 7.1 /O2, the two sequential member assignments compile to the exact 5-instruction sequence (mov eax, [esp+4]; mov edx, [esp+8]; mov [ecx+0x1754], eax; mov [ecx+0x175c], edx; ret 0x8) across 23 bytes.
 */

class CGuiJournalPanel {
public:
    unsigned char m_pad0000[0x1754];
    int m_nStartA;
    int m_nStartB;
    int m_nEndA;
    int m_nEndB;

    void SetTabRangeA(int nStart, int nEnd);
};

void CGuiJournalPanel::SetTabRangeA(int nStart, int nEnd) {
    m_nStartA = nStart;
    m_nEndA = nEnd;
}
