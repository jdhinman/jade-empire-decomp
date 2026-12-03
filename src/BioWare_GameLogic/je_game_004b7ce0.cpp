// Function: je_game_004b7ce0
// Address:  0x004b7ce0 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:24:09.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7ce0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004B7CE0, 133 bytes, 1 int32_t stack argument, callee-cleanup ret 0x4) implementing two-stage integer combat/damage scaling for a CombatActor instance. First, it calls vtable slot +0x13C (index 79, GetCombatStats) on `this` to obtain a stats subobject and multiplies the signed 32-bit `amount` parameter by the float multiplier at offset +0x30, truncating toward zero to `int32_t`. Next, it queries vtable slot +0x28 (index 10, IsPlayerControlled) returning an `int32_t` flag (`test eax, eax`). If the actor is player-controlled and the initial scaled result is strictly positive (`> 0`), it dereferences the global app/manager pointer (`g_pGameApp`) to its rules subobject at offset +0xB8 (`DifficultyRules*`), reads the current difficulty index at offset +0xB0, multiplies `scaled` by the corresponding float entry in the multiplier array starting at offset +0x40 (`[eax+ecx*4+0x40]`), truncates to `int32_t`, and clamps any result `<= 1` up to `1`. Under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`), both float-to-int truncations emit inline x87 `fnstcw`/`or ah, 0xc`/`fldcw`/`fistp`/`fldcw` sequences reusing the argument stack slot as FPU control-word scratch. Edge cases: non-player actors and non-positive initial scaled values (`<= 0`) bypass difficulty scaling and the minimum-1 floor, returning the first-stage result unchanged; positive player values reduced below 2 by a fractional difficulty multiplier always return at least 1.
 */

#include "je_common.h"

struct CombatStats {
    uint8_t m_pad00[0x30];
    float m_fDamageScale;
};

struct DifficultyRules {
    uint8_t m_pad00[0x40];
    float m_afMultipliers[28];
    int32_t m_nDifficulty;
};

struct GameApp {
    uint8_t m_pad00[0xb8];
    DifficultyRules *m_pRules;
};

extern GameApp *g_pGameApp;

struct CombatActor {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual int32_t IsPlayerControlled();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void vfn_e4();
    virtual void vfn_e8();
    virtual void vfn_ec();
    virtual void vfn_f0();
    virtual void vfn_f4();
    virtual void vfn_f8();
    virtual void vfn_fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void vfn_12c();
    virtual void vfn_130();
    virtual void vfn_134();
    virtual void vfn_138();
    virtual CombatStats *GetCombatStats();

    int32_t sub_004b7ce0(int32_t amount);
};

int32_t CombatActor::sub_004b7ce0(int32_t amount) {
    int32_t scaled = (int32_t)((float)amount * GetCombatStats()->m_fDamageScale);
    if (IsPlayerControlled() && scaled > 0) {
        DifficultyRules *rules = g_pGameApp->m_pRules;
        scaled = (int32_t)((float)scaled * rules->m_afMultipliers[rules->m_nDifficulty]);
        if (scaled <= 1) {
            scaled = 1;
        }
    }
    return scaled;
}
