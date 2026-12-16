// Function: je_game_00434b90
// Address:  0x00434b90 (1554 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:49:55.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00434b90
/*
 * Notes:
 * Subsystem & Purpose:
 * CCombat::SelectNextCombatTarget(int bCycleRight) (VA 0x00434b90, 1,554 bytes, 424 instructions) implements player manual target cycling during Jade Empire combat. It gathers all valid visible hostile/placeable targets across every active combat area the player occupies into a dynamically allocated array of up to 30 CCombatTargetInfo (CTargetEntry) pointers, delegates directional selection to CCombat::GetNextTarget (SelectNextTarget), and updates the player's main combat target, HUD targeting panel, and facing direction.
 * 
 * Calling Convention & Registers:
 * - __thiscall (this = CCombat* in ECX, 1 stack arg BOOL bCycleRight at [esp+0xd4] after 0xc0 local frame + 4 callee-saved pushes, callee cleans 4 bytes via ret 0x4).
 * - Frame layout: sub esp, 0xc0 (22 stack slots), callee-saved edi (pPlayer), ebx (nCount), ebp (ppTargets, homed at [esp+0x20]), esi (nZoneIdx homed at [esp+0x14], reused as pObj inside the inner participant loop).
 * - Return value: void.
 * 
 * Struct Layouts & Callees/Callers:
 * - CAppManager (g_pAppManager): +0x48 m_bInCutscene, +0xa0 m_pModMgr (CCampaign/CObjectStorage), +0xb4 m_pGui (CGuiSubsystem; +0x64 CGuiHud).
 * - CCreature (inherits CGameObject): +0x04 m_uFlags (bit 1 = 0x02 untargetable/excluded), +0x08 m_oid (CObjectID), +0x44 m_vPosition (CVector), +0x358 m_pAnimState, +0x524 m_pStats (CCreatureAppearance::GetHeight), +0x550 m_pZoneList (CTriggerList::GetCombatArea), +0x58c m_targeting (CTargetingSystem::GetMainCombatTarget / ShareSameCombatAreas / SetMainCombatTarget), +0x5ac m_nTargetLockTimer (reset to 30 frames on switch), +0x117c m_pCombatInput (+0x10 CTargetUI::OnTargetChanged).
 * - CGameObject vtable slots used: +0x18 AsCreature(), +0x3c AsPlaceable(), +0x74 GetPosData() (+0x04 CVector m_vPos), +0x7c GetTypeInfo() (+0x08 m_nType; type 8 is always valid).
 * - CZone (CCombatArea): +0x1b8 CCombatAreaInfo* (+0x28 participant count, GetParticipant(int)).
 * - CLineOfSightResult (CWalkHitInfo, 108 bytes at [esp+0x60..0xcb]): initialized inline per combat area with m_nField00=0, m_nField04=-1, 18 zero floats, m_oidHit=-1, m_nField54=0, m_nField58=0, m_fDist=FLT_MAX (0x7f7fffff), m_nMode=4, m_nField64/68=0; passed to CArea::TestDirectLine along with player eye-height-offset start/end vectors and GetTargetRange() (vtable +0xdc).
 * - CTargetEntry (CCombatTargetInfo, 16 bytes): +0x00 CObjectID m_oid, +0x04 CVector m_vPos.
 * 
 * Edge Cases & Invariants:
 * - Allocates CTargetEntry*[30] (0x78 bytes) unconditionally at entry and frees the pointer array via delete[] ppTargets at exit (individual entries are owned/freed by GetNextTarget or callers; if pCurrObj is null, loops are skipped and ppTargets is freed immediately).
 * - Caps collected targets at 30; encountering a 31st valid target fires CExoDebug::Assert(0x2b8, ".\ccombat.cpp", "Too many targets in area. Increase list size.").
 * - Counts close targets within squared distance < 36.0f (6.0m radius) and passes bFewClose = (nCloseCount < 3) plus bCycleLeft = (bCycleRight == 0) to SelectNextTarget.
 * - If the chosen index equals nCurrIdx and still matches GetMainCombatTarget(), pulses the HUD (CPanelCurrentSelectedObject::Pulse / PlayNoSwitchSound) instead of switching; otherwise updates target, notifies TargetUI and HUD, and calls FaceTarget(0, 1, 0) when not in a cutscene and animation state is unlocked.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * - CObjectID defines a self-checking copy constructor (if (this != &rhs) m_uID = rhs.m_uID), reproducing the cmp/je guards on copy and duplicate checks, while omitting custom operator= so SetID uses direct 32-bit copy.
 * - Marking BioWare's small member accessors on CCreature (GetStats(), GetTargeting(), GetPlayerPos()) alongside GetZoneList(), GetObjects(), GetCount(), GetPosition(), GetDistanceSqTo(), GetHud(), GetModMgr(), GetGui(), and CLineOfSightResult::CLineOfSightResult() as __forceinline matches both the exact 0xc0 stack coloring (all 22 slots byte-exact) and the exact c2.dll live-range ordering at the inner-loop exit compensation block (mov ebp, [esp+0x20] before mov esi, [esp+0x14]).
 */

