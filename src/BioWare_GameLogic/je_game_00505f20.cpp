// Function: je_game_00505f20
// Address:  0x00505f20 (659 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:19:03.710Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505f20
/*
 * Notes:
 * Subsystem: BioWare Jade Empire Game Rules & Combat Effects (`CEffectListHandler::OnApplyEffectStatTransfer(CGameObject*, CGameEffect*, int)`). Function je_game_00505f20 (VA 0x00505F20, 659 bytes) handles application of stat-transfer / drain effects (such as health or chi drain) between an attacker creature and a target creature using data-driven 2DA table 0x42 (`Compound`, `StatToCheck`, `TargetEffect`, `AttackerEffect`).
 * 
 * ABI & Register Mapping: __thiscall with 3 stack arguments (`pTargetObj` at [esp+0x44], `pEffect` at [esp+0x50], `bLoadingGame` unused; callee cleans 12 bytes via ret 0xC) and 32-bit int return in EAX (`g_nEffectApplySuccess`). Establishes an MSVC /EHsc SEH frame (`fs:0x0`, 4 unwind states 0..3) to guard the four temporary `CExoString` column-name constructions (`sub esp, 0x30`). ESI holds constant 0 throughout the guard and 2DA lookup phase (reused for null checks, zero-initializations, and `GetInteger(0)` pushes) until it holds `pTargetEffect` / `pAttackerEffect` during effect creation; EDI holds `pEffect`, EBP holds the `C2DA*`, and EBX holds `pTargetObj` then `nRow = pEffect->m_nTableRow`.
 * 
 * Struct Layouts & Callees: `CGameEffect` stores `CObjectId m_CreatorId` at +0x18, `int m_nSubType` at +0x1C, and `int m_nTableRow` at +0xD8. `CGameEngine` exposes `CGameObjectManager* m_pObjectManager` at +0xA0. `CGameObject` vtable slot +0x18 (index 6) implements `AsCreature()`. Callees include `je_game_004611b0` (`GetCreatureById`), `je_crt_0065e030` (`C2DAMgr::Get2DA(0x42)`), `je_crt_006534b0` (`CExoString::CExoString`), `je_res_00658620` (`C2DA::GetINTEntry`), `je_render_005a1a50` (`CExoString::~CExoString`), `je_game_0050f860` (`CGameEffect::GetInteger`), `CCreature::GetStat(int)`, `je_ai_00424c30` (`CreateEffect(0x1b, nEffectId)`), `je_game_0050f8a0` (`SetCreator`), `je_game_0050f8f0` (`SetInteger`), `je_game_004c4eb0` (`GetFloat`), `je_game_0050f930` (`SetFloat`), and `je_game_0050fe80` (`CCreature::ApplyEffect`).
 * 
 * Algorithm & Edge Cases: Validates `pTargetObj`, `pTargetObj->AsCreature()`, `pEffect`, and `pAttacker` (resolved via `pEffect->m_CreatorId`). If `Compound > 0` in 2DA 0x42, copies `pEffect->GetInteger(0)` into both `nTargetParam` and `nAttackerParam`; otherwise both remain 0. If `StatToCheck >= 0`, checks `pTarget->GetStat(nStatToCheck) > 0`; if zero or negative, skips applying both derived effects (preventing draining from an empty stat pool). Otherwise spawns two type-0x1B sub-effects (`TargetEffect` with float param 0 applied to target, and `AttackerEffect` with float param 1 applied to attacker), inheriting `SubType` and `CreatorId` from the parent effect.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Writing the `StatToCheck` gate with a boolean flag and named local `bool bApply = true; if (nStatToCheck >= 0) { int nStatVal = pTarget->GetStatValue(nStatToCheck); if (nStatVal <= 0) bApply = false; } if (bApply)` causes VC7.1 to emit `cmp eax, esi; jle` at L88 (reusing zero-register ESI) instead of `test eax, eax; jle`, matching all 192 instructions, all 4 SEH states, and the single shared epilogue at 100%.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nExtra;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct C2DA {
    void GetINTEntry(int nRow, const CExoString& sCol, int* pOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int nId);
};

struct CGameRules {
    C2DAMgr* m_p2DAMgr;
};

extern CGameRules* g_pGameRules;
extern int g_nEffectApplySuccess;

struct CObjectId {
    unsigned int m_nId;
};

struct CGameEffect {
    int m_pad00[6];
    CObjectId m_CreatorId;      // +0x18
    int m_nSubType;             // +0x1C
    int m_pad20[46];
    int m_nTableRow;            // +0xD8

    int GetInteger(int nIndex);
    float GetFloat(int nIndex);
    void SetCreator(CObjectId* pId);
    void SetInteger(int nIndex, int nValue);
    void SetFloat(int nIndex, float fValue);
    int GetSubType() const { return m_nSubType; }
    void SetSubType(int nSubType) { m_nSubType = nSubType; }
};

struct CNWSCreature {
    int GetStatValue(int nStatIndex);
    void ApplyEffect(CGameEffect* pEffect, int nParam1, int nParam2);
};

struct CGameObjectManager {
    CNWSCreature* GetCreatureById(CObjectId* pId);
    CGameEffect* CreateEffect(int nType, int nSubTypeId);
};

struct CGameEngine {
    int m_pad00[40];
    CGameObjectManager* m_pObjectManager;   // +0xA0
    CGameObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameEngine* g_pGameEngine;

struct CNWSObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsCreature();
};

class CGameEffectHandler {
public:
    int OnApplyDrainEffect(CNWSObject* pTargetObj, CGameEffect* pEffect, int bLoadingGame);
};

int CGameEffectHandler::OnApplyDrainEffect(CNWSObject* pTargetObj, CGameEffect* pEffect, int bLoadingGame) {
    if (!pTargetObj) return g_nEffectApplySuccess;
    if (!pTargetObj->AsCreature()) return g_nEffectApplySuccess;
    if (!pEffect) return g_nEffectApplySuccess;

    CNWSCreature* pTarget = pTargetObj->AsCreature();
    CNWSCreature* pAttacker = g_pGameEngine->GetObjectManager()->GetCreatureById(&pEffect->m_CreatorId);
    if (pAttacker != 0) {
        int nRow = pEffect->m_nTableRow;
        C2DA* p2DA = g_pGameRules->m_p2DAMgr->Get2DA(0x42);

        int nTargetParam = 0;
        int nAttackerParam = 0;
        int nCompound = 0;
        {
            CExoString sCol("Compound");
            p2DA->GetINTEntry(nRow, sCol, &nCompound);
        }
        if (nCompound > 0) {
            nTargetParam = pEffect->GetInteger(0);
            nAttackerParam = pEffect->GetInteger(0);
        }

        int nStatToCheck = -1;
        {
            CExoString sCol("StatToCheck");
            p2DA->GetINTEntry(nRow, sCol, &nStatToCheck);
        }
        bool bApply = true;
        if (nStatToCheck >= 0) {
            int nStatVal = pTarget->GetStatValue(nStatToCheck);
            if (nStatVal <= 0) bApply = false;
        }
        if (bApply) {
            int nTargetEffectId = 0;
            {
                CExoString sCol("TargetEffect");
                p2DA->GetINTEntry(nRow, sCol, &nTargetEffectId);
            }
            CGameEffect* pTargetEffect = g_pGameEngine->GetObjectManager()->CreateEffect(0x1b, nTargetEffectId);
            pTargetEffect->SetSubType(pEffect->GetSubType());
            pTargetEffect->SetCreator(&pEffect->m_CreatorId);
            pTargetEffect->SetInteger(0, nTargetParam);
            pTargetEffect->SetFloat(0, pEffect->GetFloat(0));
            pTarget->ApplyEffect(pTargetEffect, 0, 0);

            int nAttackerEffectId = 0;
            {
                CExoString sCol("AttackerEffect");
                p2DA->GetINTEntry(nRow, sCol, &nAttackerEffectId);
            }
            CGameEffect* pAttackerEffect = g_pGameEngine->GetObjectManager()->CreateEffect(0x1b, nAttackerEffectId);
            pAttackerEffect->SetSubType(pEffect->GetSubType());
            pAttackerEffect->SetCreator(&pEffect->m_CreatorId);
            pAttackerEffect->SetInteger(0, nAttackerParam);
            pAttackerEffect->SetFloat(0, pEffect->GetFloat(1));
            pAttacker->ApplyEffect(pAttackerEffect, 0, 0);
        }
    }

    return g_nEffectApplySuccess;
}
