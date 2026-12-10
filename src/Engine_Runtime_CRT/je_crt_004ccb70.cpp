// Function: je_crt_004ccb70
// Address:  0x004ccb70 (1379 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:05:24.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ccb70
/*
 * Notes:
 * CCreature::ExitCombat (0x004ccb70, 1,379 bytes) transitions a creature out of active combat mode in Jade Empire, tearing down targeting UI, recording combat-style usage telemetry, restoring detached head-bone attachments, updating style indices and animation states, triggering appearance exit effects, and notifying the active area.
 * 
 * Parameters and key structures:
 * - this (ECX): CCreature (4-byte packed) with CGameObjectId m_ObjectId (+0x08), m_pAttachedHeadObj (+0x360), m_bField394 (+0x394), CExoArrayList<CCombatStyle*> m_aStyles (+0x464), m_nActiveStyleIndex (+0x584), m_bInCombat (+0x588), CCombatTracker m_CombatTracker (+0x58c), m_nField614/618 (+0x614/+0x618), CCombatData* m_pCombatData (+0x620), m_nPreferredStyleId (+0x628), m_nSavedStyleCount (+0x630), uint64_t m_nCombatStartTime (+0x638), m_nField664 (+0x664), m_nCombatEffectId (+0x66c), and CAnimStateController m_AnimController (+0x678).
 * - bSkipReset (stack +0x4): when non-zero on a player-controlled creature, skips ResetCombatState (0x4d8b90).
 * - g_pGameApp (0x76c924): accesses m_pModule (+0xa0), m_pRules (+0xac -> m_pData +0x0c -> 188-byte stride CStyleTable at +0x4c), m_pGui (+0xb4), and m_pTimer (+0xd0).
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if !m_bInCombat; otherwise constructs two local CExoString temporaries ("HDO:\\Data\\" and empty) under a 2-state SEH frame and checks virtual IsActive (vtable +0x94).
 * 2. Clears player targeting (+0x998 on GetPlayerController) and closes GUI panel 0x65 if open; resets combat state, clears targets, and enters action state 0x54 (2.0f).
 * 3. Accumulates elapsed microsecond delta converted to seconds (* 1e-6f) into the active selectable combat style's m_fUsageTime (+0x70).
 * 4. Resets m_CombatTracker target to CGameObjectId::GetInvalid() for player controllers, calls OnExitCombat, detaches m_pAttachedHeadObj from model slot 0xff, and restores "headbone" visibility on slots 0xff and 0xfe.
 * 5. Clears fields +0x614/+0x618, notifies OnStyleDeactivated when valid, handles saved styles (pushing anim state 0x57 or removing the style and re-selecting m_nPreferredStyleId), notifies/resets m_pCombatData, dispatches up to four TriggerCombatEffect calls from the 188-byte appearance table (+0x7c, +0x80, +0x78) and m_nCombatEffectId, clears buffs/visuals, updates area state byte (+0x1144), and invokes OnPostExitCombat(0).
 * 
 * Compiler details:
 * Compiled with MSVC 7.1 (/O2 /EHsc /G7). CCreature uses 4-byte packing around uint64_t m_nCombatStartTime; CGameObjectId::GetInvalid() sinks the global invalid-ID load into the self-checked copy branch; caching CRulesManager* before virtual GetAppearanceId keeps it in EBP; and loading m_pCombatData into a local after PushState aligns the scratch-register phase across L222..L291 for an exact 434/434 instruction match.
 */

extern uint32_t g_nInvalidObjectId;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* pText);
    ~CExoString();
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;     // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pElements;       // +0x08

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
    T& GetElement(int32_t nIndex);
};

struct CGameObjectId {
    uint32_t m_nId;

