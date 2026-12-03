// Function: je_game_004b8550
// Address:  0x004b8550 (564 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:03:40.058Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8550
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall facial expression and head animation state setter (VA 0x004B8550, 564 bytes, 3 stack args, ret 0xc) taking (int32_t expression, int32_t param, float delay). Struct layout on CreatureObject: vptr at +0x00 (virtual GetVisualAppearance at vtable +0xcc), 4 bytes of MSVC alignment padding before data members due to the 8-byte-aligned int64_t field, tag matcher subobject at +0x20, AnimController pointer at +0x520, current facial expression enum at +0x730, expression parameter at +0x734, and 64-bit scheduled delay timestamp at +0x788/+0x78c. Behavior and edge cases: (1) If m_tag matches the guarded tag string and m_nFacialExpression already equals expression, returns early without modifying state. (2) Stores param at +0x734 and expression at +0x730; if delay > 0.0f, computes g_pEngine->m_pTimer->GetCurrentTime() (timer pointer at [g_pEngine+0xd0]) plus (int64_t)(delay * 1000.0f) via _ftol2, writes the 64-bit deadline to +0x788/+0x78c, and returns without applying animations immediately. (3) If GetVisualAppearance() is null, returns early; otherwise invokes GetVisualAppearance()->GetLayer(0xff)->SetExpressionState(m_nFacialExpression) (vtable +0x0c and +0x208), then fetches animation layers 0xff (required) and 0xfe (nullable) from m_pAnimController->GetLayer (+0x0c). (4) When expression == 6 (clear/reset mode), iterates all 6 global expression animation IDs with PlayAnim (vtable +0x18) using flags 0x80, speed 1.0f, duration -1.0f on layer 0xff and, if non-null, layer 0xfe. (5) For all other expression values, maps m_nFacialExpression via a 5-entry jump-table switch (cases 1..5 -> 1..5, default -> 0), stops all 6 expression animations via StopAnim (vtable +0x20) with (0x2000, 1) on layer 0xff and optional layer 0xfe, then plays g_nExpressionAnims[animIdx] with flags 0x48 on both active layers. Codegen notes: MSVC 2003 shrink-wraps ebx/edi saves past the early return, hoists fld/fcomp 0.0f across member writes, strength-reduces the signed int index loops into pointer increments with signed jl checks, and tail-duplicates the epilogue for the expression == 6 branch.
 */

#include "je_common.h"

struct TagField {
    int32_t Matches(const char *name);
};

struct TimerSystem {
    int64_t GetCurrentTime();
};

struct EngineApp {
    uint8_t m_pad00[0xd0];
    TimerSystem *m_pTimer;
};

struct VisualExpressionNode {
    virtual void vfn_000();
    virtual void vfn_004();
    virtual void vfn_008();
    virtual void vfn_00c();
    virtual void vfn_010();
    virtual void vfn_014();
    virtual void vfn_018();
    virtual void vfn_01c();
    virtual void vfn_020();
    virtual void vfn_024();
    virtual void vfn_028();
    virtual void vfn_02c();
    virtual void vfn_030();
    virtual void vfn_034();
    virtual void vfn_038();
    virtual void vfn_03c();
    virtual void vfn_040();
    virtual void vfn_044();
    virtual void vfn_048();
    virtual void vfn_04c();
    virtual void vfn_050();
    virtual void vfn_054();
    virtual void vfn_058();
    virtual void vfn_05c();
    virtual void vfn_060();
    virtual void vfn_064();
    virtual void vfn_068();
    virtual void vfn_06c();
    virtual void vfn_070();
    virtual void vfn_074();
    virtual void vfn_078();
    virtual void vfn_07c();
    virtual void vfn_080();
    virtual void vfn_084();
    virtual void vfn_088();
    virtual void vfn_08c();
    virtual void vfn_090();
    virtual void vfn_094();
    virtual void vfn_098();
    virtual void vfn_09c();
    virtual void vfn_0a0();
    virtual void vfn_0a4();
    virtual void vfn_0a8();
    virtual void vfn_0ac();
    virtual void vfn_0b0();
    virtual void vfn_0b4();
    virtual void vfn_0b8();
    virtual void vfn_0bc();
    virtual void vfn_0c0();
    virtual void vfn_0c4();
    virtual void vfn_0c8();
    virtual void vfn_0cc();
    virtual void vfn_0d0();
    virtual void vfn_0d4();
    virtual void vfn_0d8();
    virtual void vfn_0dc();
    virtual void vfn_0e0();
    virtual void vfn_0e4();
    virtual void vfn_0e8();
    virtual void vfn_0ec();
    virtual void vfn_0f0();
    virtual void vfn_0f4();
    virtual void vfn_0f8();
    virtual void vfn_0fc();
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
    virtual void vfn_13c();
    virtual void vfn_140();
    virtual void vfn_144();
    virtual void vfn_148();
    virtual void vfn_14c();
    virtual void vfn_150();
    virtual void vfn_154();
    virtual void vfn_158();
    virtual void vfn_15c();
    virtual void vfn_160();
    virtual void vfn_164();
    virtual void vfn_168();
    virtual void vfn_16c();
    virtual void vfn_170();
    virtual void vfn_174();
    virtual void vfn_178();
    virtual void vfn_17c();
    virtual void vfn_180();
    virtual void vfn_184();
    virtual void vfn_188();
    virtual void vfn_18c();
    virtual void vfn_190();
    virtual void vfn_194();
    virtual void vfn_198();
    virtual void vfn_19c();
    virtual void vfn_1a0();
    virtual void vfn_1a4();
    virtual void vfn_1a8();
    virtual void vfn_1ac();
    virtual void vfn_1b0();
    virtual void vfn_1b4();
    virtual void vfn_1b8();
    virtual void vfn_1bc();
    virtual void vfn_1c0();
    virtual void vfn_1c4();
    virtual void vfn_1c8();
    virtual void vfn_1cc();
    virtual void vfn_1d0();
    virtual void vfn_1d4();
    virtual void vfn_1d8();
    virtual void vfn_1dc();
    virtual void vfn_1e0();
    virtual void vfn_1e4();
    virtual void vfn_1e8();
    virtual void vfn_1ec();
    virtual void vfn_1f0();
    virtual void vfn_1f4();
    virtual void vfn_1f8();
    virtual void vfn_1fc();
    virtual void vfn_200();
    virtual void vfn_204();
    virtual void SetExpressionState(int32_t state);
};

