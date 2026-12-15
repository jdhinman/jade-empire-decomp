// Function: je_game_004215a0
// Address:  0x004215a0 (1318 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:44:24.988Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004215a0
/*
 * Notes:
 * CClientCamera::UpdateOrbitCamera (0x004215a0, 1,318 bytes) updates the third-person orbit camera state and target world position each frame.
 * 
 * Signature and Parameters:
 * - void __thiscall CClientCamera::UpdateOrbitCamera(float fYawDelta, float fPitchDelta)
 * - fYawDelta (+0x04): yaw rotation increment subtracted from m_fOrbitYaw when orbit mode is active (wrapped to [-180, 180] degrees).
 * - fPitchDelta (+0x08): unused in this build (stack cleaned via ret 0x8).
 * 
 * Key Struct Offsets and Subsystems:
 * - g_pClientApp (CClientApp*): +0x3C m_bFlag3C (camera lock/gameplay flag), +0xA0 m_pCameraMgr (CCameraManager* providing GetActiveState()), +0xB4 m_pGuiManager (CGuiManager* with virtual GetActivePanel() at vtable +0x00).
 * - CClientCameraState: +0x44 m_vPosition (CVector anchor position), +0x994 m_bFlag994 (forces orbit mode when non-zero).
 * - CClientCamera: +0x38 m_pCameraNode (CCameraSceneNode* with virtual GetPosition() at vtable +0xAC), +0x94 m_fOrbitDistance, +0xBC m_fOrbitWeight (blend weight clamped to [1.0, 15.0]), +0xC0 m_fOrbitYaw, +0xE0 m_bOrbitActive, +0x100 m_vOrbitPos (computed CVector).
 * 
 * Algorithm and Edge Cases:
 * - Checks if the active GUI panel matches one of four panel types (0x51, 0x67, 0x4C, 0x07) via CGuiPanel::IsPanelType.
 * - When orbit is inactive (!m_bFlag994 && (!m_bFlag3C || bAllowOrbit)): if m_fOrbitWeight > 1.0f, keeps m_bOrbitActive = 1, recomputes m_vOrbitPos using QuaternionFromEuler(&qRot, m_fOrbitYaw, 0, 0), rotates g_vForwardAxis, scales by m_fOrbitDistance, subtracts from active state position, sets Z to GetGroundHeight(m_pCameraNode->GetPosition()) + 2.0f, and decrements m_fOrbitWeight by 1.0f (clamped to >= 1.0f). Otherwise clears m_bOrbitActive = 0.
 * - When orbit is active: sets m_bOrbitActive = 1, updates and wraps m_fOrbitYaw, computes m_vOrbitPos identically, and increments m_fOrbitWeight by 1.0f (clamped to <= 15.0f).
 * 
 * Compiler Codegen Notes:
 * - CQuaternion::RotateVector is force-inlined in both branches with a fast-path identity check (w == 1.0f || w == -1.0f); dead-store elimination removes the unused Z component of the rotated direction while keeping all 9 intermediate quaternion products in the 0x38-byte stack frame.
 * - CGuiManager::IsActivePanelType inline wrapper emits the virtual GetActivePanel() call prior to pushing the panel type constant, matching exact instruction ordering.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    __forceinline CVector operator*(float s) const { return CVector(x * s, y * s, z * s); }
    __forceinline CVector operator-(const CVector& o) const { return CVector(x - o.x, y - o.y, z - o.z); }
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    __forceinline CVector RotateVector(const CVector& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float wx = x * w;
        float yz = z * y;
        float wy = y * w;
        float wz = z * w;

        return CVector(
            (((xy - wz) * v.y - (zz + yy) * v.x + (xz + wy) * v.z) * 2.0f) + v.x,
            (((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) * 2.0f) + v.y,
            (((xz - wy) * v.x - (yy + xx) * v.z + (wx + yz) * v.y) * 2.0f) + v.z
        );
    }
};

extern void QuaternionFromEuler(CQuaternion* pOut, float fYaw, float fPitch, float fRoll);
extern CVector g_vForwardAxis;

class CGuiPanel {
public:
    int IsPanelType(int nPanelType);
};

class CGuiManager {
public:
    virtual CGuiPanel* GetActivePanel();
    int IsActivePanelType(int nPanelType) {
        CGuiPanel* pPanel = GetActivePanel();
        return pPanel->IsPanelType(nPanelType);
    }
};

class CClientCameraState {
public:
    unsigned char m_pad000[0x44];
    CVector m_vPosition;
    unsigned char m_pad050[0x944];
    int m_bFlag994;
};

class CCameraManager {
public:
    CClientCameraState* GetActiveState();
};

class CClientApp {
public:
    unsigned char m_pad00[0x3C];
    int m_bFlag3C;
    unsigned char m_pad40[0x60];
    CCameraManager* m_pCameraMgr;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CClientApp* g_pClientApp;

class CCameraSceneNode {
public:
    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void Vfn03();
    virtual void Vfn04();
    virtual void Vfn05();
    virtual void Vfn06();
    virtual void Vfn07();
    virtual void Vfn08();
    virtual void Vfn09();
    virtual void Vfn10();
    virtual void Vfn11();
    virtual void Vfn12();
    virtual void Vfn13();
    virtual void Vfn14();
    virtual void Vfn15();
    virtual void Vfn16();
    virtual void Vfn17();
    virtual void Vfn18();
    virtual void Vfn19();
    virtual void Vfn20();
    virtual void Vfn21();
    virtual void Vfn22();
    virtual void Vfn23();
    virtual void Vfn24();
    virtual void Vfn25();
    virtual void Vfn26();
    virtual void Vfn27();
    virtual void Vfn28();
    virtual void Vfn29();
    virtual void Vfn30();
    virtual void Vfn31();
    virtual void Vfn32();
    virtual void Vfn33();
    virtual void Vfn34();
    virtual void Vfn35();
    virtual void Vfn36();
    virtual void Vfn37();
    virtual void Vfn38();
    virtual void Vfn39();
    virtual void Vfn40();
    virtual void Vfn41();
    virtual void Vfn42();
    virtual CVector GetPosition();
};

class CClientCamera {
public:
    unsigned char m_pad00[0x38];
    CCameraSceneNode* m_pCameraNode;
    unsigned char m_pad3C[0x58];
    float m_fOrbitDistance;
    unsigned char m_pad98[0x24];
    float m_fOrbitWeight;
    float m_fOrbitYaw;
    unsigned char m_padC4[0x1C];
    int m_bOrbitActive;
    unsigned char m_padE4[0x1C];
    CVector m_vOrbitPos;

    float GetGroundHeight(const CVector& vPos);
    void UpdateOrbitCamera(float fYawDelta, float fPitchDelta);
};

void CClientCamera::UpdateOrbitCamera(float fYawDelta, float fPitchDelta) {
    int bAllowOrbit;
    if (g_pClientApp &&
        g_pClientApp->GetGuiManager() &&
        g_pClientApp->GetGuiManager()->GetActivePanel() &&
        (g_pClientApp->GetGuiManager()->IsActivePanelType(0x51) ||
         g_pClientApp->GetGuiManager()->IsActivePanelType(0x67) ||
         g_pClientApp->GetGuiManager()->IsActivePanelType(0x4C) ||
         g_pClientApp->GetGuiManager()->IsActivePanelType(0x07))) {
        bAllowOrbit = 1;
    } else {
        bAllowOrbit = 0;
    }

    if (!g_pClientApp->m_pCameraMgr->GetActiveState()->m_bFlag994 &&
        (!g_pClientApp->m_bFlag3C || bAllowOrbit)) {
        if (m_fOrbitWeight > 1.0f) {
            m_bOrbitActive = 1;
            CQuaternion qRot;
            QuaternionFromEuler(&qRot, m_fOrbitYaw, 0.0f, 0.0f);
            CVector vOff = qRot.RotateVector(g_vForwardAxis) * m_fOrbitDistance;
            CVector vPos = g_pClientApp->m_pCameraMgr->GetActiveState()->m_vPosition - vOff;
            float fZ = GetGroundHeight(m_pCameraNode->GetPosition());
            vPos.z = fZ + 2.0f;
            m_vOrbitPos = vPos;

            m_fOrbitWeight -= 1.0f;
            if (m_fOrbitWeight < 1.0f) {
                m_fOrbitWeight = 1.0f;
            }
        } else {
            m_bOrbitActive = 0;
        }
    } else {
        m_bOrbitActive = 1;
        m_fOrbitYaw -= fYawDelta;
        if (m_fOrbitYaw > 180.0f) {
            m_fOrbitYaw -= 360.0f;
        } else if (m_fOrbitYaw < -180.0f) {
            m_fOrbitYaw += 360.0f;
        }

        CQuaternion qRot;
        QuaternionFromEuler(&qRot, m_fOrbitYaw, 0.0f, 0.0f);
        CVector vOff = qRot.RotateVector(g_vForwardAxis) * m_fOrbitDistance;
        CVector vPos = g_pClientApp->m_pCameraMgr->GetActiveState()->m_vPosition - vOff;
        float fZ = GetGroundHeight(m_pCameraNode->GetPosition());
        vPos.z = fZ + 2.0f;
        m_vOrbitPos = vPos;

        m_fOrbitWeight += 1.0f;
        if (m_fOrbitWeight > 15.0f) {
            m_fOrbitWeight = 15.0f;
        }
    }
}
