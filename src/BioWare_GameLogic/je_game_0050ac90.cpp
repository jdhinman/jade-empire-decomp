// Function: je_game_0050ac90
// Address:  0x0050ac90 (963 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:33:29.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050ac90
/*
 * Notes:
 * `CEffectHandler::OnRemoveStatusEffect(CNWSObject* pTarget, CGameEffect* pEffect)` tears down a status effect when it expires or is dispelled from a creature, reversing speed scaling, animation overrides, AI suppression, duration crust visuals, faction swaps, and HUD/floating status icons.
 * 
 * Parameters & Key Offsets:
 * - `pTarget`: target `CNWSObject*`; validated via virtual `AsCreature()` (`+0x18`) alongside non-null `pEffect`.
 * - `pEffect`: `CGameEffect*` (`+0x18`: `CObjectID m_idCreator`, `+0xd8`: `int m_nStatusRow` indexing 2DA table `0x53`, `+0xf8`: `unsigned int m_nIconId`).
 * - `CNWSCreature`: `+0x08` `CObjectID m_idSelf`, `+0x358` `CAnimState* m_pAnimState`, `+0x52c` `int m_nCurrentAnimId`, `+0x588` `int m_bInCombat`, `+0x620` `CFactionData* m_pFaction` (`+0x7c` `m_nCurrentSubFaction`, `+0x120` `m_nSavedFaction`, `+0x124` `m_nSavedSubFaction`), `+0x65c` `int m_bAIDisabled`, `+0x678` `CStatusManager m_StatusMgr`.
 * 
 * Algorithm & Side Effects:
 * 1. Fetches 2DA table `0x53` (`statuseffects`) from `g_pRules->m_pTables->GetTable(0x53)` and reads `"Status"` for `nStatusRow`. If `nStatus == 0` or `m_StatusMgr.RemoveStatus(nStatus, nStatusRow)` succeeds, notifies `OnStatusRemoved(nStatus, 0, nStatusRow, 2.0f)` and queries `"TimeFactor"`; when `fTimeFactor > 0.0f`, calls `ScaleSpeed(1.0f / fTimeFactor)` to undo the speed multiplier.
 * 2. Reads `"Animation"`: if `> 0`, clears animation overrides (`ClearOverride(-1.0f)`) for non-row-5 effects on living creatures; for row `5` (knockdown/stun), either plays combat recovery animation `0x139` when out of combat, or when in combat without state `7` sets override `0xb4` if `m_nCurrentAnimId == nAnim` else calls `ClearOverride(-1.0f)`.
 * 3. Reads `"DisableAI"` (clears `m_bAIDisabled = 0`), `"DurationCrustEffect"` (invokes `RemoveCrustEffect(m_idSelf, nCrust, 0)`), and `"ChangeFaction"` (restores `m_nSavedFaction` via `GetFactionEntry()->SetFaction(...)`, restores `m_nSavedSubFaction`, and calls `UpdateHostility(m_idCreator, 0)` when `m_idCreator != g_idInvalid`).
 * 4. Removes the status icon from HUD panel `0x21` if `IsPlayerControlled()`, or removes the world-space floating icon via temporary `CStatusFeedback().RemoveFloatingIcon(nIconId, m_idSelf)` when `nIconId > 0`.
 * 
 * Compiler & Codegen Details:
 * - Under MSVC 7.1 `/O2 /EHsc /G7`, `CObjectID`'s self-copy-guarded copy constructor (`if (this != &other) m_nID = other.m_nID`) reproduces the inline argument copy checks before `RemoveCrustEffect`, `UpdateHostility`, and `RemoveFloatingIcon`. Inline getters (`GetAnimState`, `GetCurrentAnimId`, `GetFaction`, `SetSubFaction`/`GetSavedSubFaction`, `GetGuiManager`, `GetIconId`) trigger backward cross-jump tail-merging of `ClearOverride(-1.0f)` and align the scratch-register round-robin phase across all 280 instructions.
 */

