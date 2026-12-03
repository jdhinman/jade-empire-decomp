// Function: je_crt_004cacf0
// Address:  0x004cacf0 (628 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:11:10.015Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cacf0
/*
 * Notes:
 * Function Purpose: StyleController::sub_004cacf0 (VA 0x004CACF0, 628 bytes, Engine_Runtime_CRT.cpp) applies a 2DA-driven modifier/upgrade row (2DA table index 0x57 = 87, retrieved via g_p2DAManager->m_pList->Get2DA(0x57) / je_crt_0065e030) to a target style/item data object and instantiates up to three game effects on the owning controller/creature. It unconditionally reads column 12 (0xc) via C2DA::GetIntEntry (je_res_00658500) and bitwise-ORs it into target->m_nFlags (+0x08). It then conditionally populates target->m_nField78 (+0x78) from column 14 (0xe), target->m_nField7C (+0x7c) from column 15 (0xf), and target->m_sString (+0x94, assigned via ExoString::operator= / je_crt_00653700) from column 13 (0xd) via the embedded C2DATable interface at C2DA+0x1c (vtable slot +0x0c). Finally, it processes three consecutive effect column triplets — (3, 4, 5), (6, 7, 8), and (9, 10, 11) — reading an integer effect type (je_res_00658500), a float magnitude (je_res_00658410), and an optional integer parameter (je_res_00658500). Whenever effectType > 0, it allocates a CGameEffect via g_pAppManager->GetEffectFactory()->CreateEffect(effectType, 0) (je_ai_00424c30), binds integer slot 0 to target->m_nId (+0x00, via je_game_0050f8a0) and float slot 0 to effectVal (via je_game_0050f930), optionally sets effect->m_nFieldD8 (+0xd8) when the third column lookup succeeds, and applies the effect to `this` via ApplyEffect(eff, 0, 0) (je_game_004c4eb0).
 * 
 * Struct Offsets: C2DAManager +0x00 = C2DAList* m_pList; C2DA +0x1c = C2DATable m_table (vtable +0x0c = GetStringEntry); CAppManager +0xa0 = CEffectFactory* m_pEffectFactory; CGameEffect +0xd8 = int32_t m_nFieldD8; StyleData +0x00 = int32_t m_nId, +0x08 = uint32_t m_nFlags, +0x78 = int32_t m_nField78, +0x7c = int32_t m_nField7C, +0x94 = 12-byte ExoString m_sString.
 * 
 * ABI & Codegen Rationale: Standard __thiscall (this in ECX, 2 stack args, ret 0x8) with a 0x28-byte local frame and MSVC /EHsc fs:0x0 SEH frame guarding the 12-byte local ExoString constructed after the column-12 OR and destroyed on exit. Sharing the three local variables (effectType, effectVal, effectParam) across the three sequential effect blocks reproduces the exact stack layout, shrink-wrapped push/pop ebx around the effect blocks, and reuse of the dead row parameter slot ([esp+0x4c]) to spill hasParam in the first two blocks. Calling the inline CAppManager::GetEffectFactory() accessor reproduces the exact MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) evaluation order and register scheduling across all three effect blocks (including ecx load before pushes in block 2).
 * 
 * Edge Cases: Column 12 (flags) is OR'd unconditionally without checking GetIntEntry's return value, so callers/2DA rows must provide a valid integer or zero default; columns 14, 15, and 13 only overwrite target fields when their 2DA lookup returns non-zero; each of the three effect slots is skipped whenever effectType <= 0, and effect->m_nFieldD8 is only written if the corresponding parameter column (5, 8, or 11) is present.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    ExoString();
    ~ExoString();
    ExoString& operator=(const ExoString& rhs);
};

struct C2DATable {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual int32_t GetRowCount();
    virtual int32_t GetStringEntry(int32_t row, int32_t col, ExoString* out);
};

struct C2DA {
    uint8_t m_pad00[0x1c];
    C2DATable m_table;

    int32_t GetIntEntry(int32_t row, int32_t col, int32_t* out);
    int32_t GetFloatEntry(int32_t row, int32_t col, float* out);
};

struct C2DAList {
    C2DA* Get2DA(int32_t id);
};

struct C2DAManager {
    C2DAList* m_pList;
};

struct CGameEffect {
    uint8_t m_pad00[0xd8];
    int32_t m_nFieldD8;

    void SetInt(int32_t idx, int32_t val);
    void SetFloat(int32_t idx, float val);
};

struct CEffectFactory {
    CGameEffect* CreateEffect(int32_t effectType, int32_t arg1);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CEffectFactory* m_pEffectFactory;

    CEffectFactory* GetEffectFactory() { return m_pEffectFactory; }
};

struct StyleData {
    int32_t m_nId;
    uint32_t m_pad04;
    uint32_t m_nFlags;
    uint8_t m_pad0c[0x6c];
    int32_t m_nField78;
    int32_t m_nField7C;
    uint8_t m_pad80[0x14];
    ExoString m_sString;
};

extern C2DAManager* g_p2DAManager;
extern CAppManager* g_pAppManager;

struct StyleController {
    void ApplyEffect(CGameEffect* effect, int32_t a, int32_t b);
    void sub_004cacf0(StyleData* style, int32_t row);
};

void StyleController::sub_004cacf0(StyleData* style, int32_t row) {
    C2DA* table = g_p2DAManager->m_pList->Get2DA(0x57);
    int32_t flags;
    table->GetIntEntry(row, 0xc, &flags);
    style->m_nFlags |= flags;

    ExoString str;
    int32_t valE;
    if (table->GetIntEntry(row, 0xe, &valE)) {
        style->m_nField78 = valE;
    }
    int32_t valF;
    if (table->GetIntEntry(row, 0xf, &valF)) {
        style->m_nField7C = valF;
    }
    if (table->m_table.GetStringEntry(row, 0xd, &str)) {
        style->m_sString = str;
    }

    int32_t effectType;
    float effectVal;
    int32_t effectParam;

    table->GetIntEntry(row, 3, &effectType);
    table->GetFloatEntry(row, 4, &effectVal);
    int32_t hasParam = table->GetIntEntry(row, 5, &effectParam);
    if (effectType > 0) {
        CGameEffect* eff = g_pAppManager->GetEffectFactory()->CreateEffect(effectType, 0);
        eff->SetInt(0, style->m_nId);
        eff->SetFloat(0, effectVal);
        if (hasParam) {
            eff->m_nFieldD8 = effectParam;
        }
        ApplyEffect(eff, 0, 0);
    }

    table->GetIntEntry(row, 6, &effectType);
    table->GetFloatEntry(row, 7, &effectVal);
    hasParam = table->GetIntEntry(row, 8, &effectParam);
    if (effectType > 0) {
        CGameEffect* eff = g_pAppManager->GetEffectFactory()->CreateEffect(effectType, 0);
        eff->SetInt(0, style->m_nId);
        eff->SetFloat(0, effectVal);
        if (hasParam) {
            eff->m_nFieldD8 = effectParam;
        }
        ApplyEffect(eff, 0, 0);
    }

    table->GetIntEntry(row, 9, &effectType);
    table->GetFloatEntry(row, 10, &effectVal);
    hasParam = table->GetIntEntry(row, 11, &effectParam);
    if (effectType > 0) {
        CGameEffect* eff = g_pAppManager->GetEffectFactory()->CreateEffect(effectType, 0);
        eff->SetInt(0, style->m_nId);
        eff->SetFloat(0, effectVal);
        if (hasParam) {
            eff->m_nFieldD8 = effectParam;
        }
        ApplyEffect(eff, 0, 0);
    }
}
