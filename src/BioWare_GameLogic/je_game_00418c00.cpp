// Function: je_game_00418c00
// Address:  0x00418c00 (351 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:33:04.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418c00
/*
 * Notes:
 * CCameraController::SetOrbitTarget configures the camera controller to orbit a specified game object at a given horizontal distance, computing a lateral offset vector perpendicular to the current camera-to-target sightline and world Z-up.
 * 
 * Signature & Parameters:
 * - this (ECX): CCameraController* with CAurCamera* m_pCamera (+0x38), CObjectId m_idTarget1 (+0x40), CObjectId m_idTarget2 (+0x44), float m_fOrbitDistance (+0x68), CVector m_vTargetPos (+0x6c), CVector m_vOrbitOffset (+0x78), state counters m_nField98/9c (+0x98/+0x9c), m_nPrevFlags (+0xcc), and m_nFlags (+0xd0).
 * - idTarget (esp+0x04): CObjectId passed by value identifying the target object.
 * - fDistance (esp+0x08): float desired orbit radius.
 * 
 * Algorithm & Side Effects:
 * 1. Resolves pTarget via g_pAppManager->GetServerInternal()->GetObjectById(idTarget), sets m_idTarget1 = idTarget, resets m_idTarget2 = g_InvalidObjectId, and zeroes m_nField98/9c.
 * 2. If pTarget and its position (&GetTransform()->m_vPos) are non-null:
 *    - Computes vDiff = m_pCamera->GetPosition() - *pTarget->GetPosition().
 *    - Sets m_vOrbitOffset = AurCrossProduct(AurNormalizeVector(vDiff), CVector(0, 0, 1)), then normalizes and scales it by fDistance.
 *    - Copies *pTarget->GetPosition() into m_vTargetPos, snapshots m_nPrevFlags = m_nFlags, sets flag bit 0x2000 on m_nFlags, and stores m_fOrbitDistance = fDistance.
 * 3. Always returns false.
 * 
 * Codegen Details:
 * Evaluating CVector vDiff as a separate local allows the CVector(0, 0, 1) temporary to reuse vCamPos's stack slot (shrinking the frame to 0x30 bytes), and the inline CAppManager::GetServerInternal() getter aligns the prologue eax/ecx/edx register phase to 100%.
 */

struct CObjectId {
    unsigned long m_nId;
};

extern CObjectId g_InvalidObjectId;

struct CVector {
    float x, y, z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }

    CVector operator*(float s) const {
        return CVector(s * x, s * y, s * z);
    }
};

extern "C" {
    CVector AurNormalizeVector(const CVector& v);
    CVector AurCrossProduct(const CVector& a, const CVector& b);
}

struct STransform {
    int m_nPad0;
    CVector m_vPos;
};

class CGameObject {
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
    virtual STransform* GetTransform();

    CVector* GetPosition() { return &GetTransform()->m_vPos; }
};

class CServerExoAppInternal {
public:
    CGameObject* GetObjectById(const CObjectId& id);
};

class CAppManager {
public:
    int m_nPad0[40];
    CServerExoAppInternal* m_pServerInternal;
    CServerExoAppInternal* GetServerInternal() { return m_pServerInternal; }
};

extern CAppManager* g_pAppManager;

class CAurCamera {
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
    virtual CVector GetPosition();
};

class CCameraController {
public:
    int m_nPad0[14];
    CAurCamera* m_pCamera;
    int m_nPad3c;
    CObjectId m_idTarget1;
    CObjectId m_idTarget2;
    int m_nPad48[8];
    float m_fOrbitDistance;
    CVector m_vTargetPos;
    CVector m_vOrbitOffset;
    int m_nPad84[5];
    int m_nField98;
    int m_nField9c;
    int m_nPada0[11];
    unsigned int m_nPrevFlags;
    unsigned int m_nFlags;

    bool SetOrbitTarget(CObjectId idTarget, float fDistance);
};

bool CCameraController::SetOrbitTarget(CObjectId idTarget, float fDistance) {
    CGameObject* pTarget = g_pAppManager->GetServerInternal()->GetObjectById(idTarget);
    m_idTarget1 = idTarget;
    m_idTarget2 = g_InvalidObjectId;
    m_nField98 = 0;
    m_nField9c = 0;

    if (pTarget != 0 && pTarget->GetPosition() != 0) {
        CVector vDiff = m_pCamera->GetPosition() - *pTarget->GetPosition();
        m_vOrbitOffset = AurCrossProduct(
            AurNormalizeVector(vDiff),
            CVector(0.0f, 0.0f, 1.0f));
        m_vOrbitOffset = AurNormalizeVector(m_vOrbitOffset) * fDistance;
        m_vTargetPos = *pTarget->GetPosition();
        m_nPrevFlags = m_nFlags;
        m_nFlags |= 0x2000;
        m_fOrbitDistance = fDistance;
    }

    return false;
}
