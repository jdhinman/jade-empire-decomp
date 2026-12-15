// Function: je_crt_004ea530
// Address:  0x004ea530 (1094 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:04:26.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ea530
/*
 * Notes:
 * CPlayerCreature::UpdateInteractTarget() updates the player's nearby interactable target highlight and interaction HUD panel on alternating frames.
 * 
 * Key Offsets:
 * - CPlayerCreature: m_oid (+0x08), m_vPosition (+0x44), m_vOrientation (+0x50), m_pCollisionObj (+0x524), m_bSearching (+0x121C), m_oidCurrentTarget (+0x1234), m_nTargetCycleIndex (+0x1238), m_bForceUpdate (+0x123C), m_bCycleTarget (+0x1240).
 * - CAppManager: m_pWorld (+0xA0; spatial index +0x4C, state flag +0x1EC), m_pGuiManager (+0xB4; m_pInteractPanel +0x64).
 * 
 * Algorithm:
 * Toggles a static per-frame gate (s_bUpdateToggle). Exits early (clearing update/cycle flags) if paused/in dialog or world flag +0x1EC > 0, or if the toggle is 0. Queries the nearest interactable within 9.0f and highlights it if its localized display name is non-empty, otherwise hides GUI panel 0x42 when no named target is active. Searches the current zone within 6.0f via FindInteractTarget (setting m_bSearching around the call). When the candidate differs from m_oidCurrentTarget and m_bForceUpdate is clear, handles special interactables by either cycling past them (if a target is already active) or requiring a normalized facing dot product >= 0.94f. Unhighlights stale targets, highlights visible new targets (setting creature flag +0x51C and updating the interact panel), or clears the target and resets m_nTargetCycleIndex.
 * 
 * Codegen:
 * CVector default ctor enables NRVO (exact 0x30 frame); inline GetWorld() and GetPosition() align register coloring and push ordering; conditional CExoString destruction reproduces the 1-bit SEH guard.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    void Normalize();
};

CVector operator-(const CVector& a, const CVector& b);

struct CObjectId {
    unsigned int m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
    bool operator!=(const CObjectId& rOther) const {
        return m_nId != rOther.m_nId;
    }
};

extern CObjectId g_oidInvalid;
extern CObjectId g_oidInvalidInit;

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nStringLength;

    ~CExoString();
    int operator!=(const char* pOther) const;
};

class CLocString {
public:
    CExoString GetString(int nLang);
};

class CNameInfo {
public:
    CLocString* GetDisplayName();
};

class CCreatureData {
public:
    unsigned char m_pad00[0x44];
    CVector m_vPosition;
    unsigned char m_pad50[0x4cc];
    int m_nHighlightFlag;

    int HasDisplayName();
    const CVector& GetPosition() const { return m_vPosition; }
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual CCreatureData* GetCreatureData() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual CNameInfo* GetNameInfo() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual CCreatureData* GetCreature() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc31() = 0;
    virtual void VFunc32() = 0;
    virtual void VFunc33() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc35() = 0;
    virtual void VFunc36() = 0;
    virtual int IsVisible() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc39() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc41() = 0;
    virtual void VFunc42() = 0;
    virtual void VFunc43() = 0;
    virtual void VFunc44() = 0;
    virtual void Highlight() = 0;
    virtual void Unhighlight() = 0;
};

class CInteractPanel {
public:
    void SetTarget(CGameObject* pTarget);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x64];
    CInteractPanel* m_pInteractPanel;

    int IsPanelVisible(int nPanelId);
    void HidePanel(int nPanelId);
};

class CZone {
public:
    CObjectId FindInteractTarget(const CVector* pPos, float fRange, int* pCycleIdx, float fLookDir, CObjectId oidSelf, int bCycle);
};

class CObjectSpatial {
public:
    int m_nDummy;
    void FindNearestInteractable(CObjectId* pOutOid, const CVector* pPos, float fRange, int nArg4, int nArg5);
};

class CWorldManager {
public:
    unsigned char m_pad00[0x4c];
    CObjectSpatial m_spatial;
    unsigned char m_pad50[0x19c];
    unsigned int m_nField1EC;

    CZone* GetCurrentZone();
    CGameObject* GetObjectById(const CObjectId* pOid);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    CWorldManager* GetWorld() { return m_pWorld; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
    int IsPausedOrDialog();
};

extern CAppManager* g_pAppManager;

class CCollisionObject {
public:
    float GetLookDirection();
};

class CPlayerCreature {
public:
    unsigned char m_pad00[0x08];
    CObjectId m_oid;
    unsigned char m_pad0C[0x38];
    CVector m_vPosition;
    CVector m_vOrientation;
    unsigned char m_pad5C[0x4c8];
    CCollisionObject* m_pCollisionObj;
    unsigned char m_pad528[0xcf4];
    int m_bSearching;
    unsigned char m_pad1220[0x14];
    CObjectId m_oidCurrentTarget;
    int m_nTargetCycleIndex;
    int m_bForceUpdate;
    int m_bCycleTarget;

    int IsSpecialInteractable(CCreatureData* pCreature);
    void ClearInteractTarget(int bFlag);
    void UpdateInteractTarget();
};

void CPlayerCreature::UpdateInteractTarget() {
    static int s_bUpdateToggle = 1;
    CObjectId oidTarget = g_oidInvalidInit;
    s_bUpdateToggle = (s_bUpdateToggle == 0);

    if (g_pAppManager->IsPausedOrDialog() || g_pAppManager->GetWorld()->m_nField1EC > 0) {
        m_bForceUpdate = 0;
        m_bCycleTarget = 0;
        return;
    }

    if (s_bUpdateToggle != 1) {
        return;
    }

    CZone* pZone = g_pAppManager->GetWorld()->GetCurrentZone();
    CGameObject* pCurrentTarget = g_pAppManager->GetWorld()->GetObjectById(&m_oidCurrentTarget);

    CObjectId oidNearest;
    g_pAppManager->GetWorld()->m_spatial.FindNearestInteractable(&oidNearest, &m_vPosition, 9.0f, 0, 0);
    CGameObject* pNearest = g_pAppManager->GetWorld()->GetObjectById(&oidNearest);

    if (pNearest && pNearest->GetNameInfo()->GetDisplayName()->GetString(0) != "") {
        pNearest->Highlight();
    } else if (!pCurrentTarget || !pCurrentTarget->GetCreature() || !pCurrentTarget->GetCreature()->HasDisplayName()) {
        if (g_pAppManager->m_pGuiManager->IsPanelVisible(0x42)) {
            g_pAppManager->m_pGuiManager->HidePanel(0x42);
        }
    }

    m_bSearching = 1;
    oidTarget = pZone->FindInteractTarget(
        &m_vPosition,
        6.0f,
        &m_nTargetCycleIndex,
        m_pCollisionObj->GetLookDirection(),
        m_oid,
        m_bCycleTarget);
    m_bSearching = 0;

    if (oidTarget != m_oidCurrentTarget && !m_bForceUpdate) {
        CGameObject* pCandidate = g_pAppManager->GetWorld()->GetObjectById(&oidTarget);
        int bIsSpecial = (pCandidate && pCandidate->GetCreatureData() && IsSpecialInteractable(pCandidate->GetCreatureData()));

        if (pCurrentTarget && !bIsSpecial) {
            pCurrentTarget->Unhighlight();
            if (pCurrentTarget->GetCreature()) {
                pCurrentTarget->GetCreature()->m_nHighlightFlag = 0;
            }
        } else if (bIsSpecial) {
            if (pCurrentTarget) {
                m_nTargetCycleIndex++;
                oidTarget = pZone->FindInteractTarget(
                    &m_vPosition,
                    6.0f,
                    &m_nTargetCycleIndex,
                    m_pCollisionObj->GetLookDirection(),
                    m_oid,
                    0);
            } else {
                CVector vDir = pCandidate->GetCreatureData()->GetPosition() - m_vPosition;
                vDir.Normalize();
                float fDot = vDir.x * m_vOrientation.x + (vDir.z * m_vOrientation.z + vDir.y * m_vOrientation.y);
                if (fDot < 0.94f) {
                    oidTarget = g_oidInvalid;
                }
            }
        }
    }

    CGameObject* pNewTarget = (oidTarget != g_oidInvalid)
        ? g_pAppManager->GetWorld()->GetObjectById(&oidTarget)
        : 0;

    if (pCurrentTarget && pCurrentTarget != pNewTarget) {
        pCurrentTarget->Unhighlight();
        if (pCurrentTarget->GetCreature()) {
            pCurrentTarget->GetCreature()->m_nHighlightFlag = 0;
        }
    }

    if (pNewTarget) {
        if (pNewTarget->IsVisible()) {
            pNewTarget->Highlight();
            if (pNewTarget->GetCreature()) {
                pNewTarget->GetCreature()->m_nHighlightFlag = 1;
            }
            g_pAppManager->m_pGuiManager->m_pInteractPanel->SetTarget(pNewTarget);
        }
        m_oidCurrentTarget = oidTarget;
    } else {
        m_nTargetCycleIndex = 0;
        ClearInteractTarget(1);
    }

    m_bForceUpdate = 0;
    m_bCycleTarget = 0;
}
