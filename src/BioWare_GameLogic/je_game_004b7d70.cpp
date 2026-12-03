// Function: je_game_004b7d70
// Address:  0x004b7d70 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:24:36.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7d70
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall member method (VA 0x004B7D70, 133 bytes, 1 stack arg, ret 0x4) that computes a two-stage scaled integer value (such as combat damage or reward points) on a game actor/creature object. First, it queries virtual slot +0x13C (index 79, GetStats) for a stats sub-object and multiplies the incoming int32_t amount by the float multiplier at stats+0x34, truncating via x87 inline control-word chop (fnstcw/or ah,0xc/fldcw/fistp/fldcw) into a local int32_t. Next, it calls virtual slot +0x28 (index 10, returning int32_t tested with `test eax, eax`) to check whether secondary difficulty scaling applies. If that predicate is non-zero and the first-stage scaled result is strictly positive (`scaled > 0`), it dereferences the global manager pointer (`ds:<addr>`), loads the rules/difficulty subsystem at +0xB8, reads the active index/tier int32_t at rules+0xB0, and scales the intermediate value by the float table entry at `rules + 0x40 + index * 4`, again truncating toward zero. Finally, any positive input that survives stage 1 and enters stage 2 is clamped to a minimum of 1 (`if (scaled <= 1) scaled = 1`, emitting `cmp eax, 1; jg`). Edge cases: non-positive stage-1 results (<= 0) or actors failing vtable+0x28 bypass difficulty scaling and return the stage-1 value directly; keeping `scaled` as a separate local rather than mutating `amount` in place matches MSVC 7.1's exact stack slot reuse (`esp+0x4` for `scaled` and `esp+0xc`/`esp+0x8` for saved FPU control words) and instruction scheduling.
 */

#include "je_common.h"

struct CreatureStats {
    uint8_t pad_00[0x34];
    float m_fScale;
};

struct DifficultyRules {
    uint8_t pad_00[0x40];
    float m_fMultipliers[28];
    int32_t m_nDifficulty;
};

struct AppManager {
    uint8_t pad_00[0xb8];
    DifficultyRules *m_pRules;
};

extern AppManager *g_pAppManager;

struct GameCreature {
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
    virtual int32_t ShouldApplyDifficultyScale();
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
    virtual CreatureStats *GetStats();

    int32_t sub_004b7d70(int32_t amount);
};

int32_t GameCreature::sub_004b7d70(int32_t amount) {
    int32_t scaled = (int32_t)(amount * GetStats()->m_fScale);
    if (ShouldApplyDifficultyScale() && scaled > 0) {
        DifficultyRules *rules = g_pAppManager->m_pRules;
        scaled = (int32_t)(scaled * rules->m_fMultipliers[rules->m_nDifficulty]);
        if (scaled <= 1) {
            scaled = 1;
        }
    }
    return scaled;
}
