// Function: je_game_00505a80
// Address:  0x00505a80 (847 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:25:00.906Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505a80
/*
 * Notes:
 * CEffectListHandler::OnApplyEffectStatModifyBase (`.\ceffectlisthandlereffects.cpp`) applies a base-stat modification effect defined by a row in 2DA table 0x48 to a player creature, optionally triggering floating status text, a visual effect, and a visual modifier.
 * 
 * Parameters & Key Offsets:
 * - `pTarget` (CNWSObject*): target object; calls `AsNWSCreature()` (vtable +0x18) and `IsPlayerCharacter()` (vtable +0x28).
 * - `pEffect` (CGameEffect*): effect instance holding `uint16_t m_nDurationType` at +0x0A (low 3 bits = duration type), `float m_fParam0C` at +0x0C, `CObjectId m_idCreator` at +0x18, and 2DA row index `m_nRowIndex` at +0xD8.
 * - `CNWSCreature`: flags at +0x04 (bit 0x20 set when col 0xA > 0), `CObjectId m_idSelf` at +0x08, virtual `ModifyStatBase` at vtable +0x110.
 * 
 * Algorithm & Side Effects:
 * 1. Defaults return value `nResult = g_nEffectApplyContinue` (1); returns early if `pTarget` or `pEffect` is null.
 * 2. Fetches 2DA table 0x48 via `(*g_pp2DAManager)->Get2DA(0x48)`, reads col 1 into `pEffect->m_fParam0C`, and loads cols 0xD (text value), 2 (multiplier flag), and 0xC (modifier mode).
 * 3. Loops stats 0..6 (2DA cols 3..9): for positive deltas, optionally scales by `pEffect->GetInteger(0)` when col 2 > 0; modifies the stat via `pCreature->ModifyStatBase(i, nStatDelta, nColC)` if `pTarget->IsPlayerCharacter()`, otherwise logs an error at line 0x183.
 * 4. For positive col 0xA: sets creature flag 0x20 and, if `nColD > 0 && CWorldIconClient().ShouldShowFloatingText(...)`, posts floating text StrRef 0xEB32. For positive col 0xB: similarly posts StrRef 0xEB33.
 * 5. For positive col 0xE: spawns visual effect `CreateVisualEffect(nVfxId, pCreature->m_idSelf, 1, -2, 1, 0, 1)`. For positive col 0xF: calls `ApplyVisualModifier(nColF, 1, nRow, 2.0f)`.
 * 6. Sets `nResult = g_nEffectApplyRemove` (0) if `(pEffect->m_nDurationType & 7)` matches duration types 1, 6, 5, or 7, then returns `nResult`.
 * 
 * Codegen: MSVC 7.1 `/O2 /EHsc` with 4 EH states for conditional short-circuit `CWorldIconClient` temporaries, repeated inline `(m_nDurationType & 7)` emitting 16-bit `mov ax; and ax, 7`, and single-variable `nResult = g_nEffectApplyRemove; return nResult;` triggering exact tail epilogue duplication.
 */

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

