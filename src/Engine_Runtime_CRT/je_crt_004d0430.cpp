// Function: je_crt_004d0430
// Address:  0x004d0430 (895 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:58:17.142Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d0430
/*
 * Notes:
 * CCreature::EnterCombatMode (VA 0x004d0430, 895 bytes, Engine_Runtime_CRT.cpp) transitions a creature into active combat mode, resetting combat counters, activating animation layers, selecting an available combat style, registering the creature with its squad manager, and notifying the player target HUD.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (ECX): `CCreature*` with `m_oidObject` (+0x08), `m_pCombatState` (+0x358, `m_bInCombat` at +0x34c), `m_styleList` (+0x464, `m_nCount` at +0x00), `m_wCombatCounter` (+0x4f6), `m_nCurrentStyleIndex` (+0x584), `m_bCombatDisabled` (+0x588), `m_partyInfo` (+0x58c), stats (+0x5b8..+0x5c4), `m_pSquadManager` (+0x620), `uint64_t m_n64CombatStartTime` (+0x638), `m_flagTracker` (+0x678), and `m_bTargetHudFlag` (+0x1144).
 * 
 * Algorithm & Side Effects:
 * 1. Returns early if `m_bCombatDisabled != 0`. Clears combat stats `+0x5b8..+0x5c4` and `m_wCombatCounter`, then returns if `GetLifeState() != 1` (vtable +0x90) or if `m_flagTracker` has flag `9` or `8`.
 * 2. Removes effect `0x57`, records `m_n64CombatStartTime = g_pApp->m_pTimer->GetCurrentTime64()`, calls `SetCombatReady(1)`, clears target (`g_oidInvalid`), and notifies `GetAiController()->OnCombatStart()`.
 * 3. If `GetAnimController()` is non-null, refreshes combat animation, activates layers `0xff` and optional `0xfe` (disabling `"headbone"` look-at when `m_nCutsceneCount <= 0 && !IsCutsceneControlled()`), resets `m_pCombatState`, sets `m_bInCombat = 1`, and sets timer `-1.0f`.
 * 4. Selects a combat style: if `GetCurrentStyleEntry()->IsAvailable()` (bit 31 clear), applies `m_nCurrentStyleIndex`; else if `m_nCurrentStyleIndex < 0`, resets it to `0` and applies slot `0` if available; otherwise scans `m_styleList` for the first available style and applies it via `SetActiveStyle(styleId, subType, slotIndex, 1)`.
 * 5. Registers with `m_pSquadManager`: `AddMember(m_oidObject)` for NPCs, or `AddPlayer(m_oidObject, m_partyInfo.GetLeader(), 0)` plus `OnPlayerCombatStart()` and `UpdateTargets()` for the player.
 * 6. If the player targets `this`, calls `pPlayer->UpdateTargetHud(pPlayer->m_bTargetHudFlag)`, then tail-calls `FinalizeCombatEnter()`.
 * 
 * Compiler Codegen Notes:
 * The 8-byte alignment of `uint64_t m_n64CombatStartTime` places 4 bytes of padding after `vptr`. Returning `uint32_t` from `IsAvailable()` emits 32-bit `shr/not/test cl,1`, and forwarding `GetLeaderId()` through inline `CPartyComponent::GetLeader()` emits `mov eax, esp; push eax` for the sret slot across all 280 matched instructions.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    inline CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

extern uint32_t g_oidInvalid;

struct CFlagTracker {
    int HasFlag(int nFlag);
};

struct CGameTimer {
    uint64_t GetCurrentTime64();
};

struct CAiController {
    void OnCombatStart();
};

struct CAnimLayer {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual void VPad10() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual void VPad13() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void SetActive(int bActive) = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual void VPad19() = 0;
    virtual void VPad20() = 0;
    virtual void VPad21() = 0;
    virtual void VPad22() = 0;
    virtual void VPad23() = 0;
    virtual void VPad24() = 0;
    virtual void VPad25() = 0;
    virtual void VPad26() = 0;
    virtual void VPad27() = 0;
    virtual void VPad28() = 0;
    virtual void VPad29() = 0;
    virtual void VPad30() = 0;
    virtual void VPad31() = 0;
    virtual void VPad32() = 0;
    virtual void VPad33() = 0;
    virtual void VPad34() = 0;
    virtual void VPad35() = 0;
    virtual void VPad36() = 0;
    virtual void VPad37() = 0;
    virtual void VPad38() = 0;
    virtual void VPad39() = 0;
    virtual void VPad40() = 0;
    virtual void VPad41() = 0;
    virtual void VPad42() = 0;
    virtual void VPad43() = 0;
    virtual void VPad44() = 0;
    virtual void VPad45() = 0;
    virtual void VPad46() = 0;
    virtual void VPad47() = 0;
    virtual void VPad48() = 0;
    virtual void VPad49() = 0;
    virtual void VPad50() = 0;
    virtual void VPad51() = 0;
    virtual void VPad52() = 0;
    virtual void VPad53() = 0;
    virtual void VPad54() = 0;
    virtual void VPad55() = 0;
    virtual void VPad56() = 0;
    virtual void VPad57() = 0;
    virtual void VPad58() = 0;
    virtual void VPad59() = 0;
    virtual void VPad60() = 0;
    virtual void VPad61() = 0;
    virtual void VPad62() = 0;
    virtual void VPad63() = 0;
    virtual void VPad64() = 0;
    virtual void VPad65() = 0;
    virtual void VPad66() = 0;
    virtual void VPad67() = 0;
    virtual void VPad68() = 0;
    virtual void VPad69() = 0;
    virtual void VPad70() = 0;
    virtual void VPad71() = 0;
    virtual void VPad72() = 0;
    virtual void VPad73() = 0;
    virtual void VPad74() = 0;
    virtual void VPad75() = 0;
    virtual void VPad76() = 0;
    virtual void VPad77() = 0;
    virtual void VPad78() = 0;
    virtual void VPad79() = 0;
    virtual void VPad80() = 0;
    virtual void VPad81() = 0;
    virtual void VPad82() = 0;
    virtual void VPad83() = 0;
    virtual void VPad84() = 0;
    virtual void VPad85() = 0;
    virtual void VPad86() = 0;
    virtual void VPad87() = 0;
    virtual void VPad88() = 0;
    virtual void VPad89() = 0;
    virtual void VPad90() = 0;
    virtual void VPad91() = 0;
    virtual void VPad92() = 0;
    virtual void VPad93() = 0;
    virtual void VPad94() = 0;
    virtual void VPad95() = 0;
    virtual void VPad96() = 0;
    virtual void VPad97() = 0;
    virtual void VPad98() = 0;
    virtual void VPad99() = 0;
    virtual void VPad100() = 0;
    virtual void VPad101() = 0;
    virtual void VPad102() = 0;
    virtual void VPad103() = 0;
    virtual void VPad104() = 0;
    virtual void VPad105() = 0;
    virtual void VPad106() = 0;
    virtual void VPad107() = 0;
    virtual void SetBoneLookAt(const char* pszBone, int bEnable) = 0;
};

struct CAnimController {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual CAnimLayer* GetLayer(int nLayer) = 0;
};

struct CCombatStyleEntry {
    int32_t m_nStyleId;
    uint8_t m_pad04;
    uint8_t m_nSubType;

    inline uint32_t IsAvailable() const {
        return (~((uint32_t)m_nStyleId >> 31)) & 1;
    }
};

struct CStyleList {
    int m_nCount;

    CCombatStyleEntry** GetEntry(int nIndex);
};

struct CCombatStateMachine {
    uint8_t m_pad00[0x34c];
    int m_bInCombat;

    void ResetState(int a, int b);
    void SetTimer(float fVal);
    void SetActiveStyle(int32_t nStyleId, uint8_t nSubType, int nSlotIndex, int bApply);
};

struct CPartyComponent {
    CObjectId GetLeaderId();
    inline CObjectId GetLeader() { return GetLeaderId(); }
};

struct CSquadManager {
    void AddMember(CObjectId oid);
    void AddPlayer(CObjectId oid, CObjectId oidLeader, int bFlag);
    void OnPlayerCombatStart();
    void UpdateTargets();
};

class CCreature;

struct CGameWorld {
    uint8_t m_pad00[0x1ec];
    uint32_t m_nCutsceneCount;

    CCreature* GetPlayerCreature();
};

struct CAppBase {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld;
    uint8_t m_padA4[0x2c];
    CGameTimer* m_pTimer;
    inline CGameWorld* GetWorld() const { return m_pWorld; }
};

extern CAppBase* g_pApp;

class CCreature {
public:
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual int IsPlayer() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual void VPad13() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void VPad16() = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual void VPad19() = 0;
    virtual void VPad20() = 0;
    virtual void VPad21() = 0;
    virtual void VPad22() = 0;
    virtual void VPad23() = 0;
    virtual void VPad24() = 0;
    virtual void VPad25() = 0;
    virtual void VPad26() = 0;
    virtual void VPad27() = 0;
    virtual void VPad28() = 0;
    virtual void VPad29() = 0;
    virtual void VPad30() = 0;
    virtual CAiController* GetAiController() = 0;
    virtual void VPad32() = 0;
    virtual void VPad33() = 0;
    virtual void VPad34() = 0;
    virtual void VPad35() = 0;
    virtual int GetLifeState() = 0;
    virtual void VPad37() = 0;
    virtual void VPad38() = 0;
    virtual void VPad39() = 0;
    virtual void VPad40() = 0;
    virtual void VPad41() = 0;
    virtual void VPad42() = 0;
    virtual void VPad43() = 0;
    virtual void VPad44() = 0;
    virtual void VPad45() = 0;
    virtual void VPad46() = 0;
    virtual void VPad47() = 0;
    virtual void VPad48() = 0;
    virtual void VPad49() = 0;
    virtual void VPad50() = 0;
    virtual CAnimController* GetAnimController() = 0;
    virtual void VPad52() = 0;
    virtual void VPad53() = 0;
    virtual void VPad54() = 0;
    virtual void VPad55() = 0;
    virtual void VPad56() = 0;
    virtual void VPad57() = 0;
    virtual void VPad58() = 0;
    virtual void VPad59() = 0;
    virtual void VPad60() = 0;
    virtual void VPad61() = 0;
    virtual void VPad62() = 0;
    virtual void VPad63() = 0;
    virtual void VPad64() = 0;
    virtual void VPad65() = 0;
    virtual void VPad66() = 0;
    virtual void VPad67() = 0;
    virtual void VPad68() = 0;
    virtual void SetCombatReady(int bReady) = 0;
    virtual void VPad70() = 0;
    virtual void VPad71() = 0;
    virtual void VPad72() = 0;
    virtual void VPad73() = 0;
    virtual void VPad74() = 0;
    virtual void VPad75() = 0;
    virtual void VPad76() = 0;
    virtual void VPad77() = 0;
    virtual void VPad78() = 0;
    virtual CCombatStyleEntry* GetCurrentStyleEntry() = 0;

    CObjectId m_oidObject;
    uint8_t m_pad0c[0x34c];
    CCombatStateMachine* m_pCombatState;
    uint8_t m_pad35c[0x108];
    CStyleList m_styleList;
    uint8_t m_pad468[0x8e];
    uint16_t m_wCombatCounter;
    uint8_t m_pad4f8[0x8c];
    int m_nCurrentStyleIndex;
    int m_bCombatDisabled;
    CPartyComponent m_partyInfo;
    uint8_t m_pad58d[0x2b];
    int m_nStat5B8;
    int m_nStat5BC;
    int m_nStat5C0;
    int m_nStat5C4;
    uint8_t m_pad5c8[0x58];
    CSquadManager* m_pSquadManager;
    uint8_t m_pad624[0x14];
    uint64_t m_n64CombatStartTime;
    uint8_t m_pad640[0x38];
    CFlagTracker m_flagTracker;
    uint8_t m_pad679[0xacb];
    uint8_t m_bTargetHudFlag;

    void RemoveEffect(int nEffectId, int a2, int a3, int nFlags);
    void SetTargetObject(uint32_t oid, int a2, int a3);
    void RefreshCombatAnim();
    int IsCutsceneControlled();
    int IsTargetOf(CCreature* pOther);
    void UpdateTargetHud(int bFlag);
    void FinalizeCombatEnter();

    inline int IsCombatDisabled() const { return m_bCombatDisabled; }
    inline CCombatStateMachine* GetCombatState() const { return m_pCombatState; }
    void EnterCombatMode();
};

void CCreature::EnterCombatMode() {
    if (IsCombatDisabled() != 0) {
        return;
    }

    m_nStat5B8 = 0;
    m_nStat5BC = 0;
    m_nStat5C0 = 0;
    m_nStat5C4 = 0;
    m_wCombatCounter = 0;

    if (GetLifeState() != 1) {
        return;
    }

    if (m_flagTracker.HasFlag(9) || m_flagTracker.HasFlag(8)) {
        return;
    }

    RemoveEffect(0x57, 0, -1, 0x40000000);
    m_n64CombatStartTime = g_pApp->m_pTimer->GetCurrentTime64();
    SetCombatReady(1);
    SetTargetObject(g_oidInvalid, 0, 0);
    GetAiController()->OnCombatStart();

    if (GetAnimController()) {
        CAnimController* pAnim = GetAnimController();
        RefreshCombatAnim();
        CAnimLayer* pLayer = pAnim->GetLayer(0xff);
        if (g_pApp->GetWorld()->m_nCutsceneCount <= 0 && !IsCutsceneControlled()) {
            pLayer->SetBoneLookAt("headbone", 0);
        }
        pLayer->SetActive(1);

        if (pAnim->GetLayer(0xfe)) {
            pAnim->GetLayer(0xfe)->SetActive(1);
            if (g_pApp->GetWorld()->m_nCutsceneCount <= 0 && !IsCutsceneControlled()) {
                pAnim->GetLayer(0xfe)->SetBoneLookAt("headbone", 0);
            }
        }

        GetCombatState()->ResetState(0, 0);
        GetCombatState()->m_bInCombat = 1;
        GetCombatState()->SetTimer(-1.0f);
    }

    if (GetCurrentStyleEntry()->IsAvailable()) {
        CCombatStateMachine* pCombat = m_pCombatState;
        pCombat->SetActiveStyle(
            (*m_styleList.GetEntry(m_nCurrentStyleIndex))->m_nStyleId,
            (*m_styleList.GetEntry(m_nCurrentStyleIndex))->m_nSubType,
            m_nCurrentStyleIndex,
            1);
    } else {
        if (m_nCurrentStyleIndex < 0 && (m_nCurrentStyleIndex = 0, m_styleList.m_nCount != 0) && (*m_styleList.GetEntry(0))->IsAvailable()) {
            CCombatStateMachine* pCombat = m_pCombatState;
            pCombat->SetActiveStyle(
                (*m_styleList.GetEntry(m_nCurrentStyleIndex))->m_nStyleId,
                (*m_styleList.GetEntry(m_nCurrentStyleIndex))->m_nSubType,
                m_nCurrentStyleIndex,
                1);
        } else {
            for (int i = 0; i < m_styleList.m_nCount; ++i) {
                if ((*m_styleList.GetEntry(i))->IsAvailable()) {
                    m_nCurrentStyleIndex = i;
                    CCombatStateMachine* pCombat = m_pCombatState;
                    pCombat->SetActiveStyle(
                        (*m_styleList.GetEntry(m_nCurrentStyleIndex))->m_nStyleId,
                        (*m_styleList.GetEntry(m_nCurrentStyleIndex))->m_nSubType,
                        m_nCurrentStyleIndex,
                        1);
                    break;
                }
            }
        }
    }

    if (!IsPlayer()) {
        m_pSquadManager->AddMember(m_oidObject);
    } else {
        m_pSquadManager->AddPlayer(m_oidObject, m_partyInfo.GetLeader(), 0);
        m_pSquadManager->OnPlayerCombatStart();
        m_pSquadManager->UpdateTargets();
    }

    CCreature* pPlayer = g_pApp->GetWorld()->GetPlayerCreature();
    if (pPlayer && pPlayer->IsTargetOf(this)) {
        pPlayer->UpdateTargetHud(pPlayer->m_bTargetHudFlag);
    }

    FinalizeCombatEnter();
}
