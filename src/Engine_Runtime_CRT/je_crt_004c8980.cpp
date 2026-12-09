// Function: je_crt_004c8980
// Address:  0x004c8980 (932 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:49:35.362Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c8980
/*
 * Notes:
 * CGameObject::SyncFromModel reconciles a game object's authoritative simulation position and facing orientation with its attached Aurora visual model after animation-driven root motion.
 * 
 * Object layout (this in ECX, 0 stack args, 0x90-byte frame):
 * - Vtable +0x28: AsCreature() returning CCreature* (m_bFlag588 at +0x588, m_pState117C at +0x117C with state ID at +0x00).
 * - Fields: m_nFlags (+0x04, bit 3 suppresses sync), m_Transform (+0x40), m_vPosition (+0x44), m_vOrientation (+0x50), m_Collider (+0x400), m_pModel (+0x520, CAurModel* with virtual SetPosition +0x3C, GetPosition +0x44, GetOrientation +0x48), m_vRefDir (+0x758), and m_vSavedDir (+0x764).
 * 
 * Algorithm and side effects:
 * Returns immediately if m_pModel is null or flag 0x08 is set. If model position differs from m_vPosition, saves vOldPos, queries CPathManager::FindObject and CScriptSub::IsValid to optionally supply a temporary override vector to TryMoveTo. If movement fails or position still diverges, creatures run CCollisionManager::AdjustPosition (max distance 1000.0f, CCollisionFilter type 3) and apply SetPosition when XY changed, then snap m_pModel back to m_vPosition. Next, if GetCollisionManager()->GetGroundHeight(m_vPosition, 1, 0) returns -9.0f (invalid walkmesh), reverts both object and model to vOldPos. For orientation sync (enabled for non-creatures, creatures with active state != 0x106E, or when world counter +0x1EC > 0), checks if fabs(dx) > 0.01 or fabs(dy) > 0.01, normalizes and applies model orientation, and updates m_vSavedDir unless the Z cross-product against m_vRefDir changed sign.
 * 
 * Codegen notes:
 * Using uint32_t padding in the 0x6C-byte CCollisionFilter avoids /GS stack cookies, inline operator!= preserves right-hand push ordering, and temporary CVec3() out-arguments let MSVC 7.1 overlay stack slots cleanly into 0x90 bytes.
 */

#include "je_common.h"
#include <math.h>
struct CVec3 {
    float x, y, z;
    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    CVec3 operator-(const CVec3& r) const { return CVec3(x - r.x, y - r.y, z - r.z); }
};

struct CCollisionFilter {
    uint32_t m_pad00[0x18]; // +0x00..0x5C
    int m_nFilterType;      // +0x60
    uint32_t m_pad64[2];    // +0x64..0x68 (total size 0x6C)

    CCollisionFilter();
};

struct CCollisionManager {
    void AdjustPosition(CVec3 vStart, float fMaxDist, void* pCollider, int nArg3, CVec3* pOutPos, CCollisionFilter* pFilter, int nArg6, int nArg7, int nArg8);
    float GetGroundHeight(CVec3 vPos, int nArg1, int nArg2);
};

struct CPathNode {
    uint32_t m_pad00;
    int m_nId; // +0x04
};

struct CPathManager {
    CPathNode* FindObject(void* pObj);
};

struct CGameWorld {
    uint8_t m_pad00[0x1EC];
    uint32_t m_nCounter1EC; // +0x1EC
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CGameWorld* m_pWorld; // +0xA0
    uint8_t m_padA4[0xEAFC];
    CPathManager* m_pPathMgr; // +0xEBA0
};

struct CScriptSub {
    int IsValid(int nId, int nArg);
};

struct CWorldManager {
    uint8_t m_pad00[0x18];
    CScriptSub m_ScriptSub; // +0x18
};

struct CCreatureState {
    int m_nState; // +0x00
};

struct CCreature {
    uint8_t m_pad00[0x588];
    int m_bFlag588; // +0x588
    uint8_t m_pad58C[0xBF0];
    CCreatureState* m_pState117C; // +0x117C
};

struct CAurModel {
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
    virtual void SetPosition(CVec3 vPos, int bUpdate) = 0; // +0x3C
    virtual void VFunc40() = 0;
    virtual CVec3 GetPosition() = 0;                       // +0x44
    virtual CVec3 GetOrientation() = 0;                    // +0x48
};

