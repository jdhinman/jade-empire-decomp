// Function: je_crt_0052fb30
// Address:  0x0052fb30 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:38.371Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052fb30
/*
 * Notes:
 * CGuiJournalPanel::SetTabRangeB sets the secondary strided pair of 32-bit integer range fields on a journal UI panel, complementing SetTabRangeA. Using the __thiscall convention with two 32-bit stack parameters—nStart at [esp+0x4] and nEnd at [esp+0x8] (cleaned via ret 0x8)—it stores nStart at offset +0x1758 and nEnd at offset +0x1760, leaving the primary pair at +0x1754 and +0x175C unchanged.
 * 
 * No validation or UI refresh calls are performed.
 * 
 * Under MSVC 7.1 /O2, the two sequential stores compile to the exact 5-instruction sequence (mov eax, [esp+4]; mov edx, [esp+8]; mov [ecx+0x1758], eax; mov [ecx+0x1760], edx; ret 0x8) matching all 23 bytes.
 */

class CGuiJournalPanel {
public:
    unsigned char m_pad0000[0x1754];
    int m_nStartA;
    int m_nStartB;
    int m_nEndA;
    int m_nEndB;

    void SetTabRangeB(int nStart, int nEnd);
};

void CGuiJournalPanel::SetTabRangeB(int nStart, int nEnd) {
    m_nStartB = nStart;
    m_nEndB = nEnd;
}
