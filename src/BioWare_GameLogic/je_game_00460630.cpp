// Function: je_game_00460630
// Address:  0x00460630 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T02:42:06.176Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460630
/*
 * Notes:
 * WaveParams::GetValue is a __thiscall member getter used by VMachine commands to read an ocean wave parameter pair. ECX holds the object pointer; the stack layout is [esp+4] unused leading argument, [esp+8] wave selector (values 2..15), [esp+0xc] nonzero flag selecting the first field of the selected pair. Eleven pairs of 32-bit integers sit at this-relative offsets 0x38/0x3c, 0x50/0x54, 0x68/0x6c, 0x80/0x84, 0x98/0x9c, 0xb0/0xb4, 0x04/0x08, 0x1c/0x20, 0xc8/0xcc, 0xe0/0xe4 and 0xf8/0xfc. Selector values 3, 6, 10 and anything outside 2..15 return 0. MSVC 2003 compiles the selector switch into an unsigned range check (selector-2 <= 13) over a 14-entry jump table; keeping the case statements in the original target block order (2,4,9,11,12,13,5,7,8,14,15) preserves both case block order and jump table layout. Every case is a simple ternary int load with a shared ret 0xc epilogue, so no stack frame or spills are emitted, and the whole function is 73 instructions of pure loads and compares.
 */

struct WaveParams {
    int m_00;
    int m_04;
    int m_08;
    int m_gap0C[4];
    int m_1C;
    int m_20;
    int m_gap24[5];
    int m_38;
    int m_3C;
    int m_gap40[4];
    int m_50;
    int m_54;
    int m_gap58[4];
    int m_68;
    int m_6C;
    int m_gap70[4];
    int m_80;
    int m_84;
    int m_gap88[4];
    int m_98;
    int m_9C;
    int m_gapA0[4];
    int m_B0;
    int m_B4;
    int m_gapB8[4];
    int m_C8;
    int m_CC;
    int m_gapD0[4];
    int m_E0;
    int m_E4;
    int m_gapE8[4];
    int m_F8;
    int m_FC;

    int GetValue(int unused, int wave, int alt);
};

int WaveParams::GetValue(int unused, int wave, int alt) {
    switch (wave) {
    case 2:
        return alt ? m_38 : m_3C;
    case 4:
        return alt ? m_50 : m_54;
    case 9:
        return alt ? m_68 : m_6C;
    case 11:
        return alt ? m_80 : m_84;
    case 12:
        return alt ? m_98 : m_9C;
    case 13:
        return alt ? m_B0 : m_B4;
    case 5:
        return alt ? m_04 : m_08;
    case 7:
        return alt ? m_1C : m_20;
    case 8:
        return alt ? m_C8 : m_CC;
    case 14:
        return alt ? m_E0 : m_E4;
    case 15:
        return alt ? m_F8 : m_FC;
    default:
        return 0;
    }
}
