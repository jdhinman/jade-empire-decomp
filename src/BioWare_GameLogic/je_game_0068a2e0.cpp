// Function: je_game_0068a2e0
// Address:  0x0068a2e0 (461 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:31:15.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a2e0
/*
 * Notes:
 * CShooterEnemy::Update(float fDeltaTime) drives per-frame weapon firing, 3D engine-sound distance culling/playback, and base movement for an enemy unit in the Jade Empire shooter mini-game. It advances m_fPrimaryTimer (+0xe8) and m_fSecondaryTimer (+0xec) by fDeltaTime. For both the primary (+0x18) and secondary (+0x1c) weapon IDs stored in m_pTemplate (+0xe4), if the ID is not -1 and the corresponding timer has reached g_pShooterConfig->m_pWeapons[id].m_fCooldown (g_pShooterConfig +0x20dbc, stride 0x84, cooldown at +0x50), it dispatches virtual FirePrimary() (+0x28) or FireSecondary() (+0x2c) and resets the timer to 0.0f. Next, if m_pTemplate->m_sEngineSound (+0x44) is non-empty, it computes the distance between GetPosition() and g_pGameApp->m_pWorld->m_pCamera->GetPosition(); if > 200.0f it stops m_SoundEmitter (+0xf4), otherwise if both emitter state flags (+0x104, +0x10c) are 0 it stops and starts 3D playback via g_pSoundManager->PlaySound3D. Finally, it updates the emitter's 3D position and calls CMoverBase::Update(fDeltaTime). Passing the temporary (vCamPos - vPos) directly to VectorLength lets MSVC 7.1 reuse the same 12-byte stack temp slot for GetPosition() calls (sub esp, 0x24).
 */

struct Vector {
    float x;
    float y;
    float z;

    inline Vector() {}
    inline Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    inline Vector operator-(const Vector& rhs) const {
        return Vector(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern "C" float VectorLength(const Vector* pVec);

class CExoString {
public:
    unsigned char m_pad00[0x0c];
    int operator!=(const char* szOther) const;
};

struct CWeaponDef {
    unsigned char m_pad00[0x50];
    float m_fCooldown;
    unsigned char m_pad54[0x30];
};

struct CShooterConfig {
    unsigned char m_pad00[0x20dbc];
    CWeaponDef* m_pWeapons;
};

extern CShooterConfig* g_pShooterConfig;

class CCamera {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual Vector GetPosition();
};

struct CWorldManager {
    unsigned char m_pad00[0x124];
    CCamera* m_pCamera;
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CSoundEmitter {
public:
    unsigned char m_pad00[0x10];
    int m_nStateA;
    unsigned char m_pad14[0x04];
    int m_nStateB;

    void Stop(int bImmediate);
    void SetPosition(Vector vPos);
};

class CSoundManager {
public:
    void PlaySound3D(CSoundEmitter* pEmitter, CExoString* pSoundName, Vector vPos, int nFlags);
};

extern CSoundManager* g_pSoundManager;

struct CEnemyTemplate {
    unsigned char m_pad00[0x18];
    int m_nPrimaryWeaponId;
    int m_nSecondaryWeaponId;
    unsigned char m_pad20[0x24];
    CExoString m_sEngineSound;
};

class CMoverBase {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void FirePrimary();
    virtual void FireSecondary();

    Vector GetPosition();
    void Update(float fDeltaTime);
};

class CShooterEnemy : public CMoverBase {
public:
    unsigned char m_pad04[0xe0];
    CEnemyTemplate* m_pTemplate;
    float m_fPrimaryTimer;
    float m_fSecondaryTimer;
    unsigned char m_padf0[0x04];
    CSoundEmitter m_SoundEmitter;

    void Update(float fDeltaTime);
};

void CShooterEnemy::Update(float fDeltaTime) {
    m_fPrimaryTimer += fDeltaTime;
    m_fSecondaryTimer += fDeltaTime;

    if (m_pTemplate->m_nPrimaryWeaponId != -1) {
        if (m_fPrimaryTimer >= g_pShooterConfig->m_pWeapons[m_pTemplate->m_nPrimaryWeaponId].m_fCooldown) {
            FirePrimary();
            m_fPrimaryTimer = 0.0f;
        }
    }

    if (m_pTemplate->m_nSecondaryWeaponId != -1) {
        if (m_fSecondaryTimer >= g_pShooterConfig->m_pWeapons[m_pTemplate->m_nSecondaryWeaponId].m_fCooldown) {
            FireSecondary();
            m_fSecondaryTimer = 0.0f;
        }
    }

    if (m_pTemplate->m_sEngineSound != "") {
        Vector vPos = GetPosition();
        Vector vCamPos = g_pGameApp->m_pWorld->m_pCamera->GetPosition();
        if (VectorLength(&(vCamPos - vPos)) > 200.0f) {
            m_SoundEmitter.Stop(1);
        } else if (m_SoundEmitter.m_nStateB == 0 && m_SoundEmitter.m_nStateA == 0) {
            m_SoundEmitter.Stop(1);
            g_pSoundManager->PlaySound3D(&m_SoundEmitter, &m_pTemplate->m_sEngineSound, GetPosition(), -1);
        }
    }

    m_SoundEmitter.SetPosition(GetPosition());
    CMoverBase::Update(fDeltaTime);
}
