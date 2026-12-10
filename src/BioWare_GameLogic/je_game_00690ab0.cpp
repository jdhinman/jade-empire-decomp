// Function: je_game_00690ab0
// Address:  0x00690ab0 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:18:42.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00690ab0
/*
 * Notes:
 * CShooterEntityManager::FireDrainNova executes the Dragonfly aerial-shooter minigame's area-of-effect drain weapon, damaging and draining energy from all living enemy entities, crediting the total drained energy back to the caster, and playing the weapon's 3D sound effect.
 * 
 * Parameters and struct layout:
 * - `this` (`CShooterEntityManager*`, ECX): minigame entity manager whose embedded entity array starts at `+0x00`, with `m_pWeaponDefs` (stride `0x84` = 132 bytes per `SShooterWeaponDef`) at `+0x20974` and entity iterator fields at `+0x20984..+0x20990` (`m_pIterHead`, `m_nIterIndex`, `m_pIterCurrent`, `m_nIterFilter`).
 * - `pCaster` (`CShooterEntity*`, stack arg 1): firing entity (player flyer).
 * - `nWeaponIndex` (`int32_t`, stack arg 2): index into `m_pWeaponDefs` (`+0x0C` `float m_fDamage`, `+0x1C` `int32_t m_nEnergyDrain`, `+0x2C` `char m_szSoundResRef[0x58]`).
 * - `CShooterEntity`: vtable `+0x24` (`ModifyEnergy`), `+0x30` (`ApplyDamage`); `+0x04` `m_nEntityType`, `+0x58` `m_nHealth`.
 * 
 * Algorithm and side effects:
 * 1. Initializes `nHitCount = 0`, resets the entity iterator (`m_nIterIndex = 0`, `m_pIterHead = m_pIterCurrent = &m_aFirstEntity`, `m_nIterFilter = 0x1E`), and truncates `m_fDamage` to `int32_t nDamage`.
 * 2. Loops through entities via `GetNextEntity()` (`0x68e4f0`). For each entity of type `1`, `2`, or `4` with `IsActive()` (`0x685cf0`) true and `m_nHealth > 0`, calls `ApplyDamage(nDamage, pCaster)`, `ModifyEnergy(m_nEnergyDrain)`, and increments `nHitCount`.
 * 3. Calls `pCaster->ModifyEnergy(-(m_nEnergyDrain * nHitCount))`, queries `pCaster->GetPosition()` (`0x685c00`), and calls `g_pShooterSoundSystem->PlaySoundAtPos(m_szSoundResRef, pos, -1)` (`0x66f390`).
 * 
 * Compiler codegen notes:
 * - Under `/G7`, `(int32_t)m_fDamage` lowers to inline `fnstcw / or ah, 0xc / fldcw / fistp / fldcw`, overlaying the saved control word onto the dead `nWeaponIndex` argument slot.
 * - Storing `int32_t nByteOffset = nWeaponIndex * sizeof(SShooterWeaponDef)` in an explicit local produces `SymCmp` ordering `[eax+ebx*1+disp]` / `[ecx+ebx*1+disp]` across all four weapon-table accesses (`+0x0C`, `+0x1C`, `+0x1C`, `+0x2C`).
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

struct SVec3 {
    float x;
    float y;
    float z;
};

struct SShooterWeaponDef {
    unsigned char m_pad00[0x0C];
    float m_fDamage;
    unsigned char m_pad10[0x0C];
    int32_t m_nEnergyDrain;
    unsigned char m_pad20[0x0C];
    char m_szSoundResRef[0x58];
};

class CShooterSoundSystem {
public:
    void PlaySoundAtPos(const char* sSound, SVec3 vPos, int32_t nChannel);
};

extern CShooterSoundSystem* g_pShooterSoundSystem;

class CShooterEntity {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void ModifyEnergy(int32_t nDelta);
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void ApplyDamage(int32_t nDamage, CShooterEntity* pAttacker);

    int32_t m_nEntityType;
    unsigned char m_pad08[0x50];
    int32_t m_nHealth;

    bool IsActive();
    SVec3 GetPosition();
};

class CShooterEntityManager {
public:
    CShooterEntity m_aFirstEntity;
    unsigned char m_pad5C[0x20918];
    unsigned char* m_pWeaponDefs;
    unsigned char m_pad20978[0x0C];
    CShooterEntity* m_pIterHead;
    int32_t m_nIterIndex;
    CShooterEntity* m_pIterCurrent;
    int32_t m_nIterFilter;

    CShooterEntity* GetNextEntity();
    void FireDrainNova(CShooterEntity* pCaster, int32_t nWeaponIndex);
};

void CShooterEntityManager::FireDrainNova(CShooterEntity* pCaster, int32_t nWeaponIndex) {
    int32_t nHitCount = 0;
    m_nIterIndex = 0;
    m_pIterHead = &m_aFirstEntity;
    m_nIterFilter = 0x1E;
    m_pIterCurrent = &m_aFirstEntity;

    int32_t nByteOffset = nWeaponIndex * sizeof(SShooterWeaponDef);
    int32_t nDamage = (int32_t)((SShooterWeaponDef*)(m_pWeaponDefs + nByteOffset))->m_fDamage;
    CShooterEntity* pEntity = &m_aFirstEntity;

    do {
        if ((pEntity->m_nEntityType == 1 || pEntity->m_nEntityType == 2 || pEntity->m_nEntityType == 4)
            && pEntity->IsActive()
            && pEntity->m_nHealth > 0)
        {
            pEntity->ApplyDamage(nDamage, pCaster);
            pEntity->ModifyEnergy(((SShooterWeaponDef*)(m_pWeaponDefs + nByteOffset))->m_nEnergyDrain);
            nHitCount++;
        }
        pEntity = GetNextEntity();
    } while (pEntity != 0);

    pCaster->ModifyEnergy(-(((SShooterWeaponDef*)(m_pWeaponDefs + nByteOffset))->m_nEnergyDrain * nHitCount));
    g_pShooterSoundSystem->PlaySoundAtPos(((SShooterWeaponDef*)(m_pWeaponDefs + nByteOffset))->m_szSoundResRef, pCaster->GetPosition(), -1);
}
