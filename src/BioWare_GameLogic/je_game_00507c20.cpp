// Function: je_game_00507c20
// Address:  0x00507c20 (694 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:05:36.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00507c20
/*
 * Notes:
 * Function Role & Subsystem:
 * `CNWSEffectListHandler::OnRemoveTransformation(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame)` (0x00507c20, 694 B) handles cleanup when a creature transformation / combat-style effect expires or is removed, restoring appearance, focus/chi stats, previous combat style, visual flare effects, combat camera state, and condition flags.
 * 
 * Parameters & Key Data Structures:
 * - `pObject` (`CNWSObject*`): Target game object; converted via virtual `AsNWSCreature()` (vtable `+0x18`).
 * - `pEffect` (`CGameEffect*`): Removing effect storing `m_nStyleId` at `+0xd8`, previous appearance at `GetInteger(0)`, and previous combat style at `GetInteger(1)`.
 * - `bLoadingGame` (`int`): Unused flag parameter (`ret 0xc`).
 * - `CNWSCreature`: Virtual `SetAppearanceType` (`+0x104`), virtual `SetCombatStyle` (`+0x128`), `m_nPrevFocusValue` (`+0x4e0`), `m_nPrevChiValue` (`+0x4e4`), and `m_pCombatController` (`+0x550`).
 * - `CClientExoAppMessage`: 4-byte stack helper with empty virtual destructor (`vtable 0x6e2878`) dispatching global effect flag updates (`SetGlobalEffectFlag`) and combat feedback messages (`SendCombatFeedback`).
 * 
 * Algorithm & Side Effects:
 * 1. Validates `pObject`, `pObject->AsNWSCreature()`, and `pEffect`; returns `g_nEffectHandlerSuccess` immediately on failure.
 * 2. Restores creature appearance (`SetAppearanceType(pEffect->GetInteger(0), -1)`). If condition `0x2a` is active, restores focus and chi via `RestoreFocusValue(GetPrevFocusValue())` and `RestoreChiValue(GetPrevChiValue())`.
 * 3. Restores previous combat style (`SetCombatStyle(pEffect->GetInteger(1), 1, 1)`).
 * 4. Looks up `"EndFlareEffect"` in 2DA `0x2f` at row `nStyleId`. If `> 0`, spawns the flare VFX at `"Root"`/`"Root"` with zero offset via `VisualEffect_Create` and clears global effect flag `0x10` via `CClientExoAppMessage().SetGlobalEffectFlag(1, 0x10)`.
 * 5. Updates creature conditions (`0x1f` off, `0x43` on with `nStyleId`, `1` off, each with `2.0f`), notifies `g_pAppManager->m_pServerExoApp->m_pCameraManager->OnTransformationEnded()`, and calls `m_pCombatController->ResetTransformation(0)`.
 * 6. If condition `0x60` is active, switches on `GetConditionValue(0x60)`: case 2 sends feedback `(0x0f, 0x126a6)`, case 1 sends `(0x0e, 0x1bb42)`, then clears condition `0x60`.
 * 
 * Compiler Codegen Details:
 * - MSVC 7.1 `/O2 /EHsc` emits a 6-state SEH unwind map over a `0x28`-byte local frame, reusing dead parameter slots (`[esp+0x48]` for `nEndFlareEffect`, `[esp+0x4c]` for `CClientExoAppMessage` temporaries) and hoisting `1` into `ebx` and `-1` into `edi`.
 * - Scoped named `CExoString` locals for `"EndFlareEffect"` and `"Root"`/`"Root"`, inline `GetPrevFocusValue`/`GetPrevChiValue` getters, and caching `CTwoDimArrayTable* pTable = g_pTwoDimArrays->m_pTable` reproduce exact scratch-register coloring and stack layout.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* pSource);
    ~CExoString();
};

struct CVector {
    float x;
    float y;
    float z;

    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pnValue);
};

class CTwoDimArrayTable {
public:
    C2DA* Get2DA(int nIndex);
};

class CTwoDimArrays {
public:
    CTwoDimArrayTable* m_pTable;
};

class CGameEffect {
public:
    uint8_t m_pad00[0xd8];
    int32_t m_nStyleId;

    int GetInteger(int nIndex);
};

class CCombatController {
public:
    void ResetTransformation(int nFlag);
};

class CNWSCreature {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void SetAppearanceType(int nAppearance, int nParam);
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void SetCombatStyle(int nStyle, int bParam1, int bParam2);

    uint8_t m_pad004[0x4dc];
    int32_t m_nPrevFocusValue;
    int32_t m_nPrevChiValue;
    uint8_t m_pad4e8[0x68];
    CCombatController* m_pCombatController;

    int HasCondition(int nCondition);
    int GetConditionValue(int nCondition);
    __forceinline int GetPrevFocusValue() { return m_nPrevFocusValue; }
    __forceinline int GetPrevChiValue() { return m_nPrevChiValue; }
    void RestoreFocusValue(int nVal);
    void RestoreChiValue(int nVal);
    void VisualEffect_Create(int nVfxId, int bPlayOnce, float fParam1, float fParam2, int nParam3, uint32_t oidTarget, const CExoString& sNode1, const CExoString& sNode2, const CVector& vOffset);
    void SetConditionState(int nCondition, int bActive, int nParam, float fDuration);
};

class CNWSObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual CNWSCreature* AsNWSCreature();
};

class CClientExoAppMessage {
public:
    virtual ~CClientExoAppMessage() {}

    void SetGlobalEffectFlag(int bClear, int nMask);
    void SendCombatFeedback(CNWSCreature* pCreature, int nIconId, int nStrRef);
};

class CCombatCameraManager {
public:
    void OnTransformationEnded();
};

class CServerExoApp {
public:
    uint8_t m_pad00[0x08];
    CCombatCameraManager* m_pCameraManager;
};

class CAppManager {
public:
    uint8_t m_pad00[0xac];
    CServerExoApp* m_pServerExoApp;
};

extern CTwoDimArrays* g_pTwoDimArrays;
extern CAppManager* g_pAppManager;
extern int g_nEffectHandlerSuccess;

class CNWSEffectListHandler {
public:
    int OnRemoveTransformation(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame);
};

int CNWSEffectListHandler::OnRemoveTransformation(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame) {
    if (pObject && pObject->AsNWSCreature()) {
        if (pEffect) {
            int nStyleId = pEffect->m_nStyleId;
            int nPrevAppearance = pEffect->GetInteger(0);
            CNWSCreature* pCreature = pObject->AsNWSCreature();
            pCreature->SetAppearanceType(nPrevAppearance, -1);

            if (pCreature->HasCondition(0x2a)) {
                pCreature->RestoreFocusValue(pCreature->GetPrevFocusValue());
                pCreature->RestoreChiValue(pCreature->GetPrevChiValue());
            }

            int nPrevStyle = pEffect->GetInteger(1);
            pCreature->SetCombatStyle(nPrevStyle, 1, 1);

            int nEndFlareEffect = 0;
            {
                CExoString sCol("EndFlareEffect");
                CTwoDimArrayTable* pTable = g_pTwoDimArrays->m_pTable;
                pTable->Get2DA(0x2f)->GetINTEntry(nStyleId, sCol, &nEndFlareEffect);
            }
            if (nEndFlareEffect > 0) {
                {
                    CExoString sNode2("Root");
                    CExoString sNode1("Root");
                    pCreature->VisualEffect_Create(nEndFlareEffect, 1, 0.0f, 0.0f, 0, 0xffffffff, sNode1, sNode2, CVector(0.0f, 0.0f, 0.0f));
                }
                CClientExoAppMessage().SetGlobalEffectFlag(1, 0x10);
            }

            pCreature->SetConditionState(0x1f, 0, -1, 2.0f);
            pCreature->SetConditionState(0x43, 1, nStyleId, 2.0f);
            pCreature->SetConditionState(1, 0, -1, 2.0f);

            g_pAppManager->m_pServerExoApp->m_pCameraManager->OnTransformationEnded();
            pCreature->m_pCombatController->ResetTransformation(0);

            if (pCreature->HasCondition(0x60)) {
                switch (pCreature->GetConditionValue(0x60)) {
                case 2:
                    CClientExoAppMessage().SendCombatFeedback(pCreature, 0x0f, 0x126a6);
                    break;
                case 1:
                    CClientExoAppMessage().SendCombatFeedback(pCreature, 0x0e, 0x1bb42);
                    break;
                }
                pCreature->SetConditionState(0x60, 0, -1, 2.0f);
            }
        }
    }

    return g_nEffectHandlerSuccess;
}
