// Function: je_game_0050bd00
// Address:  0x0050bd00 (687 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:04:56.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050bd00
/*
 * Notes:
 * CGameEffectHandler::OnApplyAlphaCrustEffect applies visual translucency (`Alpha`) and an optional crust overlay sub-effect (`CrustEffect`) to a target creature from 2DA table `0x5e`. It initializes `nResult = g_nEffectStatusError` (`1`) and validates `pTarget`, `pTarget->AsCreature()` (vtable `+0x18`), and `pEffect`; if any are null it returns `nResult`.
 * 
 * Inside the validated guard, it fetches 2DA `0x5e` via `g_pRules->Get2DATables()->Get2DA(0x5e)`, extracts `nRow = pEffect->m_nTableRow` (`+0xd8`), and reads the `"Alpha"` float entry (`GetFloatEntry`). When the creature has a visual model (vtable `+0xcc`) containing mesh part `0xff` (vtable `+0xc`), it applies `SetAlpha(fAlpha)` (vtable `+0x114`) to part `0xff`, optionally applies `SetAlpha(fAlpha)` to part `0xfe` if present, and updates `pCreature->GetSubObj28()->GetRenderData()->m_fAlpha` (`+0x117c -> +0x48`) when `GetSubObj28()` (vtable `+0x28`) is non-null.
 * 
 * Next it reads the `"CrustEffect"` integer entry from the same 2DA row. If `nCrustEffect > 0`, it converts either `pEffect->m_fDuration` (`+0x0c`, when `> 0.0f`) or `pEffect->m_fFallbackDuration` (`+0xf0`) into integer milliseconds using `(int)(fSec * (float)g_nTicksPerSecond)`, clamping non-positive durations to `-1`, applies the crust sub-effect via `ApplySubEffect(nCrustEffect, pCreature->m_oidSelf, 0, nDurationMs, 1, 0, 1)`, sets `pCreature->m_bHasCrustEffect = 1` (`+0x594`), and notifies state `0x44` with scale `2.0f`. Finally it returns `g_nEffectStatusOk` (`0`).
 * 
 * Key MSVC 7.1 codegen details: wrapping the validated body in `if (pTarget && pTarget->AsCreature() && pEffect)` places `fAlpha`'s lexical scope after the `pEffect` parameter load so `fAlpha` packs into `[esp+0x44]`, `nCrustEffect` at `[esp+0x10]`, and `ftol2` at `[esp+0x14]`; staging `float fSec` reproduces `fld + fild + fmul st,st(1) + fstp st(0)`; and inline `GetRenderData()` locks the scratch-register phase for the rest of the function.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* szText);
    ~CExoString();
};

extern int g_nEffectStatusOk;
extern int g_nEffectStatusError;
extern unsigned int g_nTicksPerSecond;

class C2DA {
public:
    int GetFloatEntry(int nRow, const CExoString& sColName, float* pOutValue);
    int GetIntEntry(int nRow, const CExoString& sColName, int* pOutValue);
};

class C2DATableList {
public:
    C2DA* Get2DA(int nTableId);
};

struct CNWRules {
    C2DATableList* m_p2DATables;
    inline C2DATableList* Get2DATables() { return m_p2DATables; }
};

extern CNWRules* g_pRules;

class CMeshPart {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAc();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBc();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCc();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDc();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEc();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFc();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10c();
    virtual void VFunc110();
    virtual void SetAlpha(float fAlpha); // +0x114
};

class CVisualModel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CMeshPart* GetMeshPart(int nPartId); // +0x0c
};

struct CRenderStateData {
    int m_nPad00[18];
    float m_fAlpha; // +0x48
};

struct CCreatureSub28 {
    int m_nPad00[1119];
    CRenderStateData* m_pRenderData; // +0x117c
    inline CRenderStateData* GetRenderData() { return m_pRenderData; }
};

class CNWSCreature {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CCreatureSub28* GetSubObj28(); // +0x28
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAc();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBc();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CVisualModel* GetVisualModel(); // +0xcc

    int m_nPad04;
    CObjectId m_oidSelf;           // +0x08
    int m_nPad0c[354];
    int m_bHasCrustEffect;         // +0x594

    void NotifyEffectState(int nState, int nFlag, int nParam, float fScale);
};

class CNWSObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsCreature(); // +0x18
};

class CGameEffect {
public:
    int m_nPad00[3];
    float m_fDuration;             // +0x0c
    int m_nPad10[50];
    int m_nTableRow;               // +0xd8
    int m_nPadDc[5];
    float m_fFallbackDuration;     // +0xf0
};

extern "C" {
    void __cdecl ApplySubEffect(int nEffectType, CObjectId oidTarget, int nA, int nDuration, int nC, int nD, int nE);
}

class CGameEffectHandler {
public:
    int OnApplyAlphaCrustEffect(CNWSObject* pTarget, CGameEffect* pEffect, int nUnusedFlag);
};

int CGameEffectHandler::OnApplyAlphaCrustEffect(CNWSObject* pTarget, CGameEffect* pEffect, int nUnusedFlag) {
    int nResult = g_nEffectStatusError;
    if (pTarget && pTarget->AsCreature() && pEffect) {
    CNWSCreature* pCreature = pTarget->AsCreature();
    C2DA* p2DA = g_pRules->Get2DATables()->Get2DA(0x5e);
    int nRow = pEffect->m_nTableRow;

    float fAlpha = 0.0f;
    p2DA->GetFloatEntry(nRow, "Alpha", &fAlpha);

    if (pCreature->GetVisualModel() && pCreature->GetVisualModel()->GetMeshPart(0xff)) {
        pCreature->GetVisualModel()->GetMeshPart(0xff)->SetAlpha(fAlpha);
        if (pCreature->GetVisualModel()->GetMeshPart(0xfe)) {
            pCreature->GetVisualModel()->GetMeshPart(0xfe)->SetAlpha(fAlpha);
        }
        if (pCreature->GetSubObj28()) {
            pCreature->GetSubObj28()->GetRenderData()->m_fAlpha = fAlpha;
        }
    }

    int nCrustEffect = 0;
    p2DA->GetIntEntry(nRow, "CrustEffect", &nCrustEffect);
    if (nCrustEffect > 0) {
        int nDurationMs;
        if (pEffect->m_fDuration > 0.0f) {
            float fSec = pEffect->m_fDuration;
            nDurationMs = (int)(fSec * (float)g_nTicksPerSecond);
        } else {
            float fSec = pEffect->m_fFallbackDuration;
            nDurationMs = (int)(fSec * (float)g_nTicksPerSecond);
        }
        if (nDurationMs <= 0) {
            nDurationMs = -1;
        }
        ApplySubEffect(nCrustEffect, pCreature->m_oidSelf, 0, nDurationMs, 1, 0, 1);
        pCreature->m_bHasCrustEffect = 1;
        pCreature->NotifyEffectState(0x44, 1, -1, 2.0f);
    }

        return g_nEffectStatusOk;
    }
    return nResult;
}
