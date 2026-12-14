// Function: je_game_0050faa0
// Address:  0x0050faa0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:45.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050faa0
/*
 * Notes:
 * CGameEffect::GetExpiryTime reads a game effect's scheduled expiration timestamp (day and millisecond-of-day pair) and writes them to two caller-supplied output pointers. Using the __thiscall convention with two pointer parameters pOutDay ([esp+0x4]) and pOutTime ([esp+0x8]) cleaned via ret 0x8, it reads m_nExpiryDay from offset +0x10 and m_nExpiryTime from offset +0x14 on CGameEffect.
 * 
 * Both output pointers are dereferenced unconditionally without null checks, so callers must provide valid writable 32-bit storage for both values. No state on CGameEffect is modified.
 * 
 * Under MSVC 7.1 /O2, copying m_nExpiryDay to *pOutDay followed by m_nExpiryTime to *pOutTime compiles to the exact 7-instruction sequence reusing eax for both loads and edx/ecx for the two destination pointers across all 21 bytes.
 */

class CGameEffect {
public:
    unsigned char m_pad00[0x10];
    unsigned int m_nExpiryDay;
    unsigned int m_nExpiryTime;

    void GetExpiryTime(unsigned int* pOutDay, unsigned int* pOutTime);
};

void CGameEffect::GetExpiryTime(unsigned int* pOutDay, unsigned int* pOutTime) {
    *pOutDay = m_nExpiryDay;
    *pOutTime = m_nExpiryTime;
}
