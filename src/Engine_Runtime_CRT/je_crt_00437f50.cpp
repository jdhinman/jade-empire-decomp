// Function: je_crt_00437f50
// Address:  0x00437f50 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:44.358Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437f50
/*
 * Notes:
 * CCombatCounters::ResetStats zeroes a contiguous block of six 32-bit integer counter fields inside a combat/character stats structure. Using the __thiscall convention with zero stack parameters (ret), the method writes 0 to offsets +0x60, +0x64, +0x68, +0x6C, +0x70, and +0x74 relative to this in ecx.
 * 
 * The six fields are cleared sequentially with no branches, loops, or side effects outside the 24-byte region [this+0x60 .. this+0x77].
 * 
 * Under MSVC 7.1 /O2, assigning six consecutive 32-bit fields to 0 zeroes eax once via xor eax, eax and emits six compact 3-byte mov DWORD PTR [ecx+disp8], eax stores followed by ret, matching all 8 instructions and 21 bytes exactly.
 */

class CCombatCounters {
public:
    unsigned char m_pad00[0x60];
    int m_nStat0;
    int m_nStat1;
    int m_nStat2;
    int m_nStat3;
    int m_nStat4;
    int m_nStat5;

    void ResetStats();
};

void CCombatCounters::ResetStats() {
    m_nStat0 = 0;
    m_nStat1 = 0;
    m_nStat2 = 0;
    m_nStat3 = 0;
    m_nStat4 = 0;
    m_nStat5 = 0;
}
