// Function: je_game_0068a5d0
// Address:  0x0068a5d0 (368 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:29:57.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a5d0
/*
 * Notes:
 * CShooterEnemy::ApplyDamage (BioWare_GameLogic.cpp) handles damage application and destruction effects for an enemy entity in the Dragonfly shooter minigame.
 * 
 * Parameters and struct layout:
 * - __thiscall taking one int argument (nDamage, stack arg +0x04, ret 0x4) and returning unsigned char (1 if destroyed, 0 otherwise).
 * - CShooterEnemy inherits CShooterEntity and stores void* m_pAttachedObject (+0xE0), CShooterEnemyData* m_pEnemyData (+0xE4), and CShooterAudioEmitter m_cAudioEmitter (+0xF4).
 * - CShooterEnemyData layout: CExoString m_sTag (+0x00), CExoString m_sDeathSound (+0x20), int m_nScoreValue (+0x30), CExoString m_sDeathEffect (+0x34).
 * - Global g_pShooterGame stores unsigned char m_bSiegeSAMDestroyed (+0x30C) and embeds CShooterEffectManager m_cEffectManager (+0x448). Global g_pSoundManager exposes PlaySound3D(CExoString*, Vector3, int).
 * 
 * Algorithm and side effects:
 * 1. Queries current world position into Vector3 vPos via GetPosition(&vPos) and calls base CShooterEntity::TakeDamage(nDamage).
 * 2. If bDestroyed == 1: awards m_pEnemyData->m_nScoreValue points; if m_pAttachedObject is non-null, spawns its attached death effect via GetAttachedObjectName and m_cEffectManager; plays m_sDeathSound in 3D at vPos and stops m_cAudioEmitter; formats m_sDeathEffect into a scoped CExoString and spawns the enemy death effect; finally checks if m_sTag == "C_SiegeSAM_" and sets g_pShooterGame->m_bSiegeSAMDestroyed = 1.
 * 3. Returns bDestroyed.
 * 
 * Edge cases and codegen notes:
 * Skips all death effects when bDestroyed != 1 and guards m_pAttachedObject against null. Under MSVC 7.1 /O2 /EHsc, scoping sEffectName destroys it before the C_SiegeSAM_ check, and caching pEffects = &g_pShooterGame->m_cEffectManager keeps it in EDI across GetAttachedObjectName and CStr(), matching the 0x18-byte stack frame and tail-duplicated return epilogue.
 */

struct Vector3 {
    float x, y, z;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nLength;

    CExoString();
    ~CExoString();
    const char* CStr() const;
    void __cdecl Format(const char* sFormat, ...);
    int operator==(const char* sOther) const;
};

class CShooterEnemyData {
public:
    CExoString m_sTag;
    unsigned char m_pad0C[0x14];
    CExoString m_sDeathSound;
    unsigned char m_pad2C[0x04];
    int m_nScoreValue;
    CExoString m_sDeathEffect;
};

class CShooterAudioEmitter {
public:
    void Stop(int bImmediate);
};

class CShooterEnemy;

class CShooterEffectManager {
public:
    void SpawnAttachedEffect(const char* sName, Vector3* pPos, void* pAttached);
    void SpawnDeathEffect(const char* sName, Vector3* pPos, CShooterEnemy* pEnemy);
};

class CShooterGame {
public:
    unsigned char m_pad00[0x30C];
    unsigned char m_bSiegeSAMDestroyed;
    unsigned char m_pad30D[0x448 - 0x30D];
    CShooterEffectManager m_cEffectManager;

    void AddScore(int nPoints);
};

extern CShooterGame* g_pShooterGame;

class CSoundManager {
public:
    void PlaySound3D(CExoString* pSoundName, Vector3 vPos, int nChannel);
};

extern CSoundManager* g_pSoundManager;

extern "C" const char* GetAttachedObjectName(void* pObject);

class CShooterEntity {
public:
    void GetPosition(Vector3* pOutPos);
    unsigned char TakeDamage(int nDamage);
};

class CShooterEnemy : public CShooterEntity {
public:
    unsigned char m_pad00[0xE0];
    void* m_pAttachedObject;
    CShooterEnemyData* m_pEnemyData;
    unsigned char m_padE8[0x0C];
    CShooterAudioEmitter m_cAudioEmitter;

    unsigned char ApplyDamage(int nDamage);
};

unsigned char CShooterEnemy::ApplyDamage(int nDamage) {
    Vector3 vPos;
    GetPosition(&vPos);

    unsigned char bDestroyed = TakeDamage(nDamage);
    if (bDestroyed == 1) {
        g_pShooterGame->AddScore(m_pEnemyData->m_nScoreValue);

        if (m_pAttachedObject) {
            CShooterEffectManager* pEffects = &g_pShooterGame->m_cEffectManager;
            pEffects->SpawnAttachedEffect(
                GetAttachedObjectName(m_pAttachedObject),
                &vPos,
                m_pAttachedObject
            );
        }

        g_pSoundManager->PlaySound3D(&m_pEnemyData->m_sDeathSound, vPos, -1);
        m_cAudioEmitter.Stop(1);

        {
            CExoString sEffectName;
            sEffectName.Format("%s", m_pEnemyData->m_sDeathEffect.CStr());
            CShooterEffectManager* pEffects = &g_pShooterGame->m_cEffectManager;
            pEffects->SpawnDeathEffect(sEffectName.CStr(), &vPos, this);
        }

        if (m_pEnemyData->m_sTag == "C_SiegeSAM_") {
            g_pShooterGame->m_bSiegeSAMDestroyed = 1;
        }
    }

    return bDestroyed;
}
