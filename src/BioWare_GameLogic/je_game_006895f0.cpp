// Function: je_game_006895f0
// Address:  0x006895f0 (297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:45:16.379Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006895f0
/*
 * Notes:
 * Shooting mini-game player power-up handler (`CMGPlayer::ApplyPowerUp`, `__thiscall`, `ret 0x4`) that applies one of four pickup effects, plays the `"mg_pickup1"` sound effect at the player model's world position, and refreshes floating-point HUD health state.
 * 
 * Parameters & Key Offsets:
 * - `nPowerUpType` (`int32_t`): pickup category (`1` = repair/heal, `2` = primary weapon upgrade, `3` = secondary weapon upgrade, `4` = bonus charge).
 * - `m_pModel` (`+0x10`, `CMGModel*`): virtual `GetPosition()` (`vtable+0xac`) returns a 12-byte `Vector3` by value.
 * - `m_nDamage` (`+0x30`), `m_nMaxHitPoints` (`+0x34`), `m_fCurrentHealth` (`+0xe0`), `m_fMaxHealth` (`+0xe8`).
 * - `m_nPrimaryWeaponLevel` (`+0xf4`), `m_nSecondaryWeaponLevel` (`+0xf8`), `m_nMaxWeaponLevel` (`+0x12c`), `m_nBonusCharges` (`+0x294`).
 * 
 * Algorithm & Codegen:
 * - Type `1` calls virtual `OnRepairPickup()` (`vtable+0x40`) and reduces `m_nDamage` by `m_nMaxHitPoints / 4` (clamped at `0`). Types `2` and `3` increment their respective weapon levels while clamping below `m_nMaxWeaponLevel`. Type `4` increments `m_nBonusCharges`.
 * - Constructs a scoped local `CExoStringEx("mg_pickup1")` under MSVC 7.1 `/EHsc` state `0`, passes it with `m_pModel->GetPosition()` by value and `-1` to `g_pAudioManager->PlaySound`, then destroys the string before computing `m_fCurrentHealth = (float)m_nMaxHitPoints - (float)m_nDamage` and `m_fMaxHealth = (float)m_nMaxHitPoints` via shared x87 `fild`/`fsubr` and calling `UpdateStatus()`.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocatorId;

    CExoStringEx(const char* szStr);
    ~CExoStringEx();
};

struct CAudioManager {
    void PlaySound(const CExoStringEx& sSound, Vector3 vPosition, int32_t nPriority);
};

extern CAudioManager* g_pAudioManager;

struct CMGModel {
    virtual void ModelSlot00();
    virtual void ModelSlot01();
    virtual void ModelSlot02();
    virtual void ModelSlot03();
    virtual void ModelSlot04();
    virtual void ModelSlot05();
    virtual void ModelSlot06();
    virtual void ModelSlot07();
    virtual void ModelSlot08();
    virtual void ModelSlot09();
    virtual void ModelSlot10();
    virtual void ModelSlot11();
    virtual void ModelSlot12();
    virtual void ModelSlot13();
    virtual void ModelSlot14();
    virtual void ModelSlot15();
    virtual void ModelSlot16();
    virtual void ModelSlot17();
    virtual void ModelSlot18();
    virtual void ModelSlot19();
    virtual void ModelSlot20();
    virtual void ModelSlot21();
    virtual void ModelSlot22();
    virtual void ModelSlot23();
    virtual void ModelSlot24();
    virtual void ModelSlot25();
    virtual void ModelSlot26();
    virtual void ModelSlot27();
    virtual void ModelSlot28();
    virtual void ModelSlot29();
    virtual void ModelSlot30();
    virtual void ModelSlot31();
    virtual void ModelSlot32();
    virtual void ModelSlot33();
    virtual void ModelSlot34();
    virtual void ModelSlot35();
    virtual void ModelSlot36();
    virtual void ModelSlot37();
    virtual void ModelSlot38();
    virtual void ModelSlot39();
    virtual void ModelSlot40();
    virtual void ModelSlot41();
    virtual void ModelSlot42();
    virtual Vector3 GetPosition();
};

struct CMGPlayer {
    virtual void PlayerSlot00();
    virtual void PlayerSlot01();
    virtual void PlayerSlot02();
    virtual void PlayerSlot03();
    virtual void PlayerSlot04();
    virtual void PlayerSlot05();
    virtual void PlayerSlot06();
    virtual void PlayerSlot07();
    virtual void PlayerSlot08();
    virtual void PlayerSlot09();
    virtual void PlayerSlot10();
    virtual void PlayerSlot11();
    virtual void PlayerSlot12();
    virtual void PlayerSlot13();
    virtual void PlayerSlot14();
    virtual void PlayerSlot15();
    virtual void OnRepairPickup();

    uint8_t m_pad04[0x0c];
    CMGModel* m_pModel;
    uint8_t m_pad14[0x1c];
    int32_t m_nDamage;
    int32_t m_nMaxHitPoints;
    uint8_t m_pad38[0xa8];
    float m_fCurrentHealth;
    uint32_t m_nUnknownE4;
    float m_fMaxHealth;
    uint8_t m_padEC[0x08];
    int32_t m_nPrimaryWeaponLevel;
    int32_t m_nSecondaryWeaponLevel;
    uint8_t m_padFC[0x30];
    int32_t m_nMaxWeaponLevel;
    uint8_t m_pad130[0x164];
    int32_t m_nBonusCharges;

    void UpdateStatus();
    void ApplyPowerUp(int32_t nPowerUpType);
};

void CMGPlayer::ApplyPowerUp(int32_t nPowerUpType) {
    if (nPowerUpType == 1) {
        OnRepairPickup();
        m_nDamage -= m_nMaxHitPoints / 4;
        if (m_nDamage < 0) {
            m_nDamage = 0;
        }
    } else if (nPowerUpType == 2) {
        m_nPrimaryWeaponLevel++;
        if (m_nPrimaryWeaponLevel >= m_nMaxWeaponLevel) {
            m_nPrimaryWeaponLevel--;
        }
    } else if (nPowerUpType == 3) {
        m_nSecondaryWeaponLevel++;
        if (m_nSecondaryWeaponLevel >= m_nMaxWeaponLevel) {
            m_nSecondaryWeaponLevel--;
        }
    } else if (nPowerUpType == 4) {
        m_nBonusCharges++;
    }

    {
        CExoStringEx sSound("mg_pickup1");
        g_pAudioManager->PlaySound(sSound, m_pModel->GetPosition(), -1);
    }

    m_fCurrentHealth = (float)m_nMaxHitPoints - (float)m_nDamage;
    m_fMaxHealth = (float)m_nMaxHitPoints;
    UpdateStatus();
}
