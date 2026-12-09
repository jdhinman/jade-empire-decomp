// Function: je_crt_00434430
// Address:  0x00434430 (1888 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:49:40.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00434430
/*
 * Notes:
 * CTargetManager::UpdateAutoTarget() (0x00434430, 1,888 bytes) runs the player combat auto-targeting, HUD target readout, targeting reticle lock, and combat camera mode selection loop for the active player creature.
 * 
 * Parameters & Key Struct Layout:
 * - Implicit `this` (CTargetManager*): m_bCheckHostiles at +0x24 triggers a one-shot 20.0f hostile creature proximity scan.
 * - Global state: g_pAppManager (0x76c924) holds m_bPaused (+0x48), m_pModuleMgr (+0xa0), m_pGuiSubsystem (+0xb4 -> CGuiHud* m_pHud at +0x64), m_oidDefaultTarget (+0xeb88), and m_oidTrackedTarget (+0xec24); g_bAutoTargetEnabled (0x75ecdc) gates auto-target acquisition; g_oidInvalid (0x75b394) stores the invalid object ID (0xffffffff).
 * - CCreature (inherits CGameObject with m_uFlags at +0x04 and CObjectID m_oidObject at +0x08): m_vPosition at +0x44, m_pCombatState at +0x358, CTargetComponent m_targetComp at +0x58c, m_bAllowTargeting at +0x974, and m_pIndicator at +0x117c (-> CTargetVisual* m_pVisual at +0x10).
 * 
 * Algorithm & Side Effects:
 * 1. When g_bAutoTargetEnabled and CanAutoTarget() succeed, performs a two-pass spatial query (pass 0 = creatures type 2, pass 1 = placeables type 9, radius 20.0f, initial fBestDistSq = 400.0f) via CArea::FindObjectsInRadius. Candidates require line of sight (CArea::HasLineOfSight), bit 0x02 clear in m_uFlags, CanTargetCreature approval when a creature, and either IsTargetable() or IsHostileTo(pPlayer). The closest squared distance wins.
 * 2. If a target is found, sets it on the player's target component, updates the HUD target object, and when unpaused locks the target visual and draws the player's weapon if not already in combat. Otherwise clears a dead or invalid creature target and resets the HUD target to null.
 * 3. If no primary target is active but a secondary target exists with m_bAllowTargeting set and the game unpaused, locks the target visual onto the secondary targetable creature.
 * 4. If m_bCheckHostiles is set, clears the flag and scans radius 20.0f for hostile creatures to compute bNoHostiles. If m_bAllowTargeting is zero, clears any active primary target.
 * 5. When unpaused, switches the camera mode to 0x106f (combat) when a target is locked and hostiles remain, or to 0x106e (exploration) with unlocked target visual otherwise (preserving override modes 0x1072..0x1074), and synchronizes m_oidTrackedTarget when target tracking is enabled.
 * 
 * Compiler Codegen Notes:
 * - CObjectID defines a self-checking copy constructor and default constructor initializing from g_oidInvalid; inline CCreature::GetTarget and CCreature::SetTarget wrappers produce the exact stack-slot reads and parameter copy-ctor checks.
 * - CVector::LengthSquared uses y*y + (x*x + z*z) and CVector::operator- evaluates z, y, x into locals to match x87 instruction ordering; inline GetModuleMgr(), GetGuiSubsystem(), GetHud(), and local CTargetVisual* match scratch register allocation across all 569 instructions.
 */

typedef int BOOL;

struct CVector {
    float x;
    float y;
    float z;

    CVector operator-(const CVector& rhs) const {
        float fz = z - rhs.z;
        float fy = y - rhs.y;
        float fx = x - rhs.x;
        CVector res;
        res.x = fx;
        res.y = fy;
        res.z = fz;
        return res;
    }

    float LengthSquared() const {
        return y * y + (x * x + z * z);
    }
};

struct CObjectID;
extern CObjectID g_oidInvalid;

