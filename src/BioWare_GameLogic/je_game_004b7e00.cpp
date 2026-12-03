// Function: je_game_004b7e00
// Address:  0x004b7e00 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:24:48.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7e00
/*
 * Notes:
 * Purpose: Applies two-stage floating-point scaling to an integer gameplay value (such as combat damage) on a Creature/actor instance in BioWare_GameLogic.cpp. First, it multiplies the input integer by the actor's personal float multiplier retrieved from its combat stats object. Second, if the actor opts into difficulty scaling and the first-stage result is strictly positive, it multiplies by the active difficulty table entry from the global game application state and floors the result to at least 1.
 * 
 * Struct and Vtable Offsets:
 * - Creature (ecx = this): vtable +0x28 (index 10) IsDifficultyScaled() returning int (tested with test eax, eax); vtable +0x13c (index 79) GetCombatStats() returning CombatStats*.
 * - CombatStats: float m_fDamageMultiplier at +0x38.
 * - GameApp (global pointer g_pGameApp): DifficultyConfig* m_pDifficultyConfig at +0xb8.
 * - DifficultyConfig: float m_fDifficultyMultipliers[] table at +0x40 indexed by int m_nDifficultyIndex at +0xb0 (addressed as [eax + ecx*4 + 0x40]).
 * 
 * ABI and Codegen Rationale:
 * - Standard __thiscall member function taking one 4-byte stack argument (int amount) with callee cleanup (ret 0x4) and a single 4-byte local slot (push ecx) for scaled.
 * - Under MSVC .NET 2003 (/O2 /Oy), (int)(intVal * floatVal) emits inline x87 round-toward-zero truncation (fnstcw / or ah, 0xc / fldcw / fistp / fldcw), reusing the dead argument stack slot to store the saved FPU control word.
 * - Writing if (scaled <= 1) scaled = 1; is required to emit cmp eax, 1 followed by jg; using scaled < 1 produces jge instead. Keeping scaled as a separate local variable preserves exact stack slot allocation and allows the compiler to hoist pop esi before the conditional exits.
 * 
 * Edge Cases and Modding Impact:
 * - If the first-stage scaled value is <= 0 (e.g., zero/negative input or zero multiplier), difficulty scaling and the minimum-1 floor are skipped so non-positive values remain unchanged.
 * - Positive values reduced below 1 by a low difficulty multiplier are clamped to 1, preventing valid positive hits from truncating to zero. Modders adjusting difficulty scaling tables at DifficultyConfig+0x40 should note that values below 1.0 still guarantee a minimum output of 1 whenever the pre-difficulty scaled value is > 0.
 */

#include "je_common.h"

struct CombatStats {
    uint8_t pad_00[0x38];
    float m_fDamageMultiplier;
};

struct DifficultyConfig {
    uint8_t pad_00[0x40];
    float m_fDifficultyMultipliers[28];
    int m_nDifficultyIndex;
};

struct GameApp {
    uint8_t pad_00[0xb8];
    DifficultyConfig* m_pDifficultyConfig;
};

extern GameApp* g_pGameApp;

class Creature {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual int IsDifficultyScaled();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc70();
    virtual void VFunc71();
    virtual void VFunc72();
    virtual void VFunc73();
    virtual void VFunc74();
    virtual void VFunc75();
    virtual void VFunc76();
    virtual void VFunc77();
    virtual void VFunc78();
    virtual CombatStats* GetCombatStats();

    int sub_004b7e00(int amount);
};

int Creature::sub_004b7e00(int amount) {
    CombatStats* stats = GetCombatStats();
    int scaled = (int)(amount * stats->m_fDamageMultiplier);
    if (IsDifficultyScaled() && scaled > 0) {
        DifficultyConfig* config = g_pGameApp->m_pDifficultyConfig;
        scaled = (int)(scaled * config->m_fDifficultyMultipliers[config->m_nDifficultyIndex]);
        if (scaled <= 1) {
            scaled = 1;
        }
    }
    return scaled;
}