typedef int BOOL;

struct CDebugLog {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CEngineGlobals {
    unsigned char m_pad00[0x08];
    CDebugLog* m_pDebugLog;
};

extern CEngineGlobals* g_pEngineGlobals;

struct CObjectID {
    unsigned int m_uID;

    CObjectID() {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_uID = rhs.m_uID;
        }
    }
    bool operator==(const CObjectID& rhs) const {
        return m_uID == rhs.m_uID;
    }
    bool operator!=(const CObjectID& rhs) const {
        return m_uID != rhs.m_uID;
    }
};

extern CObjectID g_oidInvalid;

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    float LengthSq() const {
        return x * x + y * y + z * z;
    }
};

static __forceinline CVector operator-(const CVector& a, const CVector& b) {
    float fz = a.z - b.z;
    float fy = a.y - b.y;
    float fx = a.x - b.x;
    return CVector(fx, fy, fz);
}

struct CTargetEntry {
    CObjectID m_oid; // +0x00
    CVector m_vPos;  // +0x04 (total 0x10)
    __forceinline void SetID(const CObjectID& id) { m_oid = id; }

    CTargetEntry() {
        m_oid.m_uID = g_oidInvalid.m_uID;
        m_vPos.x = 0.0f;
        m_vPos.y = 0.0f;
        m_vPos.z = 0.0f;
    }
};

struct CLineOfSightResult {
    int m_nField00;          // +0x00
    int m_nField04;          // +0x04
    float m_aData[18];       // +0x08..0x4f
    CObjectID m_oidHit;      // +0x50
    int m_nField54;          // +0x54
    int m_nField58;          // +0x58
    float m_fDist;           // +0x5c
    int m_nMode;             // +0x60
    int m_nField64;          // +0x64
    int m_nField68;          // +0x68

    __forceinline CLineOfSightResult() {
        m_nField00 = 0;
        m_nField54 = 0;
        m_nField04 = -1;
        m_oidHit.m_uID = 0xffffffff;
        m_aData[0] = 0.0f;
        m_aData[1] = 0.0f;
        m_aData[2] = 0.0f;
        m_aData[3] = 0.0f;
        m_aData[4] = 0.0f;
        m_aData[5] = 0.0f;
        m_aData[6] = 0.0f;
        m_aData[7] = 0.0f;
        m_aData[8] = 0.0f;
        m_aData[9] = 0.0f;
        m_aData[10] = 0.0f;
        m_aData[11] = 0.0f;
        m_aData[12] = 0.0f;
        m_aData[13] = 0.0f;
        m_aData[14] = 0.0f;
        m_aData[15] = 0.0f;
        m_aData[16] = 0.0f;
        m_aData[17] = 0.0f;
        m_nField58 = 0;
        m_fDist = 3.402823466e+38f;
        m_nField64 = 0;
        m_nField68 = 0;
        m_nMode = 4;
    }
};

struct CPositionData {
    unsigned char m_pad00[0x04];
    CVector m_vPos; // +0x04
};

struct CObjectTypeInfo {
    unsigned char m_pad00[0x08];
    int m_nType; // +0x08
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
    virtual CCreature* AsCreature();        // +0x18
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void* AsPlaceable();            // +0x3c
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
    virtual CPositionData* GetPosData();    // +0x74
    virtual void VFunc78();
    virtual CObjectTypeInfo* GetTypeInfo(); // +0x7c

    unsigned char m_uFlags;   // +0x04
    unsigned char m_pad05[3];
    CObjectID m_oid;          // +0x08

