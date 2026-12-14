// Function: je_game_0050fc40
// Address:  0x0050fc40 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:40.537Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fc40
/*
 * Notes:
 * CGameEffect::SetIntPairB stores two consecutive 32-bit integer fields at the tail of a CGameEffect instance. Using the __thiscall convention with two 32-bit stack parameters—nVal0 at [esp+0x4] and nVal1 at [esp+0x8] (cleaned via ret 0x8)—it writes nVal0 into m_nParamB0 at offset +0xE4 and nVal1 into m_nParamB1 at offset +0xE8.
 * 
 * No bounds checks or secondary state updates are performed.
 * 
 * Under MSVC 7.1 /O2, the two stores emit the exact 5-instruction sequence (mov eax, [esp+4]; mov edx, [esp+8]; mov [ecx+0xe4], eax; mov [ecx+0xe8], edx; ret 0x8) matching all 23 bytes.
 */

class CGameEffect {
public:
    unsigned char m_pad00[0xe4];
    int m_nParamB0;
    int m_nParamB1;

    void SetIntPairB(int nVal0, int nVal1);
};

void CGameEffect::SetIntPairB(int nVal0, int nVal1) {
    m_nParamB0 = nVal0;
    m_nParamB1 = nVal1;
}