struct CObjectID {
    uint32_t m_uID;

    CObjectID() : m_uID(g_oidInvalid.m_uID) {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_uID = rhs.m_uID;
        }
    }

    bool operator==(const CObjectID& rhs) const { return m_uID == rhs.m_uID; }
    bool operator!=(const CObjectID& rhs) const { return m_uID != rhs.m_uID; }
};

struct CDebugLog {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CEngineGlobals {
    uint8_t m_pad00[0x08];
    CDebugLog* m_pDebugLog;
};

extern CEngineGlobals* g_pEngineGlobals;
extern BOOL g_bAutoTargetEnabled;

struct CPositionalData {
    uint32_t m_uFlags;
    CVector m_vPosition;
};

class CCreature;

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreature* AsCreature();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual BOOL IsTargetable();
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
    virtual CPositionalData* GetPositionalData();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual BOOL IsSecondaryTargetable();

    uint8_t m_uFlags;
    uint8_t m_pad05[3];
    CObjectID m_oidObject;

    CObjectID GetObjectID() const {
        return m_oidObject;
    }

    CPositionalData* GetPosDataChecked() {
        if (!GetPositionalData()) {
            g_pEngineGlobals->m_pDebugLog->Assert(
                0xe3,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPositionalData();
    }

    CVector& GetPosition() {
        if (!GetPositionalData()) {
            g_pEngineGlobals->m_pDebugLog->Assert(
                0xe3,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPositionalData()->m_vPosition;
    }
};

struct CTargetComponent {
    BOOL CanTargetCreature(CCreature* pSource, CCreature* pTarget);
    void SetTarget(CObjectID oidTarget, int nFlags);
    CObjectID GetTarget();
};

struct CCombatState {
    BOOL IsInCombat();
};

struct CTargetVisual {
    void SetTargetLock(CObjectID* pSource, CObjectID* pTarget, int bEnable);
};

struct CTargetIndicator {
    uint8_t m_pad00[0x10];
    CTargetVisual* m_pVisual;
};

class CCreature : public CGameObject {
public:
    uint8_t m_pad0C[0x38];
    CVector m_vPosition; // +0x44
    uint8_t m_pad50[0x308];
    CCombatState* m_pCombatState; // +0x358
    uint8_t m_pad35C[0x230];
    CTargetComponent m_targetComp; // +0x58c
    uint8_t m_pad58D[0x3e7];
    BOOL m_bAllowTargeting; // +0x974
    uint8_t m_pad978[0x804];
    CTargetIndicator* m_pIndicator; // +0x117c

    BOOL IsHostileTo(CCreature* pOther);
    BOOL IsDead();
    void DrawWeapon(int nArg1, int nArg2, int nArg3);
    void SetTargetOutOfLine(CObjectID oidTarget, int nFlags);
    CObjectID GetSecondaryTarget();
    void SetCameraMode(int nMode, int nFlags);

    CObjectID GetTarget() {
        return m_targetComp.GetTarget();
    }

    void SetTarget(CObjectID oidTarget, int nFlags) {
        m_targetComp.SetTarget(oidTarget, nFlags);
    }
};

struct CArea {
    uint32_t FindObjectsInRadius(CVector* pCenter, int nObjType, float fRadius, CObjectID** ppOutArray, int bFlag);
    BOOL HasLineOfSight(const CVector& vFrom, const CVector& vTo, int nFlags);
};

struct CCameraMode {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual int GetModeID();
};

struct CCameraManager {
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
    virtual void VFunc8C();
    virtual CCameraMode* GetActiveMode(int nIndex);
};

struct CModuleManager {
    uint8_t m_pad00[0x124];
    CCameraManager* m_pCamera; // +0x124

    CCreature* GetPlayerCreature();
    CArea* GetActiveArea();
    CGameObject* GetObjectByID(CObjectID* pID);
};

struct CGuiHud {
    void SetTargetObject(CGameObject* pTarget);
};

struct CGuiSubsystem {
    uint8_t m_pad00[0x64];
    CGuiHud* m_pHud; // +0x64
    CGuiHud* GetHud() { return m_pHud; }
};

struct CAppManager {
    uint8_t m_pad00[0x48];
    BOOL m_bPaused; // +0x48
    uint8_t m_pad4C[0x54];
    CModuleManager* m_pModuleMgr; // +0xa0
    uint8_t m_padA4[0x10];
    CGuiSubsystem* m_pGuiSubsystem; // +0xb4
    uint8_t m_padB8[0xead0];
    CObjectID m_oidDefaultTarget; // +0xeb88
    uint8_t m_padEB8C[0x98];
    CObjectID m_oidTrackedTarget; // +0xec24

    CObjectID GetDefaultTarget() const {
        return m_oidDefaultTarget;
    }
    CModuleManager* GetModuleMgr() { return m_pModuleMgr; }
    CGuiSubsystem* GetGuiSubsystem() { return m_pGuiSubsystem; }
};

extern CAppManager* g_pAppManager;
extern bool IsTargetTrackingEnabled();

class CTargetManager {
public:
    uint8_t m_pad00[0x24];
    BOOL m_bCheckHostiles; // +0x24

    BOOL CanAutoTarget();
    void UpdateAutoTarget();
};

void CTargetManager::UpdateAutoTarget() {
    CGameObject* pBestTarget = 0;
    CModuleManager* pModMgr = g_pAppManager->m_pModuleMgr;
    CCreature* pPlayer = pModMgr->GetPlayerCreature();
    float fBestDistSq = 400.0f;

    if (g_bAutoTargetEnabled && CanAutoTarget()) {
        uint32_t uPass = 0;
        uint32_t uCount = 0;
        BOOL bFound = 0;
        CObjectID* pObjArray = 0;

        for (; uPass < 2; uPass++) {
            switch (uPass) {
            case 0:
                uCount = g_pAppManager->GetModuleMgr()->GetActiveArea()->FindObjectsInRadius(
                    &pPlayer->m_vPosition, 2, 20.0f, &pObjArray, 1);
                break;
            case 1:
                uCount = g_pAppManager->GetModuleMgr()->GetActiveArea()->FindObjectsInRadius(
                    &pPlayer->m_vPosition, 9, 20.0f, &pObjArray, 1);
                break;
            }

            if (uCount != 0) {
                for (uint32_t i = 0; i < uCount; i++) {
                    CGameObject* pObj = pModMgr->GetObjectByID(&pObjArray[i]);
                    if (pObj != 0) {
                        CPositionalData* pObjData = pObj->GetPosDataChecked();
                        CPositionalData* pPlayerData = pPlayer->GetPosDataChecked();
                        if (g_pAppManager->GetModuleMgr()->GetActiveArea()->HasLineOfSight(
                                pPlayerData->m_vPosition, pObjData->m_vPosition, 0) &&
                            !(pObj->m_uFlags & 2)) {
                            if (pObj->AsCreature() == 0 ||
                                pPlayer->m_targetComp.CanTargetCreature(pPlayer, pObj->AsCreature())) {
                                if (pObj->IsTargetable() ||
                                    (pObj->AsCreature() != 0 && pObj->AsCreature()->IsHostileTo(pPlayer))) {
                                    CVector vDiff = pObj->GetPosition() - pPlayer->m_vPosition;
                                    float fDistSq = vDiff.LengthSquared();
                                    if (fDistSq < fBestDistSq) {
                                        fBestDistSq = fDistSq;
                                        pBestTarget = pObj;
                                        bFound = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (bFound == 1) {
            pPlayer->SetTarget(pBestTarget->m_oidObject, 0);
            g_pAppManager->GetGuiSubsystem()->GetHud()->SetTargetObject(pBestTarget);
            if (!g_pAppManager->m_bPaused) {
                CTargetVisual* pVis = pPlayer->m_pIndicator->m_pVisual;
                pVis->SetTargetLock(&pPlayer->m_oidObject, &pBestTarget->m_oidObject, 1);
                if (!pPlayer->m_pCombatState->IsInCombat()) {
                    pPlayer->DrawWeapon(0, 1, 0);
                }
            }
        } else {
            if (pPlayer->GetTarget() != g_oidInvalid) {
                CObjectID oidCur = pPlayer->GetTarget();
                if (pModMgr->GetObjectByID(&oidCur) != 0 &&
                    pModMgr->GetObjectByID(&oidCur)->AsCreature() != 0) {
                    if (pModMgr->GetObjectByID(&oidCur)->AsCreature()->IsDead()) {
                        pPlayer->SetTargetOutOfLine(g_oidInvalid, 0);
                    }
                } else {
                    pPlayer->SetTarget(CObjectID(), 0);
                }
            }
            g_pAppManager->GetGuiSubsystem()->GetHud()->SetTargetObject(0);
        }
    }

    if (pPlayer->GetTarget() == g_oidInvalid &&
        pPlayer->GetSecondaryTarget() != g_oidInvalid &&
        pPlayer->m_bAllowTargeting != 0) {
        CGameObject* pSec = pModMgr->GetObjectByID(&pPlayer->GetSecondaryTarget());
        if (pSec != 0 && pSec->AsCreature() != 0 && pSec->IsSecondaryTargetable() &&
            !g_pAppManager->m_bPaused) {
            CTargetVisual* pVis = pPlayer->m_pIndicator->m_pVisual;
            pVis->SetTargetLock(&pPlayer->m_oidObject, &pSec->m_oidObject, 1);
        }
    }

    BOOL bNoHostiles = 0;
    if (m_bCheckHostiles != 0) {
        bNoHostiles = 1;
        m_bCheckHostiles = 0;
        CObjectID* pHostileArray = 0;
        uint32_t uHostileCount = g_pAppManager->GetModuleMgr()->GetActiveArea()->FindObjectsInRadius(
            &pPlayer->m_vPosition, 2, 20.0f, &pHostileArray, 1);
        for (uint32_t i = 0; i < uHostileCount; i++) {
            CGameObject* pObj = pModMgr->GetObjectByID(&pHostileArray[i]);
            if (pObj != 0 && pObj->AsCreature()->IsHostileTo(pPlayer)) {
                bNoHostiles = 0;
                break;
            }
        }
    }

    if (pPlayer->m_bAllowTargeting == 0 && pPlayer->GetTarget() != g_oidInvalid) {
        pPlayer->SetTarget(CObjectID(), 0);
    }

    if (!g_pAppManager->m_bPaused) {
        if (pPlayer->GetTarget() != g_oidInvalid && !bNoHostiles) {
            if (g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1)->GetModeID() != 0x106f &&
                g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1)->GetModeID() != 0x1074 &&
                g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1)->GetModeID() != 0x1073 &&
                g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1)->GetModeID() != 0x1072) {
                pPlayer->SetCameraMode(0x106f, 0);
            }
            if (IsTargetTrackingEnabled()) {
                g_pAppManager->m_oidTrackedTarget = pPlayer->GetTarget();
            }
        } else {
            if (g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1) == 0 ||
                (g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1)->GetModeID() != 0x106e &&
                 g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1)->GetModeID() != 0x1074 &&
                 g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1)->GetModeID() != 0x1073 &&
                 g_pAppManager->m_pModuleMgr->m_pCamera->GetActiveMode(-1)->GetModeID() != 0x1072)) {
                pPlayer->SetCameraMode(0x106e, 0);
            }
            pPlayer->m_pIndicator->m_pVisual->SetTargetLock(
                &pPlayer->m_oidObject, &g_oidInvalid, 1);
            if (IsTargetTrackingEnabled()) {
                g_pAppManager->m_oidTrackedTarget = g_pAppManager->GetDefaultTarget();
            }
        }
    }
}
