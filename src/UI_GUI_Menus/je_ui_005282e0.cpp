// Function: je_ui_005282e0
// Address:  0x005282e0 (230 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:35:31.716Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005282e0
/*
 * Notes:
 * CUICameraView::LookAtTarget(CVector3 vTarget, float fHeightOffset, const CVector3* pCameraPos) (0x005282e0, 230 bytes) positions and orients a UI 3D preview camera node to aim at a target point shifted vertically by fHeightOffset in UI_GUI_Menus.cpp.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CUICameraView instance holding CCameraNode* m_pCameraNode at +0x60.
 *   - CCameraNode vtable: +0x20 SetPosition(CVector3) returning CVector3, +0x24 SetOrientation(CQuaternion) returning CQuaternion, +0x28 GetPosition() returning CVector3.
 * - vTarget (stack +0x04..+0x0f, 12-byte CVector3 by value): world-space focus target.
 * - fHeightOffset (stack +0x10, float): vertical Z offset added to vTarget.z.
 * - pCameraPos (stack +0x14, const CVector3*): optional new camera world position; ignored if null.
 * - Math helpers: CVector3::Normalize (0x005c0a70), ComputeYawDegrees (0x005c1480), ComputePitchDegrees (0x005c14a0), and static CQuaternion::FromEuler (0x005c4cc0).
 * 
 * Algorithm & Side Effects:
 * 1. If pCameraPos is non-null, calls m_pCameraNode->SetPosition(*pCameraPos).
 * 2. Increments vTarget.z += fHeightOffset, computes vDir = m_pCameraNode->GetPosition() - vTarget, and normalizes vDir.
 * 3. Computes fYaw = ComputeYawDegrees(&vDir) + 180.0f and fPitch = 90.0f - ComputePitchDegrees(&vDir), builds the orientation quaternion via CQuaternion::FromEuler(fYaw, fPitch, 0.0f), and applies it with m_pCameraNode->SetOrientation.
 * 
 * Codegen Notes:
 * Declaring FromEuler as a static C++ member on CQuaternion (rather than an extern "C" free function) causes MSVC 7.1 to copy the 16-byte quaternion parameter onto the stack via ecx=esp and reload m_pCameraNode from [esi+0x60] before the vcall, matching all 79 instructions and the 0x2c-byte frame identically.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    void Normalize();
};

inline CVector3 operator-(const CVector3& a, const CVector3& b) {
    return CVector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CQuaternion {
    float x;
    float y;
    float z;
    float w;

    static CQuaternion FromEuler(float fYaw, float fPitch, float fRoll);
};

extern "C" float ComputeYawDegrees(const CVector3* pDir);
extern "C" float ComputePitchDegrees(const CVector3* pDir);

class CCameraNode {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual CVector3 SetPosition(CVector3 vPos);
    virtual CQuaternion SetOrientation(CQuaternion qOri);
    virtual CVector3 GetPosition();
};

class CUICameraView {
public:
    uint8_t      m_pad00[0x60];
    CCameraNode* m_pCameraNode;

    void LookAtTarget(CVector3 vTarget, float fHeightOffset, const CVector3* pCameraPos);
};

void CUICameraView::LookAtTarget(CVector3 vTarget, float fHeightOffset, const CVector3* pCameraPos) {
    if (pCameraPos != 0) {
        m_pCameraNode->SetPosition(*pCameraPos);
    }

    vTarget.z += fHeightOffset;
    CVector3 vDir = m_pCameraNode->GetPosition() - vTarget;
    vDir.Normalize();

    float fYaw = ComputeYawDegrees(&vDir) + 180.0f;
    float fPitch = 90.0f - ComputePitchDegrees(&vDir);
    m_pCameraNode->SetOrientation(CQuaternion::FromEuler(fYaw, fPitch, 0.0f));
}
