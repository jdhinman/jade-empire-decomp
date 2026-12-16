// Function: je_crt_0050c510
// Address:  0x0050c510 (331 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:32:07.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050c510
/*
 * Notes:
 * Subsystem & Purpose: CEffectListHandler::OnApplyEffectStatShield(CGameObject* pTarget, CGameEffect* pEffect, int bLoadingGame) (VA 0x0050c510, 331 bytes, Engine_Runtime_CRT.cpp / CEffectListHandler, paired with OnRemoveEffectStatShield at 0x0050c660) applies a stat-shield gameplay effect to a creature by reading up to four stat shield columns (columns 1..4) and a 'DurationCrust' visual effect ID from 2DA table 0xA0.
 * 
 * Calling Convention & Registers: MSVC __thiscall (this in ECX unused; 3 stack args pTarget, pEffect, bLoadingGame; callee cleans 12 bytes via ret 0xC; returns int effect-list status code in EAX). Establishes a 1-state SEH frame (sub esp, 0x10) guarding the block-scoped CExoString 'DurationCrust'. Keeps nSubEffectId in EBX, pTable in EBP, loop index i in ESI, nCol (i+1) in EDI, and spills pCreature to [esp+0x10].
 * 
 * Struct Layout & Callees:
 * - CGameObject: vtable slot +0x18 virtual AsCreature() returning CCreatureObject*.
 * - CCreatureObject: +0x08 CObjectId m_oidSelf (4-byte wrapper with self-checked copy constructor passed by value to ApplyDurationCrustVisual).
 * - CGameEffect: +0xD8 int m_nSubEffectId (2DA row index into table 0xA0).
 * - CRulesSystem (global g_pRules): +0x00 CTwoDAManager* -> Get2DA(0xA0) (je_crt_0065e030).
 * - Callees: CTwoDA::GetINTEntry(int, int, int*) (je_res_00658500), CCreatureObject::ApplyStatModifier(statId, 1, bonus, 2.0f) (je_crt_004be030) for stat IDs 0x45..0x48, CExoString ctor/dtor (je_crt_006534b0 / je_render_005a1a50), CTwoDA::GetINTEntry(int, const CExoString&, int*) (je_res_00658620), and __cdecl ApplyDurationCrustVisual (je_game_00504c20).
 * 
 * Edge Cases & Invariants: If pTarget is null, pTarget->AsCreature() is null, or pEffect is null, returns g_nEffectRemoveResult immediately without querying the 2DA. Non-positive stat shield bonuses (<= 0) and non-positive DurationCrust entries are skipped; bLoadingGame is ignored.
 * 
 * MSVC .NET 2003 Codegen Notes: Splitting the loop latch update across the if/else branches (`i = nCol` in the taken branch, `i++` in the else branch) creates a merge-point PHI on `i` that prevents both IV strength-reduction to 0x45 and copy-propagation of `edi` into the loop-exit compare, while CSE folds `i++` to `mov esi, edi` and tail-merging emits the exact `mov esi, edi; cmp esi, 0x4; jl` latch sequence for a 108/108 (100%) full-TU match.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocationTag;

    CExoString(const char* szText);
    ~CExoString();
};

struct CObjectId {
    unsigned int m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CTwoDA {
public:
    int GetINTEntry(int nRow, int nColumn, int* pOutValue);
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOutValue);
};

class CTwoDAManager {
public:
    CTwoDA* Get2DA(int nTableId);
};

class CRulesSystem {
public:
    CTwoDAManager* m_pTwoDAManager;
};

class CCreatureObject {
public:
    unsigned char m_pad00[0x8];
    CObjectId m_oidSelf;

    void ApplyStatModifier(int nStatId, int nMode, int nAmount, float fScale);
};

class CGameObject {
public:
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4() = 0;
    virtual void vfn5() = 0;
    virtual CCreatureObject* AsCreature() = 0;
};

class CGameEffect {
public:
    unsigned char m_pad00[0xd8];
    int m_nSubEffectId;
};

extern CRulesSystem* g_pRules;
extern int g_nEffectRemoveResult;
extern int g_nEffectKeepResult;

void __cdecl ApplyDurationCrustVisual(int nCrustId, CObjectId oidTarget, int nParam3, int nParam4, int nParam5, int nParam6, int nParam7);

class CEffectListHandler {
public:
    int OnApplyEffectStatShield(CGameObject* pTarget, CGameEffect* pEffect, int bLoadingGame);
};

int CEffectListHandler::OnApplyEffectStatShield(CGameObject* pTarget, CGameEffect* pEffect, int bLoadingGame) {
    int nResult = g_nEffectRemoveResult;
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CCreatureObject* pCreature = pTarget->AsCreature();
        int nSubEffectId = pEffect->m_nSubEffectId;
        CTwoDA* pTable = g_pRules->m_pTwoDAManager->Get2DA(0xa0);

        for (int i = 0; i < 4; ) {
            int nCol = i + 1;
            int nBonus = 0;
            pTable->GetINTEntry(nSubEffectId, nCol, &nBonus);
            if (nBonus > 0) {
                pCreature->ApplyStatModifier(i + 0x45, 1, nBonus, 2.0f);
                i = nCol;
            } else {
                i++;
            }
        }

        int nDurationCrust = 0;
        {
            CExoString sCol("DurationCrust");
            pTable->GetINTEntry(nSubEffectId, sCol, &nDurationCrust);
        }
        if (nDurationCrust > 0) {
            ApplyDurationCrustVisual(nDurationCrust, pCreature->m_oidSelf, 1, -2, 1, 0, 1);
        }

        return g_nEffectKeepResult;
    }
    return nResult;
}
