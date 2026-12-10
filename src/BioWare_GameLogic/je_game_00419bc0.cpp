// Function: je_game_00419bc0
// Address:  0x00419bc0 (379 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:00:36.037Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419bc0
/*
 * Notes:
 * CCameraController::LockOnTarget locks the game camera onto a specified target object with optional orientation blending. Parameters: implicit this pointer in ecx (CCameraController*), CObjectId cTargetId, float fBlendDuration, int nAttachPoint, int nModeFlag, and int bClearExisting. The method resolves cTargetId through g_pAppManager->m_pServerExoApp->GetGameObject, unconditionally records m_nTargetId (+0x40), clears m_nSecondaryTargetId (+0x44) to g_nInvalidObjectId, and saves m_nAttachPoint (+0x98) and m_nModeFlag (+0x9c). If the object is null or virtual slot 0x74 (IsTargetable) returns 0, it aborts and returns false. Otherwise it computes the target's world attach point via ComputeTargetWorldPos and aims the controller via AimAtTargetPos. When fBlendDuration <= 0.0f, it immediately snaps m_pCameraNode (+0x38) to m_qTargetOrientation (+0x48) via virtual slot 0x24; otherwise it saves fBlendDuration (+0x84), zeroes m_fBlendElapsed (+0x88), and captures the current camera quaternion into m_qBlendStartOrientation (+0x58) via virtual slot 0x2c. If bClearExisting is non-zero, it clears flag 0x100 before archiving m_nStateFlags (+0xd0) into m_nPrevStateFlags (+0xcc), setting bit 0x100, refreshing m_vLastTargetPos (+0x224), setting m_bTrackingActive (+0x230) to 1, and returning true.
 */

struct CObjectId {
    unsigned int m_nId;
};

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SQuaternion {
    float x;
    float y;
    float z;
    float w;
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual int IsTargetable() = 0;
};

struct CServerExoApp {
    CGameObject* GetGameObject(const CObjectId& cObjectId);
};

struct CAppManager {
    unsigned int m_pad00[40];
    CServerExoApp* m_pServerExoApp;
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;
extern unsigned int g_nInvalidObjectId;

struct CCameraNode {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual SQuaternion SetOrientation(SQuaternion qOrientation) = 0;
    virtual void VFunc28() = 0;
    virtual SQuaternion GetOrientation() = 0;
};

struct CCameraController {
    unsigned int m_pad00[14];
    CCameraNode* m_pCameraNode;
    unsigned int m_pad3C;
    unsigned int m_nTargetId;
    unsigned int m_nSecondaryTargetId;
    SQuaternion m_qTargetOrientation;
    SQuaternion m_qBlendStartOrientation;
    unsigned int m_pad68[7];
    float m_fBlendDuration;
    float m_fBlendElapsed;
    unsigned int m_pad8C[3];
    int m_nAttachPoint;
    int m_nModeFlag;
    unsigned int m_padA0[11];
    unsigned int m_nPrevStateFlags;
    unsigned int m_nStateFlags;
    unsigned int m_padD4[84];
    SVector3 m_vLastTargetPos;
    int m_bTrackingActive;

    SVector3 ComputeTargetWorldPos(CGameObject* pObj, int nSubIndex, int nAttachPoint);
    void AimAtTargetPos(SVector3 vTargetPos, int nModeFlag);
    void ClearStateFlags(unsigned int nMask);
    bool LockOnTarget(CObjectId cTargetId, float fBlendDuration, int nAttachPoint, int nModeFlag, int bClearExisting);
};

bool CCameraController::LockOnTarget(CObjectId cTargetId, float fBlendDuration, int nAttachPoint, int nModeFlag, int bClearExisting) {
    CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(cTargetId);
    m_nTargetId = cTargetId.m_nId;
    m_nSecondaryTargetId = g_nInvalidObjectId;
    m_nAttachPoint = nAttachPoint;
    m_nModeFlag = nModeFlag;
    if (pTarget == 0 || pTarget->IsTargetable() == 0) {
        return false;
    }
    AimAtTargetPos(ComputeTargetWorldPos(pTarget, 0, m_nAttachPoint), nModeFlag);
    if (fBlendDuration <= 0.0f) {
        m_pCameraNode->SetOrientation(m_qTargetOrientation);
    } else {
        m_fBlendDuration = fBlendDuration;
        m_fBlendElapsed = 0.0f;
        m_qBlendStartOrientation = m_pCameraNode->GetOrientation();
    }
    if (bClearExisting != 0) {
        ClearStateFlags(0x100);
    }
    m_nPrevStateFlags = m_nStateFlags;
    m_nStateFlags |= 0x100;
    m_vLastTargetPos = ComputeTargetWorldPos(pTarget, 0, m_nAttachPoint);
    m_bTrackingActive = 1;
    return true;
}
