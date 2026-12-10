// Function: je_crt_00503340
// Address:  0x00503340 (308 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:59:50.474Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503340
/*
 * Notes:
 * CVisualEffectManager::SpawnEffectAtTransform (0x00503340, 308 bytes, Engine_Runtime_CRT.cpp) creates a visual effect instance, attaches its render model to the active area's scene, sets its world position and optional Z-axis yaw orientation, and registers the effect with the manager.
 * 
 * Parameters & Key Offsets:
 * - this (CVisualEffectManager*, ecx -> edi): visual effect manager instance (CreateEffect at 0x005022E0, RegisterEffect at 0x0049FF40).
 * - nEffectId (int32_t), nFlags (int32_t): forwarded to CreateEffect.
 * - pPos (const SVector3*): world spawn position passed by value to CEffectModel::SetPosition (vtable +0x9C).
 * - pOrient (const SVector3*): facing direction vector; when x != 0.0f || y != 0.0f, converted to yaw via VectorToYawDegrees (0x005C1480) * (pi/180 = 0.017453292f), turned into a Z-axis SQuaternion via 0x005C3010, and applied via CEffectModel::SetOrientation (vtable +0xA0).
 * - g_pAppManager (0x0076C924): +0xA0 CServerExoApp* -> GetActiveArea (0x004246D0) -> +0x1C8 m_pScene attached via CEffectModel::AttachToScene (vtable +0x8C, layer 3).
 * 
 * Algorithm & Side Effects:
 * 1. Calls CreateEffect(nEffectId, nFlags) and returns 0 if null.
 * 2. Attaches pEffect->m_pModel to the active area's scene on layer 3 and sets its position to *pPos.
 * 3. If pOrient->x != 0.0f || pOrient->y != 0.0f, builds a quaternion rotating around (0, 0, 1) by VectorToYawDegrees(pOrient) * 0.017453292f radians and calls SetOrientation.
 * 4. Calls RegisterEffect(&pReg) and returns 1.
 * 
 * Codegen Details:
 * - Separating pReg = pEffect from pEffect keeps pEffect live in esi across all virtual calls while spilling pReg into the reused arg slot [esp+0x38], and passing VectorToYawDegrees(pOrient) * 0.017453292f directly to SQuaternion reuses the __cdecl argument slot via fstp DWORD PTR [esp].
 */

typedef signed int int32_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct SQuaternion {
    float x;
    float y;
    float z;
    float w;

    SQuaternion(SVector3 vAxis, float fAngle);
};

float VectorToYawDegrees(const SVector3* pVec);

class CEffectModel {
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
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void AttachToScene(void* pScene, int32_t nLayer);
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual SVector3 SetPosition(SVector3 vPos);
    virtual SQuaternion SetOrientation(SQuaternion qRot);
};

class CVisualEffect {
public:
    CEffectModel* m_pModel;
};

class CNWSArea {
public:
    unsigned char m_pad00[0x1C8];
    void* m_pScene;
};

class CServerExoApp {
public:
    CNWSArea* GetActiveArea();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CVisualEffectManager {
public:
    CVisualEffect* CreateEffect(int32_t nEffectId, int32_t nFlags);
    void RegisterEffect(CVisualEffect** ppEffect);
    int32_t SpawnEffectAtTransform(int32_t nEffectId, int32_t nFlags, const SVector3* pPos, const SVector3* pOrient);
};

int32_t CVisualEffectManager::SpawnEffectAtTransform(int32_t nEffectId, int32_t nFlags, const SVector3* pPos, const SVector3* pOrient) {
    CVisualEffect* pEffect = CreateEffect(nEffectId, nFlags);
    CVisualEffect* pReg = pEffect;
    if (!pEffect) {
        return 0;
    }

    CNWSArea* pArea = g_pAppManager->m_pServerExoApp->GetActiveArea();
    pEffect->m_pModel->AttachToScene(pArea->m_pScene, 3);
    pEffect->m_pModel->SetPosition(*pPos);

    if (pOrient->x != 0.0f || pOrient->y != 0.0f) {
        SVector3 vAxis(0.0f, 0.0f, 1.0f);
        SQuaternion qRot(vAxis, VectorToYawDegrees(pOrient) * 0.017453292f);
        pEffect->m_pModel->SetOrientation(qRot);
    }

    RegisterEffect(&pReg);
    return 1;
}
