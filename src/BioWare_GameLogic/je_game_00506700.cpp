// Function: je_game_00506700
// Address:  0x00506700 (861 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:24:43.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00506700
/*
 * Notes:
 * Removes a status effect from a creature in CNWSEffectListHandler::OnRemoveStatusEffect(CNWSObject* pObject, CGameEffect* pEffect) (Jade Empire BioWare Aurora game logic / combat effect subsystem).
 * 
 * Parameters & Key Struct Offsets:
 * - `pObject`: target `CNWSObject*`; downcast to `CNWSCreature*` via virtual `AsCreature()` at vtable +0x18.
 * - `pEffect`: `CGameEffect*` holding the 2DA table row index `m_nRowIndex` at +0xd8 and the unsigned floaty/icon identifier `m_nFloatyId` at +0xf8.
 * - `CNWSCreature`: `CObjectID m_idSelf` at +0x08 (with self-assignment-checked copy constructor), `CCreatureModel* m_pModel` at +0x358, `int m_bDisableAI` at +0x65c, and `CStatusTracker m_StatusTracker` at +0x678.
 * - Globals: `g_pRulesSystem->m_p2DAManager` queries 2DA table 0x3d (status effects table); `g_pAppManager->m_pGuiManager` (+0xb4) fetches HUD status panel 0x21; `g_nEffectHandled` supplies the return status code (1).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `g_nEffectHandled` immediately if `pObject == NULL`, `pObject->AsCreature() == NULL`, or `pEffect == NULL`.
 * 2. Looks up `"Status"` in 2DA table 0x3d at row `pEffect->m_nRowIndex`. If `nStatus == 0`, or if `nStatus > 0` and `m_StatusTracker.RemoveStatusEntry(nStatus, nRow)` returns non-zero, clears the status flag (`SetStatusFlag(nStatus, 0, nRow, 2.0f)`). Special-cases status `0x27` by additionally clearing status `1` (`SetStatusFlag(1, 0, -1, 2.0f)`).
 * 3. Reads `"TimeFactor"` as a float; if `> 0.0f`, restores normal creature time scale via `MultiplyTimeScale(1.0f / fTimeFactor)`.
 * 4. Reads `"DisableAI"`; if `> 0`, clears `pCreature->m_bDisableAI = 0`.
 * 5. Reads `"LargeCrustEffect"` (when `IsLargeCreature()` is true) or `"DurationCrustEffect"` (otherwise); if `> 0`, calls `RemoveCrustEffect(pCreature->m_idSelf, nCrustEffect, 0)`.
 * 6. Reads `"Animation"`; if `> 0` and `m_pModel != NULL`, stops the status animation with blend time `-1.0f`.
 * 7. Reads `"TextureReplace"`; if `> 0`, resets texture replacement via `SetTextureReplace(0)`.
 * 8. Removes HUD/world feedback: for the player character (`IsPlayerCharacter()`), removes icon `pEffect->m_nFloatyId` from GUI panel `0x21` if present; for non-player creatures with `nFloatyId > 0`, removes floating world status text through a temporary `CFloatyTextClient` (`RemoveFloaty(nFloatyId, m_idSelf)`).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /EHsc` with 8 SEH states (0..6 guarding temporary `CExoString` column names constructed implicitly from `const char*` literals, state 7 guarding temporary `CFloatyTextClient`).
 * - Dead parameter stack slots (`[esp+0x44]` for `pObject`, `[esp+0x48]` for `pEffect`) are reused by the optimizer for `nStatus` and the temporary `CFloatyTextClient`.
 * - Implicit `const char*` -> `const CExoString&` conversion emits `lea reg, [esp+0x2c]; push reg` rather than reusing `eax`, matching all 247 instructions identically.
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
    void GetFloatEntry(int nRow, const CExoString& sColumn, float* pOutValue);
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

class CGuiStatusPanel {
public:
    void RemoveStatusIcon(unsigned int nIconId, int bFlag);
};

class CGuiManager {
public:
    CGuiStatusPanel* GetPanel(int nPanelId);
};

class CAppManager {
public:
    int m_nPad00[45];
    CGuiManager* m_pGuiManager; // +0xb4
};

extern CAppManager* g_pAppManager;

class CFloatyTextClient {
public:
    virtual ~CFloatyTextClient() {}
    void RemoveFloaty(unsigned int nFloatyId, CObjectID idTarget);
};

class CCreatureModel {
public:
    void StopStatusAnimation(float fBlendTime);
};

class CStatusTracker {
public:
    int RemoveStatusEntry(int nStatus, int nRow);
};

class CNWSCreature {
public:
    int m_nPad00[2];
    CObjectID m_idSelf; // +0x08
    int m_nPad0c[211];
    CCreatureModel* m_pModel; // +0x358
    int m_nPad35c[192];
    int m_bDisableAI; // +0x65c
    int m_nPad660[6];
    CStatusTracker m_StatusTracker; // +0x678

    int IsLargeCreature();
    void MultiplyTimeScale(float fScale);
    int IsPlayerCharacter();
    void SetStatusFlag(int nStatus, int nArg2, int nRow, float fArg4);
    void SetTextureReplace(int nReplace);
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

class CGameEffect {
public:
    int m_nPad00[54];
    int m_nRowIndex; // +0xd8
    int m_nPadDC[7];
    unsigned int m_nFloatyId; // +0xf8
};

extern void __cdecl RemoveCrustEffect(CObjectID idTarget, int nEffectId, int nFlag);
extern int g_nEffectHandled;

class CNWSEffectListHandler {
public:
    int OnRemoveStatusEffect(CNWSObject* pObject, CGameEffect* pEffect);
};

int CNWSEffectListHandler::OnRemoveStatusEffect(CNWSObject* pObject, CGameEffect* pEffect) {
    if (!pObject || !pObject->AsCreature() || !pEffect) {
        return g_nEffectHandled;
    }

    CNWSCreature* pCreature = pObject->AsCreature();
    int nRow = pEffect->m_nRowIndex;
    C2DATable* pTable = g_pRulesSystem->m_p2DAManager->GetTable(0x3d);

    int nStatus = 0;
    pTable->GetIntEntry(nRow, "Status", &nStatus);
    if (nStatus == 0 || (nStatus > 0 && pCreature->m_StatusTracker.RemoveStatusEntry(nStatus, nRow))) {
        pCreature->SetStatusFlag(nStatus, 0, nRow, 2.0f);
        if (nStatus == 0x27) {
            pCreature->SetStatusFlag(1, 0, -1, 2.0f);
        }
    }

    float fTimeFactor = 0.0f;
    pTable->GetFloatEntry(nRow, "TimeFactor", &fTimeFactor);
    if (fTimeFactor > 0.0f) {
        pCreature->MultiplyTimeScale(1.0f / fTimeFactor);
    }

    int nDisableAI = 0;
    pTable->GetIntEntry(nRow, "DisableAI", &nDisableAI);
    if (nDisableAI > 0) {
        pCreature->m_bDisableAI = 0;
    }

    int nCrustEffect = 0;
    if (pCreature->IsLargeCreature()) {
        pTable->GetIntEntry(nRow, "LargeCrustEffect", &nCrustEffect);
    } else {
        pTable->GetIntEntry(nRow, "DurationCrustEffect", &nCrustEffect);
    }
    if (nCrustEffect > 0) {
        RemoveCrustEffect(pCreature->m_idSelf, nCrustEffect, 0);
    }

    int nAnimation = 0;
    pTable->GetIntEntry(nRow, "Animation", &nAnimation);
    if (nAnimation > 0 && pCreature->m_pModel != 0) {
        pCreature->m_pModel->StopStatusAnimation(-1.0f);
    }

    int nTextureReplace = 0;
    pTable->GetIntEntry(nRow, "TextureReplace", &nTextureReplace);
    if (nTextureReplace > 0) {
        pCreature->SetTextureReplace(0);
    }

    if (pCreature->IsPlayerCharacter()) {
        if (g_pAppManager->m_pGuiManager->GetPanel(0x21)) {
            g_pAppManager->m_pGuiManager->GetPanel(0x21)->RemoveStatusIcon(pEffect->m_nFloatyId, 0);
        }
    } else {
        unsigned int nFloatyId = pEffect->m_nFloatyId;
        if (nFloatyId > 0) {
            CFloatyTextClient().RemoveFloaty(nFloatyId, pCreature->m_idSelf);
        }
    }

    return g_nEffectHandled;
}