struct CObjectID {
    unsigned int m_nID;

    CObjectID() {}
    bool operator!=(const CObjectID& other) const { return m_nID != other.m_nID; }
    CObjectID(const CObjectID& other) {
        if (this != &other) {
            m_nID = other.m_nID;
        }
    }
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pStr);
    ~CExoString();
};

class C2DA {
public:
    int GetFloatEntry(int nRow, const CExoString& sCol, float* pOut);
    int GetIntEntry(int nRow, const CExoString& sCol, int* pOut);
};

class C2DATableList {
public:
    C2DA* GetTable(int nTableId);
};

class CRules {
public:
    C2DATableList* m_pTables; // +0x00
};

class CAnimState {
public:
    void ClearOverride(float fBlend);
    void SetOverrideAnim(int nArg1, int nAnimId);
};

class CStatusManager {
public:
    int RemoveStatus(int nStatus, int nRow);
};

class CFactionData {
public:
    int m_nPad00[31];
    int m_nCurrentSubFaction;  // +0x7c
    int m_nPad80[40];
    int m_nSavedFaction;       // +0x120
    int m_nSavedSubFaction;    // +0x124
    int GetSavedSubFaction() { return m_nSavedSubFaction; }
    void SetSubFaction(int n) { m_nCurrentSubFaction = n; }
};

class CFactionEntry {
public:
    int m_nPad00[2];
    int m_nFactionId; // +0x08

    void ChangeFaction(int nOldFaction, int nNewFaction);
    void SetFaction(int nNewFaction) { ChangeFaction(m_nFactionId, nNewFaction); m_nFactionId = nNewFaction; }
};

class CNWSCreature;

class CNWSObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual CNWSCreature* AsCreature(); // +0x18
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual int IsDead(); // +0x28
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual CFactionEntry* GetFactionEntry(); // +0x7c
};

class CNWSCreature : public CNWSObject {
public:
    int m_nPad04;
    CObjectID m_idSelf;          // +0x08
    int m_nPad0c[211];
    CAnimState* m_pAnimState;    // +0x358
    CAnimState* GetAnimState() { return m_pAnimState; }
    int m_nPad35c[116];
    int m_nCurrentAnimId;        // +0x52c
    int GetCurrentAnimId() { return m_nCurrentAnimId; }
    int m_nPad530[22];
    int m_bInCombat;             // +0x588
    int IsInCombat() { return m_bInCombat; }
    int m_nPad58c[37];
    CFactionData* m_pFaction;    // +0x620
    CFactionData* GetFaction() { return m_pFaction; }
    int m_nPad624[14];
    int m_bAIDisabled;           // +0x65c
    int m_nPad660[6];
    CStatusManager m_StatusMgr;  // +0x678

    void OnStatusRemoved(int nStatus, int nArg2, int nRow, float fArg4);
    void ScaleSpeed(float fScale);
    int HasAnimationState(int nState);
    void PlayCombatAnim(int nAnimId, float fSpeed, int nArg3, int nArg4, int nArg5);
    void UpdateHostility(CObjectID idCreator, int nArg2);
    int IsPlayerControlled();
};

class CGameEffect {
public:
    int m_nPad00[6];
    CObjectID m_idCreator; // +0x18
    int m_nPad1c[47];
    int m_nStatusRow;      // +0xd8
    int m_nPadDc[7];
    unsigned int m_nIconId; // +0xf8
    unsigned int GetIconId() { return m_nIconId; }
};

class CHudStatusPanel {
public:
    void RemoveStatusIcon(unsigned int nIconId, int nArg2);
};

class CGuiManager {
public:
    CHudStatusPanel* GetPanel(int nPanelId);
};

