// Function: je_game_004b7c50
// Address:  0x004b7c50 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:23:55.239Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7c50
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall combat/damage scaling method (VA 0x004B7C50, 133 bytes, 41 instructions, 1 stack arg with ret 0x4). First, it calls virtual slot +0x13C (index 79) on this to fetch a stats block and multiplies the incoming signed 32-bit amount by the float multiplier at [stats+0x2C], truncating toward zero into a 32-bit integer local. Second, it calls virtual slot +0x28 (index 10, returning an int32_t tested via test eax, eax) and checks whether the predicate is non-zero and the initial scaled value is strictly positive (scaled > 0). If both hold, it dereferences the global game application pointer (g_pGameApp -> +0xB8 -> DifficultyRules), reads the 32-bit difficulty/mode index at [rules+0xB0], multiplies the scaled value by the float table entry at [rules + idx*4 + 0x40], truncates to int32_t, and clamps any result <= 1 up to 1. ABI/codegen notes: performing the multiplications in single-precision float causes MSVC .NET 2003 (/O2) to emit inline x87 truncation sequences (fnstcw / movzx / or ah, 0xc / fldcw / fistp / fldcw) rather than calling __ftol2, reusing the dead parameter stack slot for the saved FPU control word and a single push ecx slot for the local integer. Edge cases: when the +0x28 predicate is false or the first scaled value is <= 0, the difficulty multiplier and floor-of-1 clamp are bypassed so zero and negative values pass through unchanged; once entered, positive inputs that scale down below 2 always return at least 1.
 */

#include "je_common.h"

struct CombatStats {
    uint8_t m_pad00[0x2c];
    float m_fScale;
};

struct DifficultyRules {
    uint8_t m_pad00[0x40];
    float m_fDifficultyMultipliers[28];
    int32_t m_nDifficulty;
};

struct GameApp {
    uint8_t m_pad00[0xb8];
    DifficultyRules *m_pRules;
};

extern GameApp *g_pGameApp;

struct CombatEntity {
    virtual void vfn_00();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual void vfn_04();
    virtual void vfn_05();
    virtual void vfn_06();
    virtual void vfn_07();
    virtual void vfn_08();
    virtual void vfn_09();
    virtual int32_t IsPlayerControlled();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_30();
    virtual void vfn_31();
    virtual void vfn_32();
    virtual void vfn_33();
    virtual void vfn_34();
    virtual void vfn_35();
    virtual void vfn_36();
    virtual void vfn_37();
    virtual void vfn_38();
    virtual void vfn_39();
    virtual void vfn_40();
    virtual void vfn_41();
    virtual void vfn_42();
    virtual void vfn_43();
    virtual void vfn_44();
    virtual void vfn_45();
    virtual void vfn_46();
    virtual void vfn_47();
    virtual void vfn_48();
    virtual void vfn_49();
    virtual void vfn_50();
    virtual void vfn_51();
    virtual void vfn_52();
    virtual void vfn_53();
    virtual void vfn_54();
    virtual void vfn_55();
    virtual void vfn_56();
    virtual void vfn_57();
    virtual void vfn_58();
    virtual void vfn_59();
    virtual void vfn_60();
    virtual void vfn_61();
    virtual void vfn_62();
    virtual void vfn_63();
    virtual void vfn_64();
    virtual void vfn_65();
    virtual void vfn_66();
    virtual void vfn_67();
    virtual void vfn_68();
    virtual void vfn_69();
    virtual void vfn_70();
    virtual void vfn_71();
    virtual void vfn_72();
    virtual void vfn_73();
    virtual void vfn_74();
    virtual void vfn_75();
    virtual void vfn_76();
    virtual void vfn_77();
    virtual void vfn_78();
    virtual CombatStats *GetCombatStats();

    int32_t sub_004b7c50(int32_t amount);
};

int32_t CombatEntity::sub_004b7c50(int32_t amount) {
    int32_t scaled = (int32_t)((float)amount * GetCombatStats()->m_fScale);
    if (IsPlayerControlled() && scaled > 0) {
        DifficultyRules *rules = g_pGameApp->m_pRules;
        scaled = (int32_t)((float)scaled * rules->m_fDifficultyMultipliers[rules->m_nDifficulty]);
        if (scaled <= 1) {
            scaled = 1;
        }
    }
    return scaled;
}
