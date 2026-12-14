// Function: je_game_00460920
// Address:  0x00460920 (456 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:06:32.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460920
/*
 * Notes:
 * CCreatureStatModifiers::DispatchAddModifier (VA 0x00460920, Aurora_GameLogic.cpp) is a __thiscall (7 stack args, ret 0x1c) jump-table dispatcher that routes a stat/effect modifier addition to one of ten embedded 0x18-byte CStatModifierList subobjects based on modifier type.
 * 
 * Struct Layout (each CStatModifierList is 0x18 bytes):
 * - +0x00: m_aType5 (case 5)
 * - +0x34: m_aType2 (case 2)
 * - +0x4c: m_aType4 (case 4)
 * - +0x64: m_aType9 (case 9)
 * - +0x7c: m_aType11 (case 11)
 * - +0x94: m_aType12 (case 12)
 * - +0xac: m_aType13 (case 13)
 * - +0xc4: m_aType8 (case 8)
 * - +0xdc: m_aType14 (case 14)
 * - +0xf4: m_aType15 (case 15)
 * 
 * Parameters & Return Value:
 * - a1 (esp+0x4): unused in this dispatch layer.
 * - a2 (esp+0x8): forwarded as the first argument to CStatModifierList::AddModifier (VA 0x0045f7b0).
 * - nType (esp+0xc): switch selector in [2..15]; unhandled values (3, 6, 7, 10, or out of range) return 0.
 * - a4..a7 (esp+0x10..+0x1c): forwarded as arguments 2..5 to AddModifier.
 * 
 * Codegen Notes:
 * Ordering the 10 switch cases to match the jump-table body layout (2, 4, 12, 13, 9, 11, 8, 14, 15, 5) produces the exact 14-entry direct jump table at 0x00460ab0 and matches all 136 instructions (stack_delta=0) under MSVC 7.1 (/O2).
 */

struct CStatModifierList {
    unsigned char m_data[0x18];

    int AddModifier(int a1, int a4, int a5, int a6, int a7);
};

class CCreatureStatModifiers {
public:
    CStatModifierList m_aType5;   // +0x00
    unsigned char m_pad18[0x1c];
    CStatModifierList m_aType2;   // +0x34
    CStatModifierList m_aType4;   // +0x4c
    CStatModifierList m_aType9;   // +0x64
    CStatModifierList m_aType11;  // +0x7c
    CStatModifierList m_aType12;  // +0x94
    CStatModifierList m_aType13;  // +0xac
    CStatModifierList m_aType8;   // +0xc4
    CStatModifierList m_aType14;  // +0xdc
    CStatModifierList m_aType15;  // +0xf4

    int DispatchAddModifier(int a1, int a2, int nType, int a4, int a5, int a6, int a7);
};

int CCreatureStatModifiers::DispatchAddModifier(int a1, int a2, int nType, int a4, int a5, int a6, int a7) {
    switch (nType) {
    case 2:
        return m_aType2.AddModifier(a2, a4, a5, a6, a7);
    case 4:
        return m_aType4.AddModifier(a2, a4, a5, a6, a7);
    case 12:
        return m_aType12.AddModifier(a2, a4, a5, a6, a7);
    case 13:
        return m_aType13.AddModifier(a2, a4, a5, a6, a7);
    case 9:
        return m_aType9.AddModifier(a2, a4, a5, a6, a7);
    case 11:
        return m_aType11.AddModifier(a2, a4, a5, a6, a7);
    case 8:
        return m_aType8.AddModifier(a2, a4, a5, a6, a7);
    case 14:
        return m_aType14.AddModifier(a2, a4, a5, a6, a7);
    case 15:
        return m_aType15.AddModifier(a2, a4, a5, a6, a7);
    case 5:
        return m_aType5.AddModifier(a2, a4, a5, a6, a7);
    default:
        return 0;
    }
}
