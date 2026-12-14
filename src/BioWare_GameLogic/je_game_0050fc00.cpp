// Function: je_game_0050fc00
// Address:  0x0050fc00 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:39.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fc00
/*
 * Notes:
 * CGameEffect::SetIntPairA stores two consecutive 32-bit integer fields in the upper parameter region of a CGameEffect instance. Using the __thiscall convention with two 32-bit stack parameters—nVal0 at [esp+0x4] and nVal1 at [esp+0x8] (cleaned via ret 0x8)—it writes nVal0 into m_nParamA0 at offset +0xCC and nVal1 into m_nParamA1 at offset +0xD0.
 * 
 * No validation, flags updates, or side effects occur outside offsets +0xCC..+0xD3.
 * 
 * Under MSVC 7.1 /O2, the two stores emit the exact 5-instruction sequence (mov eax, [esp+4]; mov edx, [esp+8]; mov [ecx+0xcc], eax; mov [ecx+0xd0], edx; ret 0x8) matching all 23 bytes.
 */

class CGameEffect {
public:
    unsigned char m_pad00[0xcc];
    int m_nParamA0;
    int m_nParamA1;

    void SetIntPairA(int nVal0, int nVal1);
};

void CGameEffect::SetIntPairA(int nVal0, int nVal1) {
    m_nParamA0 = nVal0;
    m_nParamA1 = nVal1;
}