    CGameObjectId() : m_nId(g_nInvalidObjectId) {}
    CGameObjectId(uint32_t nId) : m_nId(nId) {}
    CGameObjectId(const CGameObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
    static CGameObjectId GetInvalid() {
        CGameObjectId id;
        return id;
    }
};

extern "C" void __cdecl TriggerCombatEffect(CGameObjectId objId, int32_t nEffectId, int32_t nParam3);

struct CStyleTableEntry {
    unsigned char m_pad00[0x78];
    int32_t m_nEvent78; // +0x78
    int32_t m_nEvent7C; // +0x7c
    int32_t m_nEvent80; // +0x80
    unsigned char m_pad84[0x38]; // size = 0xbc (188 bytes)
};

struct CStyleTable {
    CStyleTableEntry* m_pEntries; // +0x00
    uint32_t m_nCount;            // +0x04

    CStyleTableEntry* GetEntry(uint32_t nIndex) {
        if (nIndex < m_nCount) {
            return &m_pEntries[nIndex];
        }
        return 0;
    }
};

struct CRulesData {
    unsigned char m_pad00[0x4c];
    CStyleTable m_StyleTable; // +0x4c
};

struct CRulesManager {
    unsigned char m_pad00[0x0c];
    CRulesData* m_pData; // +0x0c

    CStyleTableEntry* GetAppearanceEntry(uint32_t nIndex) {
        return m_pData->m_StyleTable.GetEntry(nIndex);
    }
};

struct CGameTimer {
    uint64_t GetTimeUsec();
};

struct CGuiManager {
    int32_t IsPanelOpen(int32_t nPanelId);
    void ClosePanel(int32_t nPanelId);
};

class CCreature;

struct CArea {
    unsigned char m_pad00[0x1144];
    uint8_t m_nAreaStateByte; // +0x1144

    int32_t ContainsCreature(CCreature* pCreature);
    void UpdateAreaState(int32_t nState, int32_t nFlag);
    uint8_t GetAreaState() const { return m_nAreaStateByte; }
};

struct CModuleManager {
    CArea* GetCurrentArea();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CModuleManager* m_pModule; // +0xa0
    unsigned char m_padA4[0x08];
    CRulesManager* m_pRules;   // +0xac
    unsigned char m_padB0[0x04];
    CGuiManager* m_pGui;       // +0xb4
    unsigned char m_padB8[0x18];
    CGameTimer* m_pTimer;      // +0xd0
};

extern CGameApp* g_pGameApp;

struct CTargetingSystem {
    void ClearTarget(int32_t nParam);
};

struct CPlayerController {
    unsigned char m_pad00[0x998];
    CTargetingSystem m_Targeting; // +0x998

    CTargetingSystem* GetTargeting() { return &m_Targeting; }
};

struct CCombatStyle {
    uint32_t m_nRawId; // +0x00
    unsigned char m_pad04[0x6c];
    float m_fUsageTime; // +0x70

    int32_t IsSelectable() const {
        return (~(m_nRawId >> 31)) & 1;
    }
};

struct CCombatTracker {
    void SetTarget(CGameObjectId objId, int32_t nFlag);
    void ClearTarget() {
        SetTarget(CGameObjectId::GetInvalid(), 0);
    }
    void OnExitCombat(CCreature* pCreature);
};

struct CCombatData {
    unsigned char m_pad00[0xe0];
    int32_t m_bFlagE0; // +0xe0

    void NotifyExit(CGameObjectId selfId, CGameObjectId targetId, int32_t nFlag);
    void ResetState();
};

struct CAnimStateController {
    int32_t HasState(int32_t nState);
    int32_t PushState(int32_t nState, int32_t nParam2, int32_t nParam3, int32_t nParam4);
};

class CAurObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void SetFlag40(int32_t nVal); // +0x40 (16)
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25();
    virtual void DetachObject(void* pObj); // +0x68 (26)
    virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38();
    virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42();
    virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46();
    virtual void V47(); virtual void V48(); virtual void V49(); virtual void V50();
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62();
    virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66();
    virtual void V67(); virtual void V68(); virtual void V69(); virtual void V70();
    virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74();
    virtual void V75(); virtual void V76(); virtual void V77(); virtual void V78();
    virtual void V79(); virtual void V80(); virtual void V81(); virtual void V82();
    virtual void V83(); virtual void V84(); virtual void V85(); virtual void V86();
    virtual void V87(); virtual void V88(); virtual void V89(); virtual void V90();
    virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94();
    virtual void V95(); virtual void V96(); virtual void V97(); virtual void V98();
    virtual void V99(); virtual void V100(); virtual void V101(); virtual void V102();
    virtual void V103(); virtual void V104(); virtual void V105(); virtual void V106();
    virtual void V107();
    virtual void SetNodeVisible(const char* szNode, int32_t bVisible); // +0x1b0 (108)
};

