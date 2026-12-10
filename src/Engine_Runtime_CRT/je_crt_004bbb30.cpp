// Function: je_crt_004bbb30
// Address:  0x004bbb30 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:59:13.882Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bbb30
/*
 * Notes:
 * Subsystem: Creature vitality and health clamping (Engine_Runtime_CRT / CCreatureHealth).
 * Role: CCreatureHealth::SetCurrentHealth(float fValue) updates a creature's current health unless modifier flag 1 blocks health changes, optionally clamping the stored value to the creature's unsigned maximum health.
 * Parameters and struct layout:
 * - this (ecx): CCreatureHealth (creature) with virtual unsigned int GetMaxHealth() at vtable +0xEC, m_bClampToMax (+0x1C), m_fCurrentHealth (+0x47C), and m_pStats (+0x550).
 * - fValue ([esp+0x04]): new floating-point health value.
 * Algorithm and edge cases:
 * First checks m_pStats->HasModifierFlag(1); if non-zero (e.g., invulnerability/health-lock modifier), returns immediately without modifying health. Otherwise stores m_fCurrentHealth = fValue; when m_bClampToMax (+0x1C) is non-zero, queries virtual unsigned int GetMaxHealth(), converts it to float (adding 2^32 when the sign bit is set), and if `(float)GetMaxHealth() < m_fCurrentHealth`, re-queries GetMaxHealth() and clamps m_fCurrentHealth to `(float)GetMaxHealth()`.
 * Modding hooks and codegen details:
 * Overheal, god-mode, or boss-health mods can inspect modifier flag 1 or m_bClampToMax (+0x1C). MSVC 7.1 reuses the stack parameter slot [esp+0x08] for uint32-to-float conversion (`fild` + conditional `fadd 4294967296.0f`) and tests `max < current` with `fcomp; fnstsw ax; test ah, 0x5; jp`.
 */

#include "je_common.h"

class CCreatureStatController {
public:
    int HasModifierFlag(int nFlag);
};

class CCreatureHealth {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8();
    virtual unsigned int GetMaxHealth();

    unsigned char m_pad04[0x18];
    int m_bClampToMax;
    unsigned char m_pad20[0x45c];
    float m_fCurrentHealth;
    unsigned char m_pad480[0xd0];
    CCreatureStatController* m_pStats;

    void SetCurrentHealth(float fValue);
};

void CCreatureHealth::SetCurrentHealth(float fValue) {
    if (m_pStats->HasModifierFlag(1) != 0) {
        return;
    }
    m_fCurrentHealth = fValue;
    if (m_bClampToMax != 0) {
        if ((float)GetMaxHealth() < m_fCurrentHealth) {
            m_fCurrentHealth = (float)GetMaxHealth();
        }
    }
}
