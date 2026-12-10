// Function: je_game_00509bc0
// Address:  0x00509bc0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:21:08.884Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509bc0
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's effect list handler (`CEffectListHandler::OnRemovePlayerStatBonusB` in `BioWare_GameLogic.cpp` / `.\ceffectlisthandlereffects.cpp` line `4283` = `0x10bb`). Subtracts an effect's stored integer modifier from the player creature's stat bonus field at `+0x708` when the effect expires or is removed.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: unused (`__thiscall`, `ret 0x8`); `(CGameObject* pObject, CGameEffect* pEffect)` on stack.
 * - `CGameObject` virtual slot `+0x18`: `AsCreature()` returning `CCreatureEntity*`.
 * - `CCreatureEntity` virtual slot `+0x28`: `GetPlayerStats()` returning `CPlayerStats*` (`m_nStatBonusB` at `+0x708`).
 * - `CGameEffect` `+0xd8`: `m_nModifierAmount` (`int`) subtracted from `m_nStatBonusB`.
 * - `g_pExoBase` (`0x76c588`) -> `+0x08` (`m_pDebug`): assertion logger `0x5a3290`; `g_nEffectHandledResult` (`0x6f4e74` = `1`).
 * 
 * Algorithm & Side Effects:
 * 1. If `pEffect != 0`, casts `pObject->AsCreature()`.
 * 2. Evaluates `if (pCreature == 0 && pCreature->GetPlayerStats() == 0)` (same original `&&` typo as `0x509aa0`), logging `"pObject MUST be the player creature!\n"` at `.\ceffectlisthandlereffects.cpp:4283` and returning `g_nEffectHandledResult`.
 * 3. Otherwise reads `pEffect->m_nModifierAmount`, subtracts it from `pCreature->GetPlayerStats()->m_nStatBonusB`, writes back the updated value, and returns `g_nEffectHandledResult`.
 * 
 * Modding & Codegen Notes:
 * Direct twin of `OnRemovePlayerStatBonusA` (`0x509aa0`, offset `+0x710`, line `4190`). Both handlers share identical control flow and register allocation, with `xor ecx, ecx` emitted by MSVC 7.1 because `pCreature` is proven null inside the `&&` RHS.
 */

class CExoDebug {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern int g_nEffectHandledResult;

class CGameEffect {
public:
    unsigned char m_pad00[0xD8];
    int m_nModifierAmount;
};

class CPlayerStats {
public:
    unsigned char m_pad00[0x708];
    int m_nStatBonusB;
};

class CCreatureEntity {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual CPlayerStats* GetPlayerStats();
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual CCreatureEntity* AsCreature();
};

class CEffectListHandler {
public:
    int OnRemovePlayerStatBonusB(CGameObject* pObject, CGameEffect* pEffect);
};

int CEffectListHandler::OnRemovePlayerStatBonusB(CGameObject* pObject, CGameEffect* pEffect) {
    if (pEffect == 0) {
        return g_nEffectHandledResult;
    }
    CCreatureEntity* pCreature = pObject->AsCreature();
    if (pCreature == 0 && pCreature->GetPlayerStats() == 0) {
        g_pExoBase->m_pDebug->AssertFailed(4283, ".\\ceffectlisthandlereffects.cpp", "pObject MUST be the player creature!\n");
        return g_nEffectHandledResult;
    }
    int nAmount = pEffect->m_nModifierAmount;
    int nNewVal = pCreature->GetPlayerStats()->m_nStatBonusB - nAmount;
    pCreature->GetPlayerStats()->m_nStatBonusB = nNewVal;
    return g_nEffectHandledResult;
}
