// Function: je_game_00421d30
// Address:  0x00421d30 (385 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:33:19.365Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00421d30
/*
 * Notes:
 * CCameraHookController::UpdateCamera updates the camera hook position, camera node offset, and area camera clipping each frame in the Jade Empire game camera subsystem.
 * 
 * Parameters: float fDeltaTime (frame delta time).
 * 
 * Key fields on CCameraHookController: m_pTargetModel (+0x38), m_pCameraNode (+0x3C), m_pOverrideHook (+0x40), m_vHookPos (+0x5C, with z at +0x64), m_fHeightOffset (+0x68), m_fLastDelta (+0x78), and m_pArea (+0x8C, with m_bDisablePositionUpdate at +0x180 and m_bClipCamera at +0x184).
 * 
 * Algorithm: initializes local vClipped to (0,0,0). If m_pArea is null or this->UpdateBase(fDeltaTime) returns 0, returns 1. If m_pTargetModel is null, calls m_pCameraNode->SetActive(0, 1) (vtable +0x98) and returns 1. Records m_fLastDelta = fDeltaTime. When m_pOverrideHook is non-null, queries m_pOverrideHook->GetWorldTransform(&m_vHookPos, &qOri) (vtable +0x0C) with an identity quaternion (w=1, x=y=z=0); otherwise fetches the "camerahook" node position via m_pTargetModel->GetNodePosition("camerahook", &vPos, 0) (vtable +0xE4) and stores it in m_vHookPos. Adds m_fHeightOffset to m_vHookPos.z. If !m_pArea->m_bDisablePositionUpdate, computes vOffset via ComputeCameraOffset(&vOffset) and commits it with m_pCameraNode->SetPosition(&vOffset, vOffset) (vtable +0x9C). If m_pArea->m_bClipCamera is set, clips m_vHookPos into vClipped via m_pArea->ClipCameraPosition and copies it back. Finally invokes ApplyCameraTransform() and returns 1.
 * 
 * Compiler codegen details: MSVC 7.1 allocates a 0x1C-byte frame (vClipped at esp+0x1C..0x24 and overlapping scoped locals qOri/vPos/vOffset at esp+0x0C..0x18), hoisting the shared zero-stores at esp+0x10 and esp+0x14 above the m_pOverrideHook branch.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;
};

class CAurModel {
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
    virtual void VE0();
    virtual void GetNodePosition(const char* szNodeName, CVector3* pOutPos, int bFlag);
};

class CAurCameraNode {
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
    virtual void V90(); virtual void V94();
    virtual void SetActive(int bActive, int bFlag);
    virtual void SetPosition(CVector3* pOutPos, CVector3 vPos);
};

class CAurCameraHook {
public:
    virtual void V00(); virtual void V04(); virtual void V08();
    virtual void GetWorldTransform(CVector3* pOutPos, CQuaternion* pOutOri);
};

class CGameArea {
public:
    int m_nPad0[96];
    int m_bDisablePositionUpdate;
    int m_bClipCamera;

    void ClipCameraPosition(CVector3* pInPos, CVector3* pOutPos, int bFlag);
};

class CCameraHookController {
public:
    int m_nPad0[14];
    CAurModel* m_pTargetModel;
    CAurCameraNode* m_pCameraNode;
    CAurCameraHook* m_pOverrideHook;
    int m_nPad44[6];
    CVector3 m_vHookPos;
    float m_fHeightOffset;
    int m_nPad6C[3];
    float m_fLastDelta;
    int m_nPad7C[4];
    CGameArea* m_pArea;

    int UpdateBase(float fDeltaTime);
    void ComputeCameraOffset(CVector3* pOutOffset);
    void ApplyCameraTransform();
    int UpdateCamera(float fDeltaTime);
};

int CCameraHookController::UpdateCamera(float fDeltaTime) {
    CVector3 vClipped;
    vClipped.x = 0.0f;
    vClipped.y = 0.0f;
    vClipped.z = 0.0f;
    if (m_pArea == 0 || UpdateBase(fDeltaTime) == 0) {
        return 1;
    }
    if (m_pTargetModel == 0) {
        m_pCameraNode->SetActive(0, 1);
        return 1;
    }
    m_fLastDelta = fDeltaTime;
    if (m_pOverrideHook != 0) {
        CQuaternion qOri;
        qOri.z = 0.0f;
        qOri.y = 0.0f;
        qOri.x = 0.0f;
        qOri.w = 1.0f;
        m_pOverrideHook->GetWorldTransform(&m_vHookPos, &qOri);
    } else {
        CVector3 vPos;
        vPos.x = 0.0f;
        vPos.y = 0.0f;
        vPos.z = 0.0f;
        m_pTargetModel->GetNodePosition("camerahook", &vPos, 0);
        m_vHookPos = vPos;
    }
    m_vHookPos.z += m_fHeightOffset;
    if (m_pArea->m_bDisablePositionUpdate == 0) {
        CVector3 vOffset;
        vOffset.x = 0.0f;
        vOffset.y = 0.0f;
        vOffset.z = 0.0f;
        ComputeCameraOffset(&vOffset);
        m_pCameraNode->SetPosition(&vOffset, vOffset);
    }
    if (m_pArea->m_bClipCamera != 0) {
        m_pArea->ClipCameraPosition(&m_vHookPos, &vClipped, 0);
        m_vHookPos = vClipped;
    }
    ApplyCameraTransform();
    return 1;
}
