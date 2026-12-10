// Function: je_game_0041f2c0
// Address:  0x0041f2c0 (394 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:25:07.065Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041f2c0
/*
 * Notes:
 * CCreatureCamera::GetCameraHookPosition (VA 0x0041f2c0, 394 bytes, BioWare_GameLogic.cpp) computes the world-space camera anchor position for a creature by sampling the model's `"camerahook"` node and offsetting it 0.25 units along the model's forward facing axis.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CCreatureCamera` controller (`m_pModel` at +0x38, `m_pAnchor` at +0x3C, `m_bSyncTrackingNode` flag at +0x50).
 * - Hidden sret `CVec3*` (stack +0x04) and `unusedParam` (stack +0x08, `ret 0x8`).
 * - `CAuraModel` virtual slots: `GetPosition` (+0xAC), `GetOrientation` (+0xB0), `GetHookTransform` (+0xE4).
 * - `CCameraAnchor::GetTrackingNode` (vtable +0x180) returning `CAuraNode*` (`SetPosition` at vtable +0x40).
 * 
 * Algorithm & Side Effects:
 * 1. Default-initializes `vDir`, `vHookPos`, and identity quaternion `qHookOri` (`w=1, x=y=z=0`), then calls `m_pModel->GetHookTransform("camerahook", &vHookPos, &qHookOri)`.
 * 2. Queries `m_pModel->GetOrientation()` and extracts its Y-axis forward vector `((y*x - z*w)*2, 1 - (z*z + x*x)*2, (y*z + x*w)*2)`.
 * 3. Normalizes `vDir` (0x5c0a70), scales it by `0.25f` (0x5c0c90), and adds `vHookPos` via `operator+=`.
 * 4. If `m_bSyncTrackingNode` is set and `m_pAnchor->GetTrackingNode()` is non-null, syncs that tracking node's position to `m_pModel->GetPosition()`.
 * 5. Returns `vDir` by value.
 * 
 * Modding & Codegen Notes:
 * Adjusting the `0.25f` forward offset or hook name `"camerahook"` lets camera mods shift third-person/dialogue framing. Calling `GetForward()` directly on the temporary quaternion return value and using `CVec3::operator+=` matches MSVC 7.1's exact stack slot layout and x87 operand order.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void Normalize();
    void Scale(float fScale);

    void operator+=(const CVec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
    }
};

struct CQuat {
    float w, x, y, z;

    CQuat() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }

    CVec3 GetForward() const {
        float fx = (y * x - z * w) * 2.0f;
        float fy = 1.0f - (z * z + x * x) * 2.0f;
        float fz = (y * z + x * w) * 2.0f;
        return CVec3(fx, fy, fz);
    }
};

class CAuraNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void SetPosition(CVec3 vPos);
};

class CAuraModel {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8();
    virtual CVec3 GetPosition();
    virtual CQuat GetOrientation();
    virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0();
    virtual void GetHookTransform(const char* szHookName, CVec3* pPos, CQuat* pOri);
};

class CCameraAnchor {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void VF0(); virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C();
    virtual void V130(); virtual void V134(); virtual void V138(); virtual void V13C();
    virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C();
    virtual void V160(); virtual void V164(); virtual void V168(); virtual void V16C();
    virtual void V170(); virtual void V174(); virtual void V178(); virtual void V17C();
    virtual CAuraNode* GetTrackingNode();
};

class CCreatureCamera {
public:
    unsigned char m_pad00[0x38];
    CAuraModel* m_pModel;
    CCameraAnchor* m_pAnchor;
    unsigned char m_pad40[0x10];
    int m_bSyncTrackingNode;

    CVec3 GetCameraHookPosition(int unusedParam);
};

CVec3 CCreatureCamera::GetCameraHookPosition(int unusedParam) {
    CVec3 vDir;
    CVec3 vHookPos;
    CQuat qHookOri;
    m_pModel->GetHookTransform("camerahook", &vHookPos, &qHookOri);
    vDir = m_pModel->GetOrientation().GetForward();
    vDir.Normalize();
    vDir.Scale(0.25f);
    vDir += vHookPos;
    if (m_bSyncTrackingNode && m_pAnchor->GetTrackingNode()) {
        CAuraNode* pNode = m_pAnchor->GetTrackingNode();
        pNode->SetPosition(m_pModel->GetPosition());
    }
    return vDir;
}