class CModelContainer {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual CAurObject* GetSlot(int32_t nSlot); // +0x0c (3)
};

#pragma pack(push, 4)
class CCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual CPlayerController* GetPlayerController(); // +0x28 (10)
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36();
    virtual int32_t IsActive(); // +0x94 (37)
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50();
    virtual CModelContainer* GetModelContainer(); // +0xcc (51)
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68();
    virtual void OnPostExitCombat(int32_t nFlag); // +0x114 (69)
    virtual void V70();
    virtual uint32_t GetAppearanceId(); // +0x11c (71)

    unsigned char m_pad04[0x04];
    CGameObjectId m_ObjectId;                   // +0x08
    unsigned char m_pad0C[0x354];
    void* m_pAttachedHeadObj;                   // +0x360
    unsigned char m_pad364[0x30];
    int32_t m_bField394;                        // +0x394
    unsigned char m_pad398[0xcc];
    CExoArrayList<CCombatStyle*> m_aStyles;     // +0x464
    unsigned char m_pad470[0x114];
    int32_t m_nActiveStyleIndex;                // +0x584
    int32_t m_bInCombat;                        // +0x588
    CCombatTracker m_CombatTracker;             // +0x58c (1 byte)
    unsigned char m_pad58D[0x87];
    int32_t m_nField614;                        // +0x614
    int32_t m_nField618;                        // +0x618
    unsigned char m_pad61C[0x04];
    CCombatData* m_pCombatData;                 // +0x620
    unsigned char m_pad624[0x04];
    uint32_t m_nPreferredStyleId;               // +0x628
    unsigned char m_pad62C[0x04];
    int32_t m_nSavedStyleCount;                 // +0x630
    unsigned char m_pad634[0x04];
    uint64_t m_nCombatStartTime;                // +0x638
    unsigned char m_pad640[0x24];
    int32_t m_nField664;                        // +0x664
    unsigned char m_pad668[0x04];
    int32_t m_nCombatEffectId;                  // +0x66c
    unsigned char m_pad670[0x08];
    CAnimStateController m_AnimController;      // +0x678

    int32_t IsPlayerControlled();
    void ResetCombatState();
    void ClearCombatTargets();
    void SetActionState(int32_t nAction, int32_t nParam2, int32_t nParam3, float fDuration);
    void OnStyleDeactivated();
    void FinishCombatExit();
    void RemoveCombatStyleAt(int32_t nIndex);
    void ClearCombatEffects();
    void ClearActiveBuffs();
    void UpdateCombatVisuals();

    void ExitCombat(int32_t bSkipReset);
};
#pragma pack(pop)

