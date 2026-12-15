// Function: je_game_00543030
// Address:  0x00543030 (464 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:03:40.759Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543030
/*
 * Notes:
 * CCombatStyleUI::SelectStyle (464 B, __thiscall) switches the player's active combat style in the HUD/combat controller, updates slot activation, refreshes the player's appearance-based sound set, and optionally triggers the style-switch sound.
 * 
 * Parameters: nStyleId (int32_t, arg1) and bPlayTransition (int32_t, arg2).
 * 
 * Algorithm & Offsets:
 * - If !m_bForceStyleUpdate (+0x1848) and m_nActiveStyleId (+0x1844) == nStyleId, returns early when !bPlayTransition, otherwise suppresses transition sound (bPlaySound = 0). Clears m_bForceStyleUpdate.
 * - Fetches player creature via g_pAppManager->m_pGameWorld->GetPlayerCreature() (0x424700), resolves slot via FindStyleSlot(nStyleId) (0x540cb0), masks bPlaySound &= pPlayer->m_bInCombat (+0x588), and calls UpdateStyleDisplay(nStyleId) (0x540f70).
 * - If m_nActiveStyleId >= 0 && bPlaySound && pPlayer->m_bInCombat, calls DeactivateStyleSlot(nSlot) (0x5412e0). Calls ActivateStyleSlot(nSlot) (0x541a60) and stores m_nActiveStyleId = nStyleId.
 * - Returns early if pWorld->m_nCutsceneDepth (+0x1ec, uint32_t) > 0 or m_bLoadingArea (+0x318) != 0.
 * - Looks up "DefaultSoundSet" in the appearance 2DA (0x40ab00, 0x658370) using the player's appearance ID (overridden by property 0x1d if present). Applies SetSoundSet (0x4acdc0) either before or after the style-switch sound depending on property 0x48.
 * - When bPlaySound is set, bounds-checks (uint32_t)nStyleId against the 0xbc-byte style entry array at g_pAppManager->GetRulesData()->m_pStyleData->m_styles (+0x4c) and calls PlayStyleSwitchSound (0x543200) if m_pSoundInfo is non-null.
 * 
 * Codegen: Scoped CExoString("DefaultSoundSet") yields the 0x18-byte local frame; inline GetRulesData() aligns the scratch register phase for the 47*4 (0xbc) stride index calculation.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
};

class CStyleSoundInfo {
public:
    unsigned char m_pad000[0x10];
    CExoString m_sSwitchSound;
};

struct CStyleEntry {
    CStyleSoundInfo* m_pSoundInfo;
    unsigned char m_pad004[0xb8];
};

struct CStyleArray {
    CStyleEntry* m_pEntries;
    uint32_t m_nCount;
};

class CStyleData {
public:
    unsigned char m_pad000[0x4c];
    CStyleArray m_styles;
};

class CRulesData {
public:
    unsigned char m_pad000[0xc];
    CStyleData* m_pStyleData;
};

class CGameCreature {
public:
    unsigned char m_pad000[0x588];
    int32_t m_bInCombat;

    int32_t GetAppearanceId();
    int32_t HasProperty(int32_t nPropId);
    int32_t GetPropertyInt(int32_t nPropId);
    void SetSoundSet(const CExoString* pSoundSet);
    void PlayStyleSwitchSound(const CExoString* pSoundName);
};

class CGameWorld {
public:
    unsigned char m_pad000[0x1ec];
    uint32_t m_nCutsceneDepth;
    unsigned char m_pad1f0[0x128];
    int32_t m_bLoadingArea;

    CGameCreature* GetPlayerCreature();
};

class CAppManager {
public:
    unsigned char m_pad000[0xa0];
    CGameWorld* m_pGameWorld;
    unsigned char m_pad0a4[0x8];
    CRulesData* m_pRulesData;
    CRulesData* GetRulesData() { return m_pRulesData; }
};

extern CAppManager* g_pAppManager;

class CTwoDimArray {
public:
    void GetStringEntry(int32_t nRow, const CExoString& sColumn, CExoString* pOut);
};

class CRulesTableManager {
public:
    CTwoDimArray* GetAppearance2DA();
};

class CServerExoApp {
public:
    CRulesTableManager* m_pRules;
};

extern CServerExoApp* g_pServerExoApp;

class CCombatStyleUI {
public:
    unsigned char m_pad000[0x1844];
    int32_t m_nActiveStyleId;
    int32_t m_bForceStyleUpdate;

    int32_t FindStyleSlot(int32_t nStyleId);
    void UpdateStyleDisplay(int32_t nStyleId);
    void DeactivateStyleSlot(int32_t nSlot);
    void ActivateStyleSlot(int32_t nSlot);

    void SelectStyle(int32_t nStyleId, int32_t bPlayTransition);
};

void CCombatStyleUI::SelectStyle(int32_t nStyleId, int32_t bPlayTransition) {
    int32_t bPlaySound = bPlayTransition;
    if (!m_bForceStyleUpdate && m_nActiveStyleId == nStyleId) {
        if (!bPlayTransition) {
            return;
        }
        bPlaySound = 0;
    }
    m_bForceStyleUpdate = 0;

    CGameCreature* pPlayer = g_pAppManager->m_pGameWorld->GetPlayerCreature();
    int32_t nSlot = FindStyleSlot(nStyleId);
    bPlaySound &= pPlayer->m_bInCombat;
    UpdateStyleDisplay(nStyleId);

    if (m_nActiveStyleId >= 0 && bPlaySound && pPlayer->m_bInCombat) {
        DeactivateStyleSlot(nSlot);
    }
    ActivateStyleSlot(nSlot);
    m_nActiveStyleId = nStyleId;

    CGameWorld* pWorld = g_pAppManager->m_pGameWorld;
    if (pWorld->m_nCutsceneDepth > 0 || pWorld->m_bLoadingArea != 0) {
        return;
    }

    CExoString sSoundSet;
    CTwoDimArray* pAppearances = g_pServerExoApp->m_pRules->GetAppearance2DA();
    int32_t nAppearanceId = pPlayer->GetAppearanceId();
    if (pPlayer->HasProperty(0x1d)) {
        nAppearanceId = pPlayer->GetPropertyInt(0x1d);
    }

    {
        CExoString sColName("DefaultSoundSet");
        pAppearances->GetStringEntry(nAppearanceId, sColName, &sSoundSet);
    }

    int32_t bDeferredSound = pPlayer->HasProperty(0x48);
    if (!bDeferredSound) {
        pPlayer->SetSoundSet(&sSoundSet);
    }

    if (bPlaySound) {
        CStyleArray* pStyles = &g_pAppManager->GetRulesData()->m_pStyleData->m_styles;
        if ((uint32_t)nStyleId < pStyles->m_nCount) {
            CStyleSoundInfo* pSoundInfo = pStyles->m_pEntries[nStyleId].m_pSoundInfo;
            if (pSoundInfo) {
                pPlayer->PlayStyleSwitchSound(&pSoundInfo->m_sSwitchSound);
            }
        }
    }

    if (bDeferredSound) {
        pPlayer->SetSoundSet(&sSoundSet);
    }
}
