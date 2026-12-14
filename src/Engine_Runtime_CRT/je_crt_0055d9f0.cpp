// Function: je_crt_0055d9f0
// Address:  0x0055d9f0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:01:12.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d9f0
/*
 * Notes:
 * CGuiScreenTable::GetScreenById looks up a GUI screen pointer by integer screen ID, returning null for the sentinel invalid screen ID 0x6D (109). Using the __thiscall convention with one 32-bit stack parameter nScreenId at [esp+0x4] (cleaned via ret 0x4), it compares nScreenId against 0x6D and returns 0 immediately if equal.
 * 
 * Otherwise, it loads the screen pointer table m_ppScreens from offset +0x8C and returns m_ppScreens[nScreenId] in eax. No upper or lower bounds checks other than the sentinel 0x6D check are performed.
 * 
 * Under MSVC 7.1 /O2, checking if (nScreenId == 0x6d) return 0; pre-zeroes eax via xor eax, eax before cmp edx, 0x6d; je, producing the exact 7-instruction sequence matching all 23 bytes.
 */

class CGuiScreenTable {
public:
    unsigned char m_pad00[0x8c];
    void** m_ppScreens;

    void* GetScreenById(int nScreenId);
};

void* CGuiScreenTable::GetScreenById(int nScreenId) {
    void* pResult = 0;
    if (nScreenId != 0x6d) {
        pResult = m_ppScreens[nScreenId];
    }
    return pResult;
}
