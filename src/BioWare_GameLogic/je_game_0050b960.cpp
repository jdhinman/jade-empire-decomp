// Function: je_game_0050b960
// Address:  0x0050b960 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:46:43.553Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050b960
/*
 * Notes:
 * Applies a table-driven creature status effect in the Aurora game-effect handler (`CGameEffectHandler::OnApplySpecialEffect`, `BioWare_GameLogic.cpp`, `__thiscall`, `ret 0xc`).
 * 
 * Parameters & key offsets:
 * - `pTarget` (`[esp+0x10]`): Target `CGameObject*` queried via virtual `AsCreature()` (`vtable+0x18`, slot 6).
 * - `pEffect` (`[esp+0x14]`): `CGameEffect*` storing `float m_fParam0C` (`+0x0c`), creator `CObjectID m_oidCreator` (`+0x18`), `float m_fParamC8` (`+0xc8`), `int m_nTableRow` (`+0xd8`), and `int m_bApplied` (`+0xf4`).
 * - `nLoadingGame`: Unused third parameter.
 * - Globals: `g_nEffectResultContinue` (`0x006f4e74`, value `1`), `g_nEffectResultDone` (`0x006f4e70`, value `0`), and `g_pRules` (`0x0076c928` -> `m_p2DAManager` at `+0x00`).
 * 
 * Algorithm & side effects:
 * 1. Initializes `nResult = g_nEffectResultContinue`.
 * 2. Validates `pTarget`, `pTarget->AsCreature()`, and `pEffect` are non-null, then fetches `pCreature = pTarget->AsCreature()`.
 * 3. If `pCreature->GetEffects()` (`vtable+0x28`, slot 10) is non-null, calls `GetSpecialObjectId()` (`0x004e7240`, returning `CObjectID` by value via sret) and returns `g_nEffectResultContinue` early if its ID differs from `pEffect->m_oidCreator`.
 * 4. Checks `!pCreature->IsInvalidState()` (`0x0040ee80`). When valid, sets `pEffect->m_bApplied = 1` and checks `nRow = pEffect->m_nTableRow > 0`.
 * 5. For positive `nRow`, loads 2DA table `0x5a` (`0x0065e030`), reads floats from columns `1` and `2` via `GetFLOATEntry` (`0x00658410`), stores them into `m_fParam0C` and `m_fParamC8`, and updates `nResult = g_nEffectResultDone`.
 * 6. Returns `nResult`.
 * 
 * Compiler codegen notes:
 * - All three 4-byte stack temporaries (the `CObjectID` sret buffer and `fVal1`/`fVal2`) coalesce onto the dead `pTarget`/`pEffect` parameter slots (`[esp+0x10]`/`[esp+0x14]`), yielding a 0-frame 76-instruction exact match.
 */

extern int g_nEffectResultContinue;
extern int g_nEffectResultDone;

struct CObjectID {
    uint32_t m_nID;
};

struct CCreatureEffects {
    CObjectID GetSpecialObjectId();
};

struct CCreature {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual CCreatureEffects* GetEffects(); // +0x28 (slot 10)

    int IsInvalidState();
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual CCreature* AsCreature(); // +0x18 (slot 6)
};

struct CGameEffect {
    uint8_t m_aPad00[0x0c];
    float m_fParam0C;       // +0x0c
    uint8_t m_aPad10[0x08];
    CObjectID m_oidCreator; // +0x18
    uint8_t m_aPad1C[0xac];
    float m_fParamC8;       // +0xc8
    uint8_t m_aPadCC[0x0c];
    int m_nTableRow;        // +0xd8
    uint8_t m_aPadDC[0x18];
    int m_bApplied;         // +0xf4
};

struct C2DA {
    int GetFLOATEntry(int nRow, int nCol, float* pOutVal);
};

struct C2DAManager {
    C2DA* GetTable(int nTableId);
};

struct CRules {
    C2DAManager* m_p2DAManager;
};

extern CRules* g_pRules;

struct CGameEffectHandler {
    int OnApplySpecialEffect(CGameObject* pTarget, CGameEffect* pEffect, int nLoadingGame);
};

int CGameEffectHandler::OnApplySpecialEffect(CGameObject* pTarget, CGameEffect* pEffect, int nLoadingGame)
{
    int nResult = g_nEffectResultContinue;

    if (pTarget && pTarget->AsCreature() && pEffect) {
        CCreature* pCreature = pTarget->AsCreature();
        if (pCreature->GetEffects()) {
            if (pCreature->GetEffects()->GetSpecialObjectId().m_nID != pEffect->m_oidCreator.m_nID) {
                return g_nEffectResultContinue;
            }
        }

        if (!pCreature->IsInvalidState()) {
            pEffect->m_bApplied = 1;
            int nRow = pEffect->m_nTableRow;
            if (nRow > 0) {
                float fVal1 = 0.0f;
                float fVal2 = 0.0f;
                C2DA* p2DA = g_pRules->m_p2DAManager->GetTable(0x5a);
                p2DA->GetFLOATEntry(nRow, 1, &fVal1);
                p2DA->GetFLOATEntry(nRow, 2, &fVal2);
                pEffect->m_fParam0C = fVal1;
                pEffect->m_fParamC8 = fVal2;
                nResult = g_nEffectResultDone;
            }
        }
    }

    return nResult;
}