struct CObjectTransform {
    void SetOrientation(const CVec3* pOrient);
};

extern CAppManager* g_pAppManager;
extern CWorldManager* g_pWorldManager;

int operator==(const CVec3& a, const CVec3& b);
inline bool operator!=(const CVec3& a, const CVec3& b) { return !(a == b); }
extern "C" {
CVec3* VecNormalize(CVec3* pOut, const CVec3* pIn);
CVec3* VecCross(CVec3* pOut, const CVec3* a, const CVec3* b);
}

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
    virtual CCreature* AsCreature() = 0; // +0x28

    uint8_t m_nFlags;                    // +0x04
    uint8_t m_pad05[0x3B];
    CObjectTransform m_Transform;        // +0x40
    uint8_t m_pad41[0x03];
    CVec3 m_vPosition;                 // +0x44
    CVec3 m_vOrientation;              // +0x50
    uint8_t m_pad5C[0x3A4];
    uint8_t m_Collider[0x120];           // +0x400
    CAurModel* m_pModel;                 // +0x520
    uint8_t m_pad524[0x234];
    CVec3 m_vRefDir;                   // +0x758
    CVec3 m_vSavedDir;                 // +0x764

    int TryMoveTo(const CVec3* pPos, const CVec3* pOverridePos);
    void SetPosition(const CVec3* pPos, int bFlag);
    CCollisionManager* GetCollisionManager();
    void SyncFromModel();
};

void CGameObject::SyncFromModel() {
    if (m_pModel == 0 || (m_nFlags & 8) != 0) {
        return;
    }

    if (m_pModel->GetPosition() != m_vPosition) {
        CVec3 vOldPos = m_vPosition;
        CPathNode* pNode = g_pAppManager->m_pPathMgr->FindObject(this);
        if (!TryMoveTo(&m_pModel->GetPosition(),
                       pNode != 0 ? (g_pWorldManager->m_ScriptSub.IsValid(pNode->m_nId, 0) ? &CVec3() : 0) : 0) ||
            m_pModel->GetPosition() != m_vPosition) {
            if (AsCreature() != 0) {
                CVec3 vStart = m_vPosition;
                CVec3 vAdjusted = m_vPosition;
                CCollisionFilter filter;
                filter.m_nFilterType = 3;
                GetCollisionManager()->AdjustPosition(vStart, 1000.0f, m_Collider, 0, &vAdjusted, &filter, 0, 1, 0);
                if (vAdjusted.x != vStart.x || vAdjusted.y != vStart.y) {
                    SetPosition(&vAdjusted, 1);
                }
            }
            m_pModel->SetPosition(m_vPosition, 1);
        }

        if (GetCollisionManager() != 0) {
            if (GetCollisionManager()->GetGroundHeight(m_vPosition, 1, 0) == -9.0f) {
                SetPosition(&vOldPos, 1);
                m_pModel->SetPosition(vOldPos, 1);
            }
        }
    }

    if (AsCreature() == 0 ||
        (AsCreature() != 0 && AsCreature()->m_bFlag588 != 0 && AsCreature()->m_pState117C->m_nState != 0x106e) ||
        (AsCreature() != 0 && g_pAppManager->m_pWorld->m_nCounter1EC > 0)) {
        CVec3 vDiff = m_pModel->GetOrientation() - m_vOrientation;
        if (fabs(vDiff.x) > 0.01 || fabs(vDiff.y) > 0.01) {
            m_Transform.SetOrientation(VecNormalize(&CVec3(), &m_pModel->GetOrientation()));
            if (!(VecCross(&CVec3(), &m_vOrientation, &m_vRefDir)->z > 0.0f &&
                  VecCross(&CVec3(), &m_vSavedDir, &m_vRefDir)->z < 0.0f)) {
                if (!(VecCross(&CVec3(), &m_vOrientation, &m_vRefDir)->z < 0.0f &&
                      VecCross(&CVec3(), &m_vSavedDir, &m_vRefDir)->z > 0.0f)) {
                    m_vSavedDir = m_vOrientation;
                }
            }
        }
    }
}