class CExoDebug {
public:
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CObjectId {
public:
    uint32_t m_nId;

    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

class C2DA {
public:
    int GetFLOATEntry(int nRow, int nCol, float* pOut);
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

extern C2DAManager** g_pp2DAManager;

extern int g_nEffectApplyContinue;
extern int g_nEffectApplyRemove;
extern uint16_t g_nDurType1;
extern uint16_t g_nDurType6;
extern uint16_t g_nDurType5;
extern uint16_t g_nDurType7;

extern void* CreateVisualEffect(int nVfxId, CObjectId idTarget, int nParam3, int nParam4, int nParam5, int nParam6, int nParam7);

class CNWSCreature {
public:
    int m_nFlags;
    CObjectId m_idSelf;

    virtual void Pad000();
    virtual void Pad004();
    virtual void Pad008();
    virtual void Pad00C();
    virtual void Pad010();
    virtual void Pad014();
    virtual void Pad018();
    virtual void Pad01C();
    virtual void Pad020();
    virtual void Pad024();
    virtual void Pad028();
    virtual void Pad02C();
    virtual void Pad030();
    virtual void Pad034();
    virtual void Pad038();
    virtual void Pad03C();
    virtual void Pad040();
    virtual void Pad044();
    virtual void Pad048();
    virtual void Pad04C();
    virtual void Pad050();
    virtual void Pad054();
    virtual void Pad058();
    virtual void Pad05C();
    virtual void Pad060();
    virtual void Pad064();
    virtual void Pad068();
    virtual void Pad06C();
    virtual void Pad070();
    virtual void Pad074();
    virtual void Pad078();
    virtual void Pad07C();
    virtual void Pad080();
    virtual void Pad084();
    virtual void Pad088();
    virtual void Pad08C();
    virtual void Pad090();
    virtual void Pad094();
    virtual void Pad098();
    virtual void Pad09C();
    virtual void Pad0A0();
    virtual void Pad0A4();
    virtual void Pad0A8();
    virtual void Pad0AC();
    virtual void Pad0B0();
    virtual void Pad0B4();
    virtual void Pad0B8();
    virtual void Pad0BC();
    virtual void Pad0C0();
    virtual void Pad0C4();
    virtual void Pad0C8();
    virtual void Pad0CC();
    virtual void Pad0D0();
    virtual void Pad0D4();
    virtual void Pad0D8();
    virtual void Pad0DC();
    virtual void Pad0E0();
    virtual void Pad0E4();
    virtual void Pad0E8();
    virtual void Pad0EC();
    virtual void Pad0F0();
    virtual void Pad0F4();
    virtual void Pad0F8();
    virtual void Pad0FC();
    virtual void Pad100();
    virtual void Pad104();
    virtual void Pad108();
    virtual void Pad10C();
    virtual void ModifyStatBase(int nStatIdx, int nDelta, int nColC);

    void ApplyVisualModifier(int nModId, int nParam2, int nRow, float fScale);
};

class CNWSObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual CNWSCreature* AsNWSCreature();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual int IsPlayerCharacter();
};

class CGameEffect {
public:
    int m_nPad00[2];
    uint16_t m_nPad08;
    uint16_t m_nDurationType;
    float m_fParam0C;
    int m_nPad10[2];
    CObjectId m_idCreator;
    int m_nPad1C[47];
    int m_nRowIndex;

    int GetInteger(int nIndex);
};

class CWorldIconClient {
public:
    virtual ~CWorldIconClient() {}
    int ShouldShowFloatingText(CObjectId* pCreator, CObjectId* pTarget);
    void AddFloatingStatusText(CNWSCreature* pCreature, int nValue, int nStrRef);
};

class CEffectListHandler {
public:
    int OnApplyEffectStatModifyBase(CNWSObject* pTarget, CGameEffect* pEffect, int bLoadingGame);
};

int CEffectListHandler::OnApplyEffectStatModifyBase(CNWSObject* pTarget, CGameEffect* pEffect, int bLoadingGame) {
    int nResult = g_nEffectApplyContinue;
    if (pTarget == 0 || pEffect == 0) {
        return nResult;
    }

    CNWSCreature* pCreature = pTarget->AsNWSCreature();
    C2DA* p2DA = (*g_pp2DAManager)->Get2DA(0x48);
    int nRow = pEffect->m_nRowIndex;

    float fVal1 = 0.0f;
    p2DA->GetFLOATEntry(nRow, 1, &fVal1);
    pEffect->m_fParam0C = fVal1;

    int nColD = 0;
    p2DA->GetINTEntry(nRow, 0xd, &nColD);

    int nCol2 = 0;
    p2DA->GetINTEntry(nRow, 2, &nCol2);

    int nColC = 0;
    p2DA->GetINTEntry(nRow, 0xc, &nColC);

    for (int i = 0; i < 7; ++i) {
        int nStatDelta = 0;
        p2DA->GetINTEntry(nRow, i + 3, &nStatDelta);
        if (nStatDelta > 0) {
            if (nCol2 > 0) {
                nStatDelta *= pEffect->GetInteger(0);
            }
            if (pTarget->IsPlayerCharacter() != 0) {
                pCreature->ModifyStatBase(i, nStatDelta, nColC);
            } else {
                g_pExoBase->m_pExoDebug->LogError(
                    0x183,
                    ".\\ceffectlisthandlereffects.cpp",
                    "OnApplyEffectStatModifyBase : Can only modify a stat base for the PLAYER");
            }
        }
    }

    int nColA = 0;
    p2DA->GetINTEntry(nRow, 0xa, &nColA);
    if (nColA > 0) {
        pCreature->m_nFlags |= 0x20;
        if (nColD > 0 && CWorldIconClient().ShouldShowFloatingText(&pEffect->m_idCreator, &pCreature->m_idSelf) != 0) {
            CWorldIconClient().AddFloatingStatusText(pCreature, nColD, 0xeb32);
        }
    }

    int nColB = 0;
    p2DA->GetINTEntry(nRow, 0xb, &nColB);
    if (nColB > 0) {
        if (nColD > 0 && CWorldIconClient().ShouldShowFloatingText(&pEffect->m_idCreator, &pCreature->m_idSelf) != 0) {
            CWorldIconClient().AddFloatingStatusText(pCreature, nColD, 0xeb33);
        }
    }

    int nVfxId = 0;
    p2DA->GetINTEntry(nRow, 0xe, &nVfxId);
    if (nVfxId > 0) {
        CreateVisualEffect(nVfxId, pCreature->m_idSelf, 1, -2, 1, 0, 1);
    }

    int nColF = 0;
    p2DA->GetINTEntry(nRow, 0xf, &nColF);
    if (nColF > 0) {
        pCreature->ApplyVisualModifier(nColF, 1, nRow, 2.0f);
    }

    if ((pEffect->m_nDurationType & 7) == g_nDurType1 ||
        (pEffect->m_nDurationType & 7) == g_nDurType6 ||
        (pEffect->m_nDurationType & 7) == g_nDurType5 ||
        (pEffect->m_nDurationType & 7) == g_nDurType7) {
        nResult = g_nEffectApplyRemove;
    }

    return nResult;
}
