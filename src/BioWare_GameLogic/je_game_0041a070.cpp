// Function: je_game_0041a070
// Address:  0x0041a070 (496 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:59:54.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041a070
/*
 * Notes:
 * CCameraTransition::BeginMoveToObject(CObjectId targetId, float fStopDist, float fDuration, int bInterrupt, int nEaseMode) initiates a camera move toward a game object, either snapping immediately or setting up a linear/quadratic-eased transition. It stores targetId into m_TargetId (+0x3c), looks up the object via g_pGameApp->m_pWorld->GetObjectById(m_TargetId) (+0xa0), and returns false if null or !IsValidTarget() (vtable +0x5c). It computes m_vTargetPos (+0x8c) via ComputeTargetPos(pObj, 0, 0). If fDuration <= 0.0f, it immediately calls m_pCamera->SetPosition(m_vTargetPos) (+0x38, vtable +0x20) and returns true. Otherwise it measures distance to m_pCamera->GetPosition() (vtable +0x28), stores m_nEaseMode (+0xa0), m_fDuration (+0xa4), m_fRemaining (+0xa8), m_vEndPos (+0xb4), and m_vStartPos (+0xc0). For linear mode (0), it sets m_fAccel = 0 and m_fVelocity = (fDist - fStopDist) / fDuration; for eased mode, it sets m_fVelocity = 0 and m_fAccel = (dist - fStopDist) / (fDuration * fDuration * 0.25f). When bInterrupt is non-zero it calls ClearStateFlag(0x400), saves m_nPrevFlags (+0xcc) = m_nFlags (+0xd0), sets bit 0x400, and returns true.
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

struct CObjectId {
    unsigned int m_nBits;
};

class CNWSObject {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22();
    virtual int IsValidTarget();
};

class CWorldManager {
public:
    CNWSObject* GetObjectById(const CObjectId& id);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CCamera {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual Vector SetPosition(Vector vPos);
    virtual void VFunc09();
    virtual Vector GetPosition();
};

class CCameraTransition {
public:
    unsigned char m_pad00[0x38];
    CCamera* m_pCamera;
    CObjectId m_TargetId;
    unsigned char m_pad40[0x4c];
    Vector m_vTargetPos;
    unsigned char m_pad98[0x08];
    int m_nEaseMode;
    float m_fDuration;
    float m_fRemaining;
    float m_fAccel;
    float m_fVelocity;
    Vector m_vEndPos;
    Vector m_vStartPos;
    unsigned int m_nPrevFlags;
    unsigned int m_nFlags;

    Vector ComputeTargetPos(CNWSObject* pObj, int nArg2, int nArg3);
    void ClearStateFlag(unsigned int nFlag);
    bool BeginMoveToObject(CObjectId targetId, float fStopDist, float fDuration, int bInterrupt, int nEaseMode);
};

bool CCameraTransition::BeginMoveToObject(CObjectId targetId, float fStopDist, float fDuration, int bInterrupt, int nEaseMode) {
    m_TargetId = targetId;
    CNWSObject* pObj = g_pGameApp->m_pWorld->GetObjectById(m_TargetId);
    if (!pObj || !pObj->IsValidTarget()) {
        return false;
    }

    m_vTargetPos = ComputeTargetPos(pObj, 0, 0);
    if (fDuration <= 0.0f) {
        m_pCamera->SetPosition(m_vTargetPos);
        return true;
    }

    float fDist = VectorLength(&(m_pCamera->GetPosition() - m_vTargetPos));
    m_nEaseMode = nEaseMode;
    m_fDuration = fDuration;
    m_fRemaining = fDuration;
    m_vEndPos = m_vTargetPos;
    m_vStartPos = m_pCamera->GetPosition();

    if (m_nEaseMode == 0) {
        m_fAccel = 0.0f;
        m_fVelocity = (fDist - fStopDist) / fDuration;
    } else {
        m_fVelocity = 0.0f;
        m_fAccel = (VectorLength(&(m_vEndPos - m_pCamera->GetPosition())) - fStopDist) / (fDuration * fDuration * 0.25f);
    }

    if (bInterrupt) {
        ClearStateFlag(0x400);
    }
    m_nPrevFlags = m_nFlags;
    m_nFlags |= 0x400;
    return true;
}
