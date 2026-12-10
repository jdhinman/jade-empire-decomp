// Function: je_game_0068cfd0
// Address:  0x0068cfd0 (1593 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:01:17.632Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068cfd0
/*
 * Notes:
 * CMiniGameBoss::Update(float fDeltaTime) (0x0068cfd0, 1,593 bytes) drives the orbital boss encounter logic for the dragonfly shooting minigame in Jade Empire: Special Edition.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CMiniGameBoss*, inherits CMiniGameBase): +0x168..+0x178 m_pSpirits[5] (CMiniGameEntity*[5]), +0x17c m_fTargetSpeed, +0x180 m_fBaseSpeed, +0x184 m_fCurSpeed, +0x188 m_fCurAngle, +0x18c m_fAngleStep, +0x194 m_fSpawnTimer, +0x198 m_nSpawnedCount, +0x19c m_bSpecialPhase, +0x19d m_bFiredWave, +0x19e m_bPreEndPlayed, +0x1a0 m_fPhaseTimer; vtable +0x30 SpawnProjectile(int, CMiniGameEntity*).
 * - CMiniGameEntity*: +0x04 m_nState (1, 2, or 4 indicates active spirit), +0x10 m_pRenderNode (vtable +0x18 PlayAnim, +0x9c SetPosition, +0xa0 SetOrientation), +0x15c m_fOrbitRadius (40.0f = 0x42200000 at outer orbit), +0x160 m_bActive; vtable +0x1c Spawn(), +0x28 OnPreEnd().
 * - g_pSoundManager (0x76c92c): plays "mg_spiritspawn" via SEH-managed CExoString.
 * 
 * Algorithm & Modding Notes:
 * Calls base update, ramps m_fCurSpeed toward m_fTargetSpeed (+100*dt accelerating, exponential decay decelerating), advances m_fCurAngle, and updates all 5 spirit positions by rotating (0, -m_fOrbitRadius, 0) around the Z axis by (i * m_fAngleStep + m_fCurAngle) * (pi/180) and adding GetPosition(). During m_bSpecialPhase, fires projectile type 0x21 at t > 5.0s, triggers "preend" animation and OnPreEnd() at t > 5.8s for active outer-orbit spirits (radius 40.0f), and resets all 5 spirits and phase flags at t > 8.0s. Outside special phase, sets m_fTargetSpeed = 610 - 112 * m_nSpawnedCount and spawns one inactive spirit every 2.0s while slowing speed by 80 and playing "mg_spiritspawn".
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(CVector vAxis, float fAngle);

    __forceinline CVector RotateVector(const CVector& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float xw = x * w;
        float yz = z * y;
        float yw = y * w;
        float zw = z * w;

        return CVector(
            2.0f * ((xy - zw) * v.y - (zz + yy) * v.x + (yw + xz) * v.z) + v.x,
            2.0f * ((zw + xy) * v.x - (zz + xx) * v.y + (yz - xw) * v.z) + v.y,
            2.0f * ((xz - yw) * v.x - (yy + xx) * v.z + (yz + xw) * v.y) + v.z);
    }
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* szText);
    ~CExoString();
};

struct CSoundManager {
    void PlaySound(const CExoString& sName, int nArg);
};

extern CSoundManager* g_pSoundManager;

struct CRenderNode {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14();
    virtual void PlayAnim(const char* szAnim, float fSpeed, int bLoop, int nArg4, float fBlend, int nArg6); // +0x18
    virtual void V1C(); virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98();
    virtual CVector SetPosition(CVector vPos); // +0x9c
    virtual CQuaternion SetOrientation(CQuaternion qOrient); // +0xa0
};

struct CMiniGameEntity {
    int m_nState;                 // +0x04
    unsigned char m_pad08[0x8];
    CRenderNode* m_pRenderNode;   // +0x10
    unsigned char m_pad14[0x148];
    union { float m_fOrbitRadius; unsigned int m_uOrbitRadiusBits; }; // +0x15c
    unsigned char m_bActive;      // +0x160

    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18();
    virtual void Spawn(); // +0x1c
    virtual void V20(); virtual void V24();
    virtual void OnPreEnd(); // +0x28
    inline void SetPosition(CVector vPos) { m_pRenderNode->SetPosition(vPos); }
    inline bool IsAlive() const { return m_nState == 1 || m_nState == 2 || m_nState == 4; }
};

struct CMiniGameBase {
    virtual void B00(); virtual void B04(); virtual void B08(); virtual void B0C();
    virtual void B10(); virtual void B14(); virtual void B18(); virtual void B1C();
    virtual void B20(); virtual void B24(); virtual void B28(); virtual void B2C();
    virtual CMiniGameEntity* SpawnProjectile(int nType, CMiniGameEntity* pSource); // +0x30

    void UpdateBase(float fDeltaTime);
    CVector GetPosition();
};

struct CMiniGameBoss : public CMiniGameBase {
    unsigned char m_pad04[0x164];
    CMiniGameEntity* m_pSpirits[5]; // +0x168 .. +0x178
    float m_fTargetSpeed;           // +0x17c
    float m_fBaseSpeed;             // +0x180
    float m_fCurSpeed;              // +0x184
    float m_fCurAngle;              // +0x188
    float m_fAngleStep;             // +0x18c
    unsigned char m_pad190[0x4];
    float m_fSpawnTimer;            // +0x194
    int m_nSpawnedCount;            // +0x198
    unsigned char m_bSpecialPhase;  // +0x19c
    unsigned char m_bFiredWave;     // +0x19d
    unsigned char m_bPreEndPlayed;  // +0x19e
    unsigned char m_pad19f;
    float m_fPhaseTimer;            // +0x1a0


    void Update(float fDeltaTime);
};

void CMiniGameBoss::Update(float fDeltaTime)
{
    UpdateBase(fDeltaTime);

    if (m_fCurSpeed < m_fTargetSpeed) {
        m_fCurSpeed += fDeltaTime * 100.0f;
    } else if (m_fCurSpeed > m_fTargetSpeed) {
        m_fCurSpeed -= (m_fCurSpeed - m_fTargetSpeed) * fDeltaTime;
    }
    m_fCurAngle += fDeltaTime * m_fCurSpeed;

    int i = 0;
    CVector vOffset(0.0f, 0.0f, 0.0f);
    CVector vAxis(0.0f, 0.0f, 1.0f);
    for (; i < 5; i++) {
        vOffset.y = -m_pSpirits[i]->m_fOrbitRadius;
        CQuaternion qRot(vAxis, ((float)i * m_fAngleStep + m_fCurAngle) * 0.017453292f);
        CVector vRotated = qRot.RotateVector(vOffset);
        m_pSpirits[i]->SetPosition(vRotated + GetPosition());
    }

    if (m_bSpecialPhase) {
        m_fPhaseTimer += fDeltaTime;
        if (m_fPhaseTimer > 5.0f && !m_bFiredWave) {
            m_bFiredWave = 1;
            for (int i = 0; i < 5; i++) {
                m_pSpirits[i]->m_bActive = 0;
                CMiniGameEntity* pSpirit = m_pSpirits[i];
                if (pSpirit->m_uOrbitRadiusBits == 0x42200000 &&
                    (pSpirit->m_nState == 1 || pSpirit->m_nState == 2 || pSpirit->m_nState == 4)) {
                    CQuaternion qDir(CVector(0.0f, 0.0f, 1.0f), ((float)i * m_fAngleStep + m_fCurAngle + 180.0f) * 0.017453292f);
                    CMiniGameEntity* pProj = SpawnProjectile(0x21, m_pSpirits[i]);
                    if (pProj) {
                        pProj->m_pRenderNode->SetOrientation(qDir);
                    }
                }
            }
        }
        if (m_fPhaseTimer > 5.8f && !m_bPreEndPlayed) {
            m_bPreEndPlayed = 1;
            for (int i = 0; i < 5; i++) {
                CMiniGameEntity* pSpirit = m_pSpirits[i];
                if (pSpirit->m_uOrbitRadiusBits == 0x42200000 &&
                    (pSpirit->m_nState == 1 || pSpirit->m_nState == 2 || pSpirit->m_nState == 4)) {
                    pSpirit->m_pRenderNode->PlayAnim("preend", 1.0f, 1, 0, -1.0f, 0);
                    m_pSpirits[i]->OnPreEnd();
                }
            }
        }
        if (m_fPhaseTimer > 8.0f) {
            for (int i = 0; i < 5; i++) {
                m_pSpirits[i]->m_bActive = 1;
            }
            m_fTargetSpeed = m_fBaseSpeed;
            m_bSpecialPhase = 0;
            m_bFiredWave = 0;
            m_bPreEndPlayed = 0;
        }
    } else {
        m_fTargetSpeed = 610.0f - (float)m_nSpawnedCount * 112.0f;
        m_fSpawnTimer += fDeltaTime;
        if (m_fSpawnTimer > 2.0f) {
            m_fSpawnTimer = 0.0f;
            for (int i = 0; i < 5; i++) {
                if (!m_pSpirits[i]->IsAlive()) {
                    m_pSpirits[i]->Spawn();
                    m_fTargetSpeed -= 80.0f;
                    m_nSpawnedCount++;
                    CExoString sSound("mg_spiritspawn");
                    g_pSoundManager->PlaySound(sSound, -1);
                    break;
                }
            }
        }
    }
}
