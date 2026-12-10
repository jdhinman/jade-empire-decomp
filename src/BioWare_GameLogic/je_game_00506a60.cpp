// Function: je_game_00506a60
// Address:  0x00506a60 (847 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:33:40.825Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00506a60
/*
 * Notes:
 * Applies a compound multi-effect row from 2DA table 0x61 to a creature in CNWSEffectListHandler::OnApplyMultiEffect(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame) (Jade Empire BioWare Aurora combat effect subsystem, immediately adjacent to OnRemoveStatusEffect).
 * 
 * Parameters & Key Struct Offsets:
 * - `pObject`: target `CNWSObject*`; downcast via virtual `AsCreature()` (+0x18).
 * - `pEffect`: source `CGameEffect*` containing `m_fBaseDuration` (+0x0c), `m_idCreator` (+0x18), `m_nSpellId` (+0x1c), `m_nSubFlag` (+0x2c), 2DA row index `m_nRowIndex` (+0xd8), `m_nSourceType` (+0xec), `m_fDuration` (+0xf0), and `m_nFloatyId` (+0xf8).
 * - `bLoadingGame`: unused third flag parameter (cleaned via `ret 0xc`).
 * - `CNWSCreature`: `CObjectID m_idSelf` at +0x08; virtual `GetStats()` (+0x80) returning `CNWSCreatureStats*` with `m_bSuppressUpdates` at +0x44.
 * - Globals: `g_pRulesSystem->m_p2DAManager->GetTable(0x61)` for multi-effect definitions; `g_pAppManager->GetDataManager()` (+0xa0) to instantiate sub-effects; `g_pAppManager->GetGuiManager()` (+0xb4) for player HUD status panel 0x21.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against null `pObject`, null `pObject->AsCreature()`, or null `pEffect`, returning `g_nEffectHandled`.
 * 2. Evaluates `bShowFloaty = CFloatyTextClient().ShouldShowFloaty(&pEffect->m_idCreator, &pCreature->m_idSelf) || pCreature->IsPlayerCharacter()` and reads `"FloatyStrRef"` from row `nRow`.
 * 3. If `bShowFloaty` is set and `nFloatyStrRef > 0`: for the player, adds status icon `(nFloatyStrRef, 1)` to GUI panel `0x21` (if present) and records `nFloatyId = nFloatyStrRef`; for NPCs, spawns floating text type `0xc` via `CFloatyTextClient().ShowFloaty(pCreature, 12, nFloatyStrRef)`. If `nFloatyStrRef <= 0`, clears `bShowFloaty = 0`.
 * 4. Sets `pCreature->GetStats()->m_bSuppressUpdates = 1`, then iterates 5 sub-effect slots (`i = 0..4`, columns `i*3+1`, `i*3+2`, `i*3+3`).
 * 5. For each slot with `nEffectType > 0`, reads `nParam`, creates a sub-effect via `CreateEffect(nEffectType, nParam)`, and reads `fDuration`. If `fDuration > 0.0f`, assigns `m_fDuration`; otherwise inherits `pEffect->m_fBaseDuration`.
 * 6. When `bShowFloaty` is true, clears `m_nSubFlag`, stamps `m_nFloatyId = nFloatyId`, and sets `bHasDurationSubEffect = 1` if either duration field exceeds `0.0f`.
 * 7. Propagates `m_nSourceType`, `m_nSpellId`, `m_idCreator`, and integer parameters 0 and 1 from `pEffect`, then applies the sub-effect via `ApplyEffect(pSubEffect, 0, 0)`.
 * 8. Restores `m_bSuppressUpdates = 0`. If `bShowFloaty` was active but no duration sub-effect was applied, removes the floaty via `CFloatyTextClient().RemoveFloaty(nFloatyId, pCreature->m_idSelf)`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /EHsc` with 4 SEH states and a conditional-destruction bitmask at `[esp+0x1c]` for the temporary `CFloatyTextClient` inside the short-circuit `||` expression.
 * - Inline setters `SetSourceType`/`SetSpellId` on `CGameEffect` plus inline `GetDataManager()`/`GetGuiManager()` on `CAppManager` reproduce the exact `ebx/ebp` coloring, scratch-register reuse (`eax` across both copies), and `ebp = 2..14 step 3` loop induction across all 238 instructions.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* szSource);
    ~CExoString();
};

struct CObjectID {
    unsigned int m_nID;

    CObjectID(const CObjectID& other) {
        if (this != &other) {
            m_nID = other.m_nID;
        }
    }
};

class C2DATable {
public:
    void GetFloatEntry(int nRow, int nCol, float* pOutValue);
    void GetIntEntry(int nRow, int nCol, int* pOutValue);
    void GetIntEntry(int nRow, const CExoString& sColumn, int* pOutValue);
};

class C2DATableManager {
public:
    C2DATable* GetTable(int nTableId);
};

class CRulesSystem {
public:
    C2DATableManager* m_p2DAManager;
};

extern CRulesSystem* g_pRulesSystem;

class CGameEffect {
public:
    int m_nPad00[3];
    float m_fBaseDuration; // +0x0c
    int m_nPad10[2];
    CObjectID m_idCreator; // +0x18
    int m_nSpellId; // +0x1c
    int m_nPad20[3];
    int m_nSubFlag; // +0x2c
    int m_nPad30[42];
    int m_nRowIndex; // +0xd8
    int m_nPadDC[4];
    int m_nSourceType; // +0xec
    float m_fDuration; // +0xf0
    int m_nPadF4;
    unsigned int m_nFloatyId; // +0xf8

    void SetSourceType(int nSourceType) { m_nSourceType = nSourceType; }
    void SetSpellId(int nSpellId) { m_nSpellId = nSpellId; }
    int GetInteger(int nIndex);
    void SetInteger(int nIndex, int nValue);
    void SetCreator(const CObjectID* pCreator);
};

class CDataManager {
public:
    CGameEffect* CreateEffect(int nEffectType, int nParam);
};

class CGuiStatusPanel {
public:
    void AddStatusIcon(unsigned int nIconId, int bFlag);
};

class CGuiManager {
public:
    CGuiStatusPanel* GetPanel(int nPanelId);
};

class CAppManager {
public:
    int m_nPad00[40];
    CDataManager* m_pDataManager; // +0xa0
    int m_nPadA4[4];
    CGuiManager* m_pGuiManager; // +0xb4
    CDataManager* GetDataManager() { return m_pDataManager; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;

class CNWSCreatureStats {
public:
    int m_nPad00[17];
    int m_bSuppressUpdates; // +0x44
};

class CNWSCreature {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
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
    virtual void Pad7c();
    virtual CNWSCreatureStats* GetStats(); // +0x80

    int m_nPad04;
    CObjectID m_idSelf; // +0x08

    int IsPlayerCharacter();
    void ApplyEffect(CGameEffect* pEffect, int bArg2, int bArg3);
};

class CNWSObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual CNWSCreature* AsCreature(); // +0x18
};

class CFloatyTextClient {
public:
    virtual ~CFloatyTextClient() {}
    void RemoveFloaty(unsigned int nFloatyId, CObjectID idTarget);
    int ShouldShowFloaty(const CObjectID* pCreator, const CObjectID* pTarget);
    unsigned int ShowFloaty(CNWSCreature* pCreature, int nType, int nStrRef);
};

extern int g_nEffectHandled;

class CNWSEffectListHandler {
public:
    int OnApplyMultiEffect(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame);
};

int CNWSEffectListHandler::OnApplyMultiEffect(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame) {
    if (!pObject || !pObject->AsCreature() || !pEffect) {
        return g_nEffectHandled;
    }

    CNWSCreature* pCreature = pObject->AsCreature();
    C2DATable* pTable = g_pRulesSystem->m_p2DAManager->GetTable(0x61);
    int nRow = pEffect->m_nRowIndex;

    unsigned int nFloatyId = 0;
    int bHasDurationSubEffect = 0;

    int bShowFloaty = (CFloatyTextClient().ShouldShowFloaty(&pEffect->m_idCreator, &pCreature->m_idSelf) || pCreature->IsPlayerCharacter());

    int nFloatyStrRef = 0;
    pTable->GetIntEntry(nRow, "FloatyStrRef", &nFloatyStrRef);
    if (bShowFloaty) {
        if (nFloatyStrRef <= 0) {
            bShowFloaty = 0;
        } else if (pCreature->IsPlayerCharacter()) {
            if (g_pAppManager->GetGuiManager()->GetPanel(0x21)) {
                CGuiStatusPanel* pPanel = g_pAppManager->GetGuiManager()->GetPanel(0x21);
                pPanel->AddStatusIcon(nFloatyStrRef, 1);
                nFloatyId = nFloatyStrRef;
            }
        } else {
            nFloatyId = CFloatyTextClient().ShowFloaty(pCreature, 0xc, nFloatyStrRef);
        }
    }

    pCreature->GetStats()->m_bSuppressUpdates = 1;

    for (int i = 0; i <= 4; i++) {
        int nEffectType = 0;
        int nParam = 0;
        pTable->GetIntEntry(nRow, i * 3 + 1, &nEffectType);
        if (nEffectType > 0) {
            pTable->GetIntEntry(nRow, i * 3 + 2, &nParam);
            CGameEffect* pSubEffect = g_pAppManager->GetDataManager()->CreateEffect(nEffectType, nParam);
            float fDuration;
            pTable->GetFloatEntry(nRow, i * 3 + 3, &fDuration);
            if (fDuration > 0.0f) {
                pSubEffect->m_fDuration = fDuration;
            } else {
                pSubEffect->m_fBaseDuration = pEffect->m_fBaseDuration;
            }

            if (bShowFloaty) {
                pSubEffect->m_nSubFlag = 0;
                pSubEffect->m_nFloatyId = nFloatyId;
                if (pSubEffect->m_fDuration > 0.0f || pSubEffect->m_fBaseDuration > 0.0f) {
                    bHasDurationSubEffect = 1;
                }
            }

            pSubEffect->SetSourceType(pEffect->m_nSourceType);
            pSubEffect->SetSpellId(pEffect->m_nSpellId);
            pSubEffect->SetCreator(&pEffect->m_idCreator);
            pSubEffect->SetInteger(0, pEffect->GetInteger(0));
            pSubEffect->SetInteger(1, pEffect->GetInteger(1));
            pCreature->ApplyEffect(pSubEffect, 0, 0);
        }
    }

    pCreature->GetStats()->m_bSuppressUpdates = 0;

    if (!bHasDurationSubEffect && bShowFloaty) {
        CFloatyTextClient().RemoveFloaty(nFloatyId, pCreature->m_idSelf);
    }

    return g_nEffectHandled;
}