    __forceinline const CVector& GetPosition() {
        if (GetPosData() == 0) {
            g_pEngineGlobals->m_pDebugLog->Assert(
                0xe3,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPosData()->m_vPos;
    }

    __forceinline float GetDistanceSqTo(const CVector& vOther) {
        if (GetPosData() == 0) {
            g_pEngineGlobals->m_pDebugLog->Assert(
                0xe3,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::GetPosition() Object does not have positional data");
        }
        CPositionData* pPos = GetPosData();
        float fz = pPos->m_vPos.z - vOther.z;
        float fy = pPos->m_vPos.y - vOther.y;
        float fx = pPos->m_vPos.x - vOther.x;
        return fx * fx + fy * fy + fz * fz;
    }
};

struct CZoneObjectList {
    unsigned char m_pad00[0x28];
    int m_nCount; // +0x28
    __forceinline int GetCount() { return m_nCount; }

    CObjectID GetObjectID(int nIndex);
};

struct CZone {
    unsigned char m_pad00[0x1b8];
    CZoneObjectList* m_pObjects; // +0x1b8
    __forceinline CZoneObjectList* GetObjects() { return m_pObjects; }
};

struct CZoneList {
    int m_nCount; // +0x00
    __forceinline int GetCount() { return m_nCount; }

    CZone* GetZone(int nIndex, BOOL bFlag);
};

struct CCreatureStats {
    float GetEyeHeight();
};

struct CArea {
    BOOL LineOfSight(
        CVector* pvStart,
        CVector* pvEnd,
        float* pfMaxDist,
        float fEyeHeight,
        CLineOfSightResult* pResult,
        CObjectID oidIgnore,
        BOOL bFlag);
};

struct CTargeting {
    void GetCurrentTarget(CObjectID* pOutID);
    BOOL CanTarget(CCreature* pSelf, CCreature* pTarget);
    void SetTarget(CObjectID oidTarget, BOOL bFlag);
};

struct CTargetUI {
    void OnTargetChanged(CObjectID* pSelfID, CObjectID* pTargetID, BOOL bFlag);
};

struct CCombatInput {
    unsigned char m_pad00[0x10];
    CTargetUI* m_pTargetUI; // +0x10
};

struct CAnimState {
    BOOL IsLocked();
};

class CCreature : public CGameObject {
public:
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual float GetTargetRange(); // +0xdc

    unsigned char m_pad0C[0x38];
    CVector m_vPosition;           // +0x44
    unsigned char m_pad50[0x308];
    CAnimState* m_pAnimState;      // +0x358
    unsigned char m_pad35C[0x1c8];
    CCreatureStats* m_pStats;      // +0x524
    __forceinline CCreatureStats* GetStats() { return m_pStats; }
    __forceinline CVector& GetPlayerPos() { return m_vPosition; }
    __forceinline CTargeting& GetTargeting() { return m_targeting; }
    unsigned char m_pad528[0x28];
    CZoneList* m_pZoneList;        // +0x550
    __forceinline CZoneList* GetZoneList() { return m_pZoneList; }
    unsigned char m_pad554[0x38];
    CTargeting m_targeting;        // +0x58c
    unsigned char m_pad590[0x1c];
    int m_nTargetLockTimer;        // +0x5ac
    unsigned char m_pad5B0[0xbcc];
    CCombatInput* m_pCombatInput;  // +0x117c

    CArea* GetArea();
    BOOL IsHostile(CCreature* pOther);
    void FaceTarget(BOOL bA, BOOL bB, BOOL bC);
    __forceinline void SetCurrentTarget(CObjectID oid, BOOL bFlag) { m_nTargetLockTimer = 30; m_targeting.SetTarget(oid, bFlag); }
};

struct CModuleManager {
    CCreature* GetPlayer();
    CGameObject* GetObjectByID(CObjectID* pID);
};

struct CGuiHud {
    void PlayNoSwitchSound();
    void SetTargetObject(CGameObject* pObj);
};

struct CGuiSubsystem {
    unsigned char m_pad00[0x64];
    CGuiHud* m_pHud; // +0x64
    __forceinline CGuiHud* GetHud() { return m_pHud; }
};

struct CAppManager {
    unsigned char m_pad00[0x48];
    BOOL m_bInCutscene;        // +0x48
    unsigned char m_pad4C[0x54];
    CModuleManager* m_pModMgr; // +0xa0
    unsigned char m_padA4[0x10];
    CGuiSubsystem* m_pGui;     // +0xb4

    __forceinline CModuleManager* GetModMgr() { return m_pModMgr; }
    __forceinline CGuiSubsystem* GetGui() { return m_pGui; }
};

extern CAppManager* g_pAppManager;

class CCombat {
public:
    int SelectNextTarget(
        CTargetEntry** ppTargets,
        int nCount,
        int nCurrIdx,
        CVector* pvPlayerPos,
        bool bCycleLeft,
        BOOL bFewClose);

    void CycleTarget(BOOL bCycleRight);
};

void CCombat::CycleTarget(BOOL bCycleRight)
{
    CModuleManager* pModMgr = g_pAppManager->GetModMgr();
    CTargetEntry** ppTargets = new CTargetEntry*[30];
    int nCount = 0;
    int nCloseCount = 0;
    int nCurrIdx = 0;

    CCreature* pPlayer = g_pAppManager->GetModMgr()->GetPlayer();
    CGameObject* pCurrObj;
    {
        CObjectID oidCurrTarget;
        pPlayer->GetTargeting().GetCurrentTarget(&oidCurrTarget);
        pCurrObj = pModMgr->GetObjectByID(&oidCurrTarget);
    }

    if (pCurrObj != 0) {
        for (int nZoneIdx = 0; nZoneIdx < pPlayer->GetZoneList()->GetCount(); nZoneIdx++) {
            CZone* pZone = pPlayer->m_pZoneList->GetZone(nZoneIdx, 1);
            if (pZone != 0) {
                int nNumInZone = pZone->GetObjects()->GetCount();
                CObjectID oidCand;
                oidCand.m_uID = g_oidInvalid.m_uID;
                CLineOfSightResult losResult;

                for (int nObjIdx = 0; nObjIdx < nNumInZone; nObjIdx++) {
                    oidCand = pZone->m_pObjects->GetObjectID(nObjIdx);
                    CGameObject* pObj = pModMgr->GetObjectByID(&oidCand);
                    if (pObj == 0 || pObj->m_oid == pPlayer->m_oid) {
                        continue;
                    }

                    CVector vPlayerPos = pPlayer->GetPlayerPos();
                    CVector vTargetPos = pObj->GetPosition();
                    vPlayerPos.z += pPlayer->GetStats()->GetEyeHeight();
                    vTargetPos.z += pPlayer->GetStats()->GetEyeHeight();

                    float fMaxDist = pPlayer->GetTargetRange();
                    BOOL bClear = pPlayer->GetArea()->LineOfSight(
                        &vPlayerPos,
                        &vTargetPos,
                        &fMaxDist,
                        pPlayer->GetStats()->GetEyeHeight(),
                        &losResult,
                        pPlayer->m_oid,
                        1);

                    if (bClear != 1 && losResult.m_oidHit != oidCand) {
                        continue;
                    }

                    if ((pObj->m_uFlags & 2) != 0) {
                        continue;
                    }

                    bool bDup = false;
                    for (int k = 0; k < nCount; k++) {
                        CObjectID oidExisting = ppTargets[k]->m_oid;
                        if (oidCand == oidExisting) {
                            bDup = true;
                            break;
                        }
                    }
                    if (bDup) {
                        continue;
                    }

                    if (pObj->AsCreature() != 0) {
                        if (!pPlayer->GetTargeting().CanTarget(pPlayer, pObj->AsCreature())) {
                            continue;
                        }
                    }

                    int nObjType = pObj->GetTypeInfo()->m_nType;
                    if (pObj->AsPlaceable() != 0 ||
                        pObj->AsCreature()->IsHostile(pPlayer) ||
                        nObjType == 8) {
                        if (nCount < 30) {
                            CObjectID oidNow;
                            pPlayer->GetTargeting().GetCurrentTarget(&oidNow);
                            if (pObj->m_oid == oidNow) {
                                nCurrIdx = nCount;
                            }

                            ppTargets[nCount] = new CTargetEntry();
                            ppTargets[nCount]->m_vPos = pObj->GetPosition();
                            ppTargets[nCount]->SetID(oidCand);
                            nCount++;

                            if (pObj->GetDistanceSqTo(pPlayer->GetPlayerPos()) < 36.0f) {
                                nCloseCount++;
                            }
                        } else {
                            g_pEngineGlobals->m_pDebugLog->Assert(
                                0x2b8,
                                ".\\ccombat.cpp",
                                "Too many targets in area. Increase list size.");
                        }
                    }
                }
            }
        }

        if (nCount != 0) {
            BOOL bFewClose = 1;
            if (nCloseCount >= 3) {
                bFewClose = 0;
            }
            int nSel = SelectNextTarget(
                ppTargets,
                nCount,
                nCurrIdx,
                &pPlayer->GetPlayerPos(),
                bCycleRight == 0,
                bFewClose);

            CObjectID oidCheck;
            if (nSel == nCurrIdx &&
                (pPlayer->GetTargeting().GetCurrentTarget(&oidCheck),
                 CObjectID(ppTargets[nSel]->m_oid) == oidCheck)) {
                g_pAppManager->GetGui()->GetHud()->PlayNoSwitchSound();
            } else {
                CObjectID oidNew = ppTargets[nSel]->m_oid;
                pPlayer->SetCurrentTarget(oidNew, 0);
                pPlayer->m_pCombatInput->m_pTargetUI->OnTargetChanged(&pPlayer->m_oid, &oidNew, 0);
                CGuiHud* pHud = g_pAppManager->GetGui()->GetHud();
                pHud->SetTargetObject(pModMgr->GetObjectByID(&oidNew));

                if (!g_pAppManager->m_bInCutscene && !pPlayer->m_pAnimState->IsLocked()) {
                    pPlayer->FaceTarget(0, 1, 0);
                }
            }
        }
    }

    delete[] ppTargets;
}
