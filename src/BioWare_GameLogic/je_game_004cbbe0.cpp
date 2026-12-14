// Function: je_game_004cbbe0
// Address:  0x004cbbe0 (460 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:12:48.249Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004cbbe0
/*
 * Notes:
 * Adjusts one of a creature's four primary stats (`CCreature::AdjustStat`: Health, Chi, Focus, Stamina) by `fDelta`, with damage absorption/shield and invulnerability/stance effect handling on negative Health deltas.
 * 
 * Parameters & Key Fields:
 * - `this` (`CCreature*`, `__thiscall` in `ECX`):
 *   - `+0x00`: vtable with `GetEffectManager()` at `+0x80` (slot 32).
 *   - `+0x470` (`m_fHealth`), `+0x478` (`m_fChi`), `+0x47c` (`m_fStamina`), `+0x484` (`m_Focus` with `m_fValue` at `+0x48c`).
 *   - `+0x678` (`m_StateFlags`): Active combat state flag set queried via `HasFlag()`.
 * - `nStatType` (`int`): Dense 4-way switch (`0`=Health, `1`=Chi, `2`=Focus, `3`=Stamina).
 * - `fDelta` (`float`): Signed adjustment amount.
 * 
 * Algorithm & Side Effects:
 * 1. Case `0` (Health): When `fDelta < 0.0f`:
 *    - If flag `0x45` (damage shield) is set, adds `(int)fDelta` to `GetShieldAmount(0x45)`. If positive, refreshes the shield (`ModifyShield(0x45, 0, -1, 2.0f)` then `(0x45, 1, nRemain, 2.0f)`) and returns; otherwise sets `fDelta = (float)nRemain`, removes effect `(0x32, 1)` if found, and falls through to apply overflow damage.
 *    - Else if flag `0x27` is set, creates effect `(0x20, 4)`, sets subtype bit `0x20`, applies it via `ApplyEffect(pEff, 0, 0)`, and returns.
 *    - Else if flag `0x20` is set, removes effect `(0xc, -1)` if found and returns.
 *    - Applies `SetHealth(m_fHealth + fDelta, 0)`.
 * 2. Case `1`: `SetChi(m_fChi + fDelta, 0)`.
 * 3. Case `2`: `m_Focus.SetValue(m_Focus.m_fValue + fDelta)`.
 * 4. Case `3`: `SetStamina(m_fStamina + fDelta)`.
 */

struct CGameEffect {
    unsigned char m_pad00[0x0a];
    unsigned char m_nSubType;
};

struct CEffectManager {
    CGameEffect* FindEffect(int nType, int nSubType);
    void RemoveEffect(CGameEffect* pEffect);
};

struct CGameObjectArray {
    CGameEffect* CreateEffect(int nType, int nArg);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

struct CStateFlagSet {
    int HasFlag(int nFlag);
};

struct CFocusStat {
    unsigned char m_pad00[0x08];
    float m_fValue;

    void SetValue(float fVal);
};

struct CCreature {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0A();
    virtual void V0B();
    virtual void V0C();
    virtual void V0D();
    virtual void V0E();
    virtual void V0F();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1A();
    virtual void V1B();
    virtual void V1C();
    virtual void V1D();
    virtual void V1E();
    virtual void V1F();
    virtual CEffectManager* GetEffectManager();

    unsigned char m_pad04[0x46c];
    float m_fHealth;
    unsigned char m_pad474[0x04];
    float m_fChi;
    float m_fStamina;
    unsigned char m_pad480[0x04];
    CFocusStat m_Focus;
    unsigned char m_pad490[0x1e8];
    CStateFlagSet m_StateFlags;

    int GetShieldAmount(int nFlag);
    void ModifyShield(int nFlag, int nMode, int nAmount, float fDuration);
    void SetHealth(float fVal, int nArg);
    void ApplyEffect(CGameEffect* pEffect, int nArg1, int nArg2);
    void SetChi(float fVal, int nArg);
    void SetStamina(float fVal);

    void AdjustStat(int nStatType, float fDelta);
};

void CCreature::AdjustStat(int nStatType, float fDelta) {
    switch (nStatType) {
    case 0:
        if (fDelta < 0.0f) {
            if (m_StateFlags.HasFlag(0x45)) {
                int nRemain = GetShieldAmount(0x45) + (int)fDelta;
                if (nRemain > 0) {
                    ModifyShield(0x45, 0, -1, 2.0f);
                    ModifyShield(0x45, 1, nRemain, 2.0f);
                    return;
                }
                fDelta = (float)nRemain;
                CGameEffect* pEff = GetEffectManager()->FindEffect(0x32, 1);
                if (pEff) {
                    GetEffectManager()->RemoveEffect(pEff);
                }
            } else if (m_StateFlags.HasFlag(0x27)) {
                CGameEffect* pEff = g_pAppManager->m_pObjectArray->CreateEffect(0x20, 4);
                pEff->m_nSubType |= 0x20;
                ApplyEffect(pEff, 0, 0);
                return;
            } else if (m_StateFlags.HasFlag(0x20)) {
                CGameEffect* pEff = GetEffectManager()->FindEffect(0xc, -1);
                if (pEff) {
                    GetEffectManager()->RemoveEffect(pEff);
                }
                return;
            }
        }
        SetHealth(m_fHealth + fDelta, 0);
        break;
    case 1:
        SetChi(m_fChi + fDelta, 0);
        break;
    case 2:
        m_Focus.SetValue(m_Focus.m_fValue + fDelta);
        break;
    case 3:
        SetStamina(m_fStamina + fDelta);
        break;
    }
}