class CAppManager {
public:
    int m_nPad00[45];
    CGuiManager* m_pGuiManager; // +0xb4
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

class CStatusFeedback {
public:
    CStatusFeedback() {}
    virtual ~CStatusFeedback() {}
    void RemoveFloatingIcon(unsigned int nIconId, CObjectID idTarget);
};

extern CRules* g_pRules;
extern CAppManager* g_pAppManager;
extern CObjectID g_idInvalid;
extern int g_nEffectReturnVal;

extern "C" void __cdecl RemoveCrustEffect(CObjectID idTarget, int nEffectId, int nArg3);

class CEffectHandler {
public:
    int OnRemoveStatusEffect(CNWSObject* pTarget, CGameEffect* pEffect);
};

int CEffectHandler::OnRemoveStatusEffect(CNWSObject* pTarget, CGameEffect* pEffect) {
    if (!pTarget || !pTarget->AsCreature() || !pEffect) {
        return g_nEffectReturnVal;
    }

    CNWSCreature* pCreature = pTarget->AsCreature();
    int nStatusRow = pEffect->m_nStatusRow;
    C2DA* pStatus2DA = g_pRules->m_pTables->GetTable(0x53);

    int nStatus = 0;
    pStatus2DA->GetIntEntry(nStatusRow, "Status", &nStatus);
    if (nStatus == 0 || (nStatus > 0 && pCreature->m_StatusMgr.RemoveStatus(nStatus, nStatusRow))) {
        pCreature->OnStatusRemoved(nStatus, 0, nStatusRow, 2.0f);
        float fTimeFactor = 0.0f;
        pStatus2DA->GetFloatEntry(nStatusRow, "TimeFactor", &fTimeFactor);
        if (fTimeFactor > 0.0f) {
            pCreature->ScaleSpeed(1.0f / fTimeFactor);
        }
    }

    int nAnim = 0;
    pStatus2DA->GetIntEntry(nStatusRow, "Animation", &nAnim);
    if (nAnim > 0) {
        if (nStatusRow != 5) {
            if (!pCreature->IsDead()) {
                pCreature->GetAnimState()->ClearOverride(-1.0f);
            }
        } else {
            if (pCreature->m_bInCombat) {
                if (!pCreature->HasAnimationState(7)) {
                    if (pCreature->GetCurrentAnimId() == nAnim) {
                        pCreature->m_pAnimState->SetOverrideAnim(0, 0xb4);
                    } else {
                        pCreature->m_pAnimState->ClearOverride(-1.0f);
                    }
                }
            } else {
                pCreature->PlayCombatAnim(0x139, 1.0f, 0, 0, 0);
            }
        }
    }

    int nDisableAI = 0;
    pStatus2DA->GetIntEntry(nStatusRow, "DisableAI", &nDisableAI);
    if (nDisableAI > 0) {
        pCreature->m_bAIDisabled = 0;
    }

    int nCrust = 0;
    pStatus2DA->GetIntEntry(nStatusRow, "DurationCrustEffect", &nCrust);
    if (nCrust > 0) {
        RemoveCrustEffect(pCreature->m_idSelf, nCrust, 0);
    }

    int nChangeFaction = 0;
    pStatus2DA->GetIntEntry(nStatusRow, "ChangeFaction", &nChangeFaction);
    if (nChangeFaction > 0) {
        pCreature->GetFactionEntry()->SetFaction(pCreature->GetFaction()->m_nSavedFaction);
        pCreature->m_pFaction->SetSubFaction(pCreature->m_pFaction->GetSavedSubFaction());
        if (pEffect->m_idCreator != g_idInvalid) {
            pCreature->UpdateHostility(pEffect->m_idCreator, 0);
        }
    }

    if (pCreature->IsPlayerControlled()) {
        if (g_pAppManager->GetGuiManager()->GetPanel(0x21)) {
            g_pAppManager->m_pGuiManager->GetPanel(0x21)->RemoveStatusIcon(pEffect->GetIconId(), 0);
        }
    } else {
        unsigned int nIconId = pEffect->GetIconId();
        if (nIconId > 0) {
            CStatusFeedback().RemoveFloatingIcon(nIconId, pCreature->m_idSelf);
        }
    }

    return g_nEffectReturnVal;
}
