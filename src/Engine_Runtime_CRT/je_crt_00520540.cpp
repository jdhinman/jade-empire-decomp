// Function: je_crt_00520540
// Address:  0x00520540 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:35.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520540
/*
 * Notes:
 * CGuiControl::SetPadding updates two adjacent 32-bit integer padding or spacing fields on a GUI control in swapped parameter order. Using the __thiscall convention with two 32-bit stack arguments—nPadA at [esp+0x4] and nPadB at [esp+0x8] (cleaned via ret 0x8)—the method stores nPadB into m_nPadB at offset +0x218 and nPadA into m_nPadA at offset +0x21C.
 * 
 * No validation, layout recalculation, or virtual callbacks are triggered by this setter.
 * 
 * Under MSVC 7.1 /O2, assigning m_nPadB = nPadB before m_nPadA = nPadA loads [esp+0x8] into eax and [esp+0x4] into edx, then writes [ecx+0x218] and [ecx+0x21c] before ret 0x8, matching all 5 instructions and 23 bytes.
 */

class CGuiControl {
public:
    unsigned char m_pad000[0x218];
    int m_nPadB;
    int m_nPadA;

    void SetPadding(int nPadA, int nPadB);
};

void CGuiControl::SetPadding(int nPadA, int nPadB) {
    m_nPadB = nPadB;
    m_nPadA = nPadA;
}
