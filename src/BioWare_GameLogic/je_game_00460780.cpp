// Function: je_game_00460780
// Address:  0x00460780 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:33:42.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460780
/*
 * Notes:
 * CActorStatAccumulator::GetCombinedStat queries the combined base-plus-bonus integer total for one of eleven tracked actor stat channels in Jade Empire's gameplay rules/stats subsystem. It takes two 32-bit integer stack arguments (nCategory and nStatId, ret 0x8) and dispatches on nStatId using a 14-entry direct jump table spanning values 2 through 15.
 * 
 * Each tracked stat channel is stored as a 0x18-byte SStatChannel record containing m_nBase (+0x0) and m_nBonus (+0x4). The switch maps nStatId cases as follows: case 2 -> +0x38/+0x3c, case 4 -> +0x50/+0x54, case 9 -> +0x68/+0x6c, case 11 -> +0x80/+0x84, case 12 -> +0x98/+0x9c, case 13 -> +0xb0/+0xb4, case 5 -> +0x04/+0x08, case 7 -> +0x1c/+0x20, case 8 -> +0xc8/+0xcc, case 14 -> +0xe0/+0xe4, and case 15 -> +0xf8/+0xfc. Cases 3, 6, 10, and any out-of-range value fall into the default case and return 0.
 * 
 * Under MSVC 7.1 (/O2), subtracting 2 (add eax, 0xfffffffe) and unsigned-comparing against 0xd produces a dense 14-entry jump table immediately following the function body, and ordering the switch cases in the exact source order with m_nBonus + m_nBase matches every mov/add/ret block across all 40 instructions identically.
 */

struct SStatChannel {
    int m_nBase;
    int m_nBonus;
    unsigned char m_pad08[0x10];
};

class CActorStatAccumulator {
public:
    unsigned char m_pad00[0x4];
    SStatChannel m_Ch5;
    SStatChannel m_Ch7;
    unsigned char m_pad34[0x4];
    SStatChannel m_Ch2;
    SStatChannel m_Ch4;
    SStatChannel m_Ch9;
    SStatChannel m_Ch11;
    SStatChannel m_Ch12;
    SStatChannel m_Ch13;
    SStatChannel m_Ch8;
    SStatChannel m_Ch14;
    SStatChannel m_Ch15;

    int GetCombinedStat(int nCategory, int nStatId);
};

int CActorStatAccumulator::GetCombinedStat(int nCategory, int nStatId) {
    switch (nStatId) {
    case 2:
        return m_Ch2.m_nBonus + m_Ch2.m_nBase;
    case 4:
        return m_Ch4.m_nBonus + m_Ch4.m_nBase;
    case 9:
        return m_Ch9.m_nBonus + m_Ch9.m_nBase;
    case 11:
        return m_Ch11.m_nBonus + m_Ch11.m_nBase;
    case 12:
        return m_Ch12.m_nBonus + m_Ch12.m_nBase;
    case 13:
        return m_Ch13.m_nBonus + m_Ch13.m_nBase;
    case 5:
        return m_Ch5.m_nBonus + m_Ch5.m_nBase;
    case 7:
        return m_Ch7.m_nBonus + m_Ch7.m_nBase;
    case 8:
        return m_Ch8.m_nBonus + m_Ch8.m_nBase;
    case 14:
        return m_Ch14.m_nBonus + m_Ch14.m_nBase;
    case 15:
        return m_Ch15.m_nBonus + m_Ch15.m_nBase;
    default:
        return 0;
    }
}
