// Function: je_crt_0040a760
// Address:  0x0040a760 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:04.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a760
/*
 * Notes:
 * Purpose: Configures or disables effect slot 0x67 (103) through the global engine context's effect manager (EngineContext+0xb4) and caches the active parameters on the controller object. Struct offsets: EngineContext+0xb4 holds EffectManager*; EffectController+0x88 is a float parameter (m_fField88, set to -1.0f / 0xbf800000 when disabled) and EffectController+0x8c is a 32-bit integer parameter (m_nField8C). ABI & codegen rationale: Uses __thiscall (this in ecx, 12 bytes of stack arguments cleaned via ret 0xc; the second stack argument at [esp+0xc] is unused). Typing valueC and m_nField8C as int32_t rather than float is essential under MSVC .NET 2003 /O2 so the compiler enregisters valueC directly in eax instead of emitting late float-copy register shuffles, scheduling the store to [esi+0x8c] right before the call to SetParams (je_crt_00554190). Edge cases: When valueA < 0.0f (tested via x87 fcomp against 0.0f, fnstsw ax, test ah, 1), the function skips creation and parameter updates, only writing -1.0f to [this+0x88] while leaving [this+0x8c] unchanged. When valueA >= 0.0f and GetEntry(0x67) (je_crt_0055d9f0) returns null, it lazily calls CreateEntry(0x67, 0) (je_crt_005653b0) and re-fetches entry 0x67 without a second null check before calling SetParams.
 */

#include "je_common.h"

struct EffectEntry {
    void SetParams(float a, int32_t b);
};

struct EffectManager {
    EffectEntry *GetEntry(int32_t id);
    void CreateEntry(int32_t id, int32_t param);
};

struct EngineContext {
    uint8_t m_pad00[0xb4];
    EffectManager *m_pEffectMgr;
};

extern EngineContext *g_pEngineContext;

struct EffectController {
    uint8_t m_pad00[0x88];
    float m_fField88;
    int32_t m_nField8C;

    void sub_0040a760(float valueA, int32_t unusedB, int32_t valueC);
};

void EffectController::sub_0040a760(float valueA, int32_t unusedB, int32_t valueC) {
    EffectEntry *entry = g_pEngineContext->m_pEffectMgr->GetEntry(0x67);
    if (valueA >= 0.0f) {
        if (entry == 0) {
            g_pEngineContext->m_pEffectMgr->CreateEntry(0x67, 0);
            entry = g_pEngineContext->m_pEffectMgr->GetEntry(0x67);
        }
        m_fField88 = valueA;
        m_nField8C = valueC;
        entry->SetParams(valueA, valueC);
    } else {
        m_fField88 = -1.0f;
    }
}
