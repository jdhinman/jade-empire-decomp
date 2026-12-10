// Function: je_game_00688070
// Address:  0x00688070 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:41:49.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00688070
/*
 * Notes:
 * CMiniGameEntity::UpdateEnemy advances an enemy entity in the Dragonfly shooter mini-game by scrolling its world position forward, ticking its initial fire delay, spawning projectile bursts up to its shot limit, and triggering despawn once its volley is complete.
 * 
 * Signature & Parameters:
 * - this (ECX): CMiniGameEntity* holding CAurObject* m_pObject (+0x10), int m_nFaction (+0x50), SMiniGameEnemyTemplate* m_pTemplate (+0xec, with m_nShotType at +0x1c), float m_fInitialDelay (+0xf4), int m_nMaxShots (+0xf8), float m_fFireInterval (+0xfc), int m_nShotsFired (+0x100), float m_fFireTimer (+0x104), and float m_fDelayTimer (+0x108).
 * - fDeltaTime (esp+0x04): float frame timestep in seconds.
 * 
 * Algorithm & Side Effects:
 * 1. Delegates base entity updates via UpdateBase(fDeltaTime).
 * 2. If g_pMiniGame->m_bSlowMotion (+0x314) is active and m_nFaction == 1, divides fDeltaTime by g_pMiniGame->m_fSlowMotionDivisor (+0x320).
 * 3. Computes forward scroll displacement vDelta = (CVector(0, 1, 0) * g_pMiniGame->m_fScrollSpeed) * fDeltaTime and updates m_pObject->SetPosition(vDelta + m_pObject->GetPosition()).
 * 4. If m_fDelayTimer < m_fInitialDelay, increments m_fDelayTimer by fDeltaTime and returns early.
 * 5. Adds fDeltaTime to m_fFireTimer; once m_fFireTimer >= m_fFireInterval, either resets m_fFireTimer = 0.0f, spawns a shot via g_pMiniGame->m_spawner.SpawnShot(m_pTemplate->m_nShotType, 0), and increments m_nShotsFired (when m_nShotsFired < m_nMaxShots), or calls StartDespawn(2.0f).
 * 
 * Codegen Details:
 * Evaluating (CVector(0, 1, 0) * m_fScrollSpeed) * fDeltaTime reproduces the exact x87 stack reuse of 0.0f * fScrollSpeed (fst/fxch/fstp) and 0x30 local frame with sret buffers for GetPosition/SetPosition.
 */

struct CVector {
    float x, y, z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator*(float s) const {
        return CVector(x * s, y * s, z * s);
    }

    CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }
};

class CAurObject {
public:
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual void Method28();
    virtual void Method2c();
    virtual void Method30();
    virtual void Method34();
    virtual void Method38();
    virtual void Method3c();
    virtual void Method40();
    virtual void Method44();
    virtual void Method48();
    virtual void Method4c();
    virtual void Method50();
    virtual void Method54();
    virtual void Method58();
    virtual void Method5c();
    virtual void Method60();
    virtual void Method64();
    virtual void Method68();
    virtual void Method6c();
    virtual void Method70();
    virtual void Method74();
    virtual void Method78();
    virtual void Method7c();
    virtual void Method80();
    virtual void Method84();
    virtual void Method88();
    virtual void Method8c();
    virtual void Method90();
    virtual void Method94();
    virtual void Method98();
    virtual CVector SetPosition(CVector vPos);
    virtual void Methoda0();
    virtual void Methoda4();
    virtual void Methoda8();
    virtual CVector GetPosition();
};

class CMiniGameSpawner {
public:
    void SpawnShot(int nShotType, int bFlag);
};

class CMiniGameManager {
public:
    int m_nPad0[197];
    unsigned char m_bSlowMotion;
    unsigned char m_nPad315[3];
    int m_nPad318[2];
    float m_fSlowMotionDivisor;
    int m_nPad324[68];
    float m_fScrollSpeed;
    int m_nPad438[4];
    CMiniGameSpawner m_spawner;
};

extern CMiniGameManager* g_pMiniGame;

struct SMiniGameEnemyTemplate {
    int m_nPad0[7];
    int m_nShotType;
};

class CMiniGameEntity {
public:
    int m_nPad0[4];
    CAurObject* m_pObject;
    int m_nPad14[15];
    int m_nFaction;
    int m_nPad54[38];
    SMiniGameEnemyTemplate* m_pTemplate;
    int m_nPadf0;
    float m_fInitialDelay;
    int m_nMaxShots;
    float m_fFireInterval;
    int m_nShotsFired;
    float m_fFireTimer;
    float m_fDelayTimer;

    void UpdateBase(float fDeltaTime);
    void StartDespawn(float fDuration);
    void UpdateEnemy(float fDeltaTime);
};

void CMiniGameEntity::UpdateEnemy(float fDeltaTime) {
    UpdateBase(fDeltaTime);

    if (g_pMiniGame->m_bSlowMotion != 0 && m_nFaction == 1) {
        fDeltaTime /= g_pMiniGame->m_fSlowMotionDivisor;
    }

    CVector vDelta = (CVector(0.0f, 1.0f, 0.0f) * g_pMiniGame->m_fScrollSpeed) * fDeltaTime;
    m_pObject->SetPosition(vDelta + m_pObject->GetPosition());

    if (m_fDelayTimer < m_fInitialDelay) {
        m_fDelayTimer += fDeltaTime;
        return;
    }

    m_fFireTimer += fDeltaTime;
    if (m_fFireTimer >= m_fFireInterval) {
        if (m_nShotsFired < m_nMaxShots) {
            m_fFireTimer = 0.0f;
            g_pMiniGame->m_spawner.SpawnShot(m_pTemplate->m_nShotType, 0);
            m_nShotsFired++;
        } else {
            StartDespawn(2.0f);
        }
    }
}