struct VisualAppearance {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual VisualExpressionNode *GetLayer(int32_t layerId);
};

struct AnimLayer {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void PlayAnim(int32_t animId, float speed, int32_t flags, int32_t unk4, float duration, int32_t unk6);
    virtual void vfn_1c();
    virtual void StopAnim(int32_t animId, int32_t flags, int32_t unk3);
};

struct AnimController {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual AnimLayer *GetLayer(int32_t layerId);
};

extern const char g_szIgnoredTag[];
extern EngineApp *g_pEngine;
extern int32_t g_nExpressionAnims[6];

struct CreatureObject {
    virtual void vfn_000();
    virtual void vfn_004();
    virtual void vfn_008();
    virtual void vfn_00c();
    virtual void vfn_010();
    virtual void vfn_014();
    virtual void vfn_018();
    virtual void vfn_01c();
    virtual void vfn_020();
    virtual void vfn_024();
    virtual void vfn_028();
    virtual void vfn_02c();
    virtual void vfn_030();
    virtual void vfn_034();
    virtual void vfn_038();
    virtual void vfn_03c();
    virtual void vfn_040();
    virtual void vfn_044();
    virtual void vfn_048();
    virtual void vfn_04c();
    virtual void vfn_050();
    virtual void vfn_054();
    virtual void vfn_058();
    virtual void vfn_05c();
    virtual void vfn_060();
    virtual void vfn_064();
    virtual void vfn_068();
    virtual void vfn_06c();
    virtual void vfn_070();
    virtual void vfn_074();
    virtual void vfn_078();
    virtual void vfn_07c();
    virtual void vfn_080();
    virtual void vfn_084();
    virtual void vfn_088();
    virtual void vfn_08c();
    virtual void vfn_090();
    virtual void vfn_094();
    virtual void vfn_098();
    virtual void vfn_09c();
    virtual void vfn_0a0();
    virtual void vfn_0a4();
    virtual void vfn_0a8();
    virtual void vfn_0ac();
    virtual void vfn_0b0();
    virtual void vfn_0b4();
    virtual void vfn_0b8();
    virtual void vfn_0bc();
    virtual void vfn_0c0();
    virtual void vfn_0c4();
    virtual void vfn_0c8();
    virtual VisualAppearance *GetVisualAppearance();

    uint8_t m_pad08[0x18];
    TagField m_tag;
    uint8_t m_pad21[0x4ff];
    AnimController *m_pAnimController;
    uint8_t m_pad524[0x20c];
    int32_t m_nFacialExpression;
    int32_t m_nExpressionParam;
    uint8_t m_pad738[0x50];
    int64_t m_nExpressionDelayEnd;

    void sub_004b8550(int32_t expression, int32_t param, float delay);
};

void CreatureObject::sub_004b8550(int32_t expression, int32_t param, float delay) {
    if (m_tag.Matches(g_szIgnoredTag) && m_nFacialExpression == expression) {
        return;
    }
    m_nExpressionParam = param;
    m_nFacialExpression = expression;
    if (delay > 0.0f) {
        m_nExpressionDelayEnd = g_pEngine->m_pTimer->GetCurrentTime() + (int64_t)(delay * 1000.0f);
        return;
    }
    if (GetVisualAppearance() == 0) {
        return;
    }
    GetVisualAppearance()->GetLayer(0xff)->SetExpressionState(m_nFacialExpression);
    AnimLayer *layerFF = m_pAnimController->GetLayer(0xff);
    AnimLayer *layerFE = m_pAnimController->GetLayer(0xfe);
    if (expression == 6) {
        for (int i = 0; i < 6; ++i) {
            layerFF->PlayAnim(g_nExpressionAnims[i], 1.0f, 0x80, 0, -1.0f, 0);
        }
        if (layerFE != 0) {
            for (int i = 0; i < 6; ++i) {
                layerFE->PlayAnim(g_nExpressionAnims[i], 1.0f, 0x80, 0, -1.0f, 0);
            }
        }
    } else {
        int32_t animIdx;
        switch (m_nFacialExpression) {
            case 1: animIdx = 1; break;
            case 2: animIdx = 2; break;
            case 3: animIdx = 3; break;
            case 4: animIdx = 4; break;
            case 5: animIdx = 5; break;
            default: animIdx = 0; break;
        }
        for (int i = 0; i < 6; ++i) {
            layerFF->StopAnim(g_nExpressionAnims[i], 0x2000, 1);
        }
        if (layerFE != 0) {
            for (int i = 0; i < 6; ++i) {
                layerFE->StopAnim(g_nExpressionAnims[i], 0x2000, 1);
            }
        }
        layerFF->PlayAnim(g_nExpressionAnims[animIdx], 1.0f, 0x48, 0, -1.0f, 0);
        if (layerFE != 0) {
            layerFE->PlayAnim(g_nExpressionAnims[animIdx], 1.0f, 0x48, 0, -1.0f, 0);
        }
    }
}