void CCreature::ExitCombat(int32_t bSkipReset) {
    int32_t bInCombat = m_bInCombat;
    if (!bInCombat) {
        return;
    }

    CExoString sDataPath("HDO:\\Data\\");
    CExoString sUnused;

    if (IsActive()) {
        if (GetPlayerController() && GetPlayerController()->GetTargeting()) {
            GetPlayerController()->GetTargeting()->ClearTarget(0);
        }

        if (GetPlayerController() && g_pGameApp->m_pGui->IsPanelOpen(0x65)) {
            g_pGameApp->m_pGui->ClosePanel(0x65);
        }

        if (!bSkipReset || !IsPlayerControlled()) {
            ResetCombatState();
        }

        ClearCombatTargets();
        SetActionState(0x54, 0, -1, 2.0f);

        if (m_nActiveStyleIndex >= 0 && m_aStyles.GetElement(m_nActiveStyleIndex)->IsSelectable()) {
            float fElapsed = (float)(g_pGameApp->m_pTimer->GetTimeUsec() - m_nCombatStartTime) * 1.0e-6f;
            m_aStyles.GetElement(m_nActiveStyleIndex)->m_fUsageTime += fElapsed;
        }

        if (GetPlayerController()) {
            m_CombatTracker.ClearTarget();
        }
        m_CombatTracker.OnExitCombat(this);

        CModelContainer* pContainer = GetModelContainer();
        if (pContainer && m_pAttachedHeadObj) {
            CAurObject* pMainObj = pContainer->GetSlot(0xff);
            pMainObj->DetachObject(m_pAttachedHeadObj);
            m_pAttachedHeadObj = 0;
            pMainObj->SetNodeVisible("headbone", 1);
            if (!IsPlayerControlled()) {
                pMainObj->SetFlag40(0);
                if (pContainer->GetSlot(0xfe)) {
                    pContainer->GetSlot(0xfe)->SetFlag40(0);
                    pContainer->GetSlot(0xfe)->SetNodeVisible("headbone", 1);
                }
            }
        }

        m_nField614 = 0;
        m_nField618 = 0;
        if (m_nActiveStyleIndex != -1 && m_bField394 == 0 && m_nActiveStyleIndex != m_aStyles.m_nCount &&
            m_aStyles.GetElement(m_nActiveStyleIndex)->IsSelectable()) {
            OnStyleDeactivated();
        }

        if (m_nSavedStyleCount > 0) {
            if (m_bInCombat) {
                if (!m_AnimController.HasState(0x57)) {
                    m_AnimController.PushState(0x57, -1, -1, 0);
                    CCombatData* pData = m_pCombatData;
                    pData->m_bFlagE0 = 1;
                }
                FinishCombatExit();
            } else {
                RemoveCombatStyleAt(m_nActiveStyleIndex);
                int32_t i;
                for (i = 0; i < m_aStyles.m_nCount; i++) {
                    if (m_aStyles[i]->m_nRawId == m_nPreferredStyleId) {
                        break;
                    }
                }
                if (i != m_aStyles.m_nCount && m_aStyles.GetElement(i)->IsSelectable()) {
                    m_nActiveStyleIndex = i;
                } else {
                    m_nActiveStyleIndex = 0;
                }
            }
        }

        m_pCombatData->NotifyExit(m_ObjectId, CGameObjectId(0), 0);
        m_pCombatData->ResetState();
        ClearCombatEffects();

        CRulesManager* pRules1 = g_pGameApp->m_pRules;
        int32_t nEv7C = pRules1->GetAppearanceEntry(GetAppearanceId())->m_nEvent7C;
        if (nEv7C > 0) {
            TriggerCombatEffect(m_ObjectId, nEv7C, 0);
        }

        CRulesManager* pRules2 = g_pGameApp->m_pRules;
        int32_t nEv80 = pRules2->GetAppearanceEntry(GetAppearanceId())->m_nEvent80;
        if (nEv80 > 0) {
            TriggerCombatEffect(m_ObjectId, nEv80, 0);
        }

        CRulesManager* pRules3 = g_pGameApp->m_pRules;
        int32_t nEv78 = pRules3->GetAppearanceEntry(GetAppearanceId())->m_nEvent78;
        if (nEv78 > 0) {
            TriggerCombatEffect(m_ObjectId, nEv78, 0);
        }

        if (m_nCombatEffectId > 0) {
            TriggerCombatEffect(m_ObjectId, m_nCombatEffectId, 0);
        }

        ClearActiveBuffs();
        UpdateCombatVisuals();
        m_nField664 = -1;

        CArea* pArea = g_pGameApp->m_pModule->GetCurrentArea();
        if (pArea && pArea->ContainsCreature(this) && !IsPlayerControlled()) {
            uint8_t nState = pArea->GetAreaState();
            pArea->UpdateAreaState(nState, 0);
        }

        OnPostExitCombat(0);
    }
}
