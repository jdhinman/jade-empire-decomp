// Function: je_game_00686900
// Address:  0x00686900 (480 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:49:35.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686900
/*
 * Notes:
 * CProjectileMover::Update(float fDeltaTime) integrates projectile position in the Jade Empire shooter mini-game, supporting slow-motion scaling and optional background-scroll velocity coupling. It first calls CMoverBase::Update(fDeltaTime). If g_pGameSettings->m_bSlowMotion (+0x314) is non-zero and m_nTeam (+0x50) equals 1, it divides fDeltaTime by g_pGameSettings->m_fSlowMoDivisor (+0x320). When m_nState (+0x04) is 1, 2, or 4, it computes the projectile displacement m_vDirection * fDeltaTime * m_fSpeed (m_vDirection at +0x40, m_fSpeed at +0x08). If m_bAddScrollVelocity (+0xe4) is set, it also adds Vector(0.0f, 1.0f, 0.0f) * g_pGameSettings->m_fScrollSpeed * fDeltaTime (m_fScrollSpeed at +0x434) before applying the sum to m_pEntity->GetPosition() (+0x10, vtable +0xac) and writing back via m_pEntity->SetPosition (vtable +0x9c). Otherwise it applies only the directional displacement. Inlined Vector::operator+ and operator* reproduce the exact 75 x87 FPU instructions and 0x3c-byte stack frame under MSVC 7.1.
 */

struct Vector {
    float x;
    float y;
    float z;

    inline Vector() {}
    inline Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    inline Vector operator+(const Vector& rhs) const {
        return Vector(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    inline Vector operator*(float s) const {
        return Vector(x * s, y * s, z * s);
    }
};

struct CGameSettings {
    unsigned char m_pad00[0x314];
    unsigned char m_bSlowMotion;
    unsigned char m_pad315[0x0b];
    float m_fSlowMoDivisor;
    unsigned char m_pad324[0x110];
    float m_fScrollSpeed;
};

extern CGameSettings* g_pGameSettings;

class CGameEntity {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38();
    virtual Vector SetPosition(Vector vPos);
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42();
    virtual Vector GetPosition();
};

class CMoverBase {
public:
    void Update(float fDeltaTime);
};

class CProjectileMover : public CMoverBase {
public:
    unsigned char m_pad00[0x04];
    int m_nState;
    float m_fSpeed;
    unsigned char m_pad0c[0x04];
    CGameEntity* m_pEntity;
    unsigned char m_pad14[0x2c];
    Vector m_vDirection;
    unsigned char m_pad4c[0x04];
    int m_nTeam;
    unsigned char m_pad54[0x90];
    unsigned char m_bAddScrollVelocity;

    void Update(float fDeltaTime);
};

void CProjectileMover::Update(float fDeltaTime) {
    CMoverBase::Update(fDeltaTime);
    if (g_pGameSettings->m_bSlowMotion && m_nTeam == 1) {
        fDeltaTime /= g_pGameSettings->m_fSlowMoDivisor;
    }
    if (m_nState == 1 || m_nState == 2 || m_nState == 4) {
        if (m_bAddScrollVelocity) {
            Vector vScroll = Vector(0.0f, 1.0f, 0.0f) * g_pGameSettings->m_fScrollSpeed * fDeltaTime;
            Vector vMove = m_vDirection * fDeltaTime * m_fSpeed;
            m_pEntity->SetPosition(m_pEntity->GetPosition() + vMove + vScroll);
        } else {
            Vector vMove = m_vDirection * fDeltaTime * m_fSpeed;
            m_pEntity->SetPosition(m_pEntity->GetPosition() + vMove);
        }
    }
}
