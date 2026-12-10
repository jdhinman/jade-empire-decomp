// Function: je_game_00509aa0
// Address:  0x00509aa0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:20:49.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509aa0
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's effect list handler (`CEffectListHandler::OnRemovePlayerStatBonusA` in `BioWare_GameLogic.cpp` / `.\ceffectlisthandlereffects.cpp` line `4190` = `0x105e`). Subtracts an effect's stored integer modifier from the player creature's stat bonus field at `+0x710` when the effect expires or is removed.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: unused (`__thiscall`, `ret 0x8`); `(CGameObject* pObject, CGameEffect* pEffect)` on stack.
 * - `CGameObject` virtual slot `+0x18`: `AsCreature()` returning `CCreatureEntity*`.
 * - `CCreatureEntity` virtual slot `+0x28`: `GetPlayerStats()` returning `CPlayerStats*` (`m_nStatBonusA` at `+0x710`).
 * - `CGameEffect` `+0xd8`: `m_nModifierAmount` (`int`) subtracted from `m_nStatBonusA`.
 * - `g_pExoBase` (`0x76c588`) -> `+0x08` (`m_pDebug`): assertion logger `0x5a3290`; `g_nEffectHandledResult` (`0x6f4e74` = `1`).
 * 
 * Algorithm & Side Effects:
 * 1. If `pEffect != 0`, casts `pObject->AsCreature()`.
 * 2. Evaluates `if (pCreature == 0 && pCreature->GetPlayerStats() == 0)` (an original BioWare typo using `&&` instead of `||`, which would dereference null if `pCreature == 0`) and logs `"pObject MUST be the player creature!\n"` at `.\ceffectlisthandlereffects.cpp:4190`, returning `g_nEffectHandledResult`.
 * 3. Otherwise reads `pEffect->m_nModifierAmount`, subtracts it from `pCreature->GetPlayerStats()->m_nStatBonusA`, writes back the result, and returns `g_nEffectHandledResult`.
 * 
 * Modding & Codegen Notes:
 * Direct twin of `OnRemovePlayerStatBonusB` (`0x509bc0`, offset `+0x708`, line `4283`). Notice `xor ecx, ecx` before `call [edx+0x28]` is MSVC 7.1 constant-propagating `pCreature == 0` into `this` on the dead-if-non-null assertion path.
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
    unsigned char m_pad00[0x710];
    int m_nStatBonusA;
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
    int OnRemovePlayerStatBonusA(CGameObject* pObject, CGameEffect* pEffect);
};

int CEffectListHandler::OnRemovePlayerStatBonusA(CGameObject* pObject, CGameEffect* pEffect) {
    if (pEffect == 0) {
        return g_nEffectHandledResult;
    }
    CCreatureEntity* pCreature = pObject->AsCreature();
    if (pCreature == 0 && pCreature->GetPlayerStats() == 0) {
        g_pExoBase->m_pDebug->AssertFailed(4190, ".\\ceffectlisthandlereffects.cpp", "pObject MUST be the player creature!\n");
        return g_nEffectHandledResult;
    }
    int nAmount = pEffect->m_nModifierAmount;
    int nNewVal = pCreature->GetPlayerStats()->m_nStatBonusA - nAmount;
    pCreature->GetPlayerStats()->m_nStatBonusA = nNewVal;
    return g_nEffectHandledResult;
}
