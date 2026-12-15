// Function: je_game_00445780
// Address:  0x00445780 (464 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:05:31.829Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00445780
/*
 * Notes:
 * PlayCombatImpactSound resolves and plays the combat hit sound cue for an attack from pSource onto pTarget using combat style nStyleId and move index nMoveIndex.
 * 
 * Parameters and key structs:
 * - pTarget (CGameObject*): queried via vtable+0x28 (IsCreature) and vtable+0x11c (GetMaterialType) for special material overrides (0x2a -> "hams", 0x2b -> "cb_hit_lmetal_wood", 0x2c -> "cb_hit_smetal_gen", 0x2d -> "cb_hit_wood_wood").
 * - pSource (CGameObject*): plays the override cue via inlined CGameObject::SoundSource_PlayOneShotCue (asserting in cgameobject.h line 0x12a if GetSoundObject() at vtable+0x88 is NULL), or plays the 2DA cue via PlayImpactSoundCue.
 * - nMoveIndex (int), nStyleId (unsigned int): index into g_pClientExoApp->m_pRules (+0xac)->m_pStyleTable (+0xc), where m_pStyles (+0x4c) has 0xbc-byte entries bounded by m_nNumStyles (+0x50). Valid style entries yield pStyle->m_pMoveTable (+0xc)->GetMove(nMoveIndex)->m_nHitSoundRow (+0x38); otherwise row 0.
 * 
 * Behavior and codegen:
 * If an override cue is non-empty, plays it directly; otherwise looks up col 3 of row nSoundRow in 2DA table 0x2d. Caching CRules* pRules = g_pClientExoApp->GetRules() and calling GetStyle(nStyleId) twice reproduces the /G7 0xbc shift-add stride and duplicate bounds check with zero diffs.
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnknown;

    CExoString();
    ~CExoString();

    CExoString& operator=(const char* sSource);
    unsigned int GetLength() const;
};

class CResHelper {
public:
    virtual ~CResHelper();
    unsigned char m_pad04[0x18];
};

class C2DATable {
public:
    virtual ~C2DATable();
    virtual void Unknown04();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut);
};

class C2DA : public CResHelper, public C2DATable {
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

extern C2DAManager** g_pp2DAManager;

struct CCombatMove {
    unsigned char m_pad00[0x38];
    int m_nHitSoundRow;
};

class CCombatMoveTable {
public:
    CCombatMove* GetMove(int nMoveIndex);
};

struct CCombatStyle {
    unsigned char m_pad00[0xc];
    CCombatMoveTable* m_pMoveTable;

    CCombatMoveTable* GetMoveTable() { return m_pMoveTable; }
};

struct CCombatStyleEntry {
    CCombatStyle* m_pStyle;
    unsigned char m_pad04[0xb8];
};

class CCombatStyleTable {
public:
    unsigned char m_pad00[0x4c];
    CCombatStyleEntry* m_pStyles;
    unsigned int m_nNumStyles;

    CCombatStyle* GetStyle(unsigned int nStyleId) {
        if (nStyleId < m_nNumStyles) {
            return m_pStyles[nStyleId].m_pStyle;
        }
        return NULL;
    }
};

class CRules {
public:
    unsigned char m_pad00[0xc];
    CCombatStyleTable* m_pStyleTable;

    CCombatStyleTable* GetStyleTable() { return m_pStyleTable; }
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xac];
    CRules* m_pRules;

    CRules* GetRules() { return m_pRules; }
};

extern CClientExoApp* g_pClientExoApp;

class CSoundObject {
public:
    void PlayOneShotCue(const CExoString* pCue, int nParam);
};

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual int IsCreature();              // +0x28
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual CSoundObject* GetSoundObject(); // +0x88
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual int GetMaterialType();         // +0x11c

    void SoundSource_PlayOneShotCue(const CExoString* pCue, int nParam) {
        if (!GetSoundObject()) {
            g_pExoBase->m_pDebug->Assert(
                0x12a,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::SoundSource_PlayOneShotCue() Object does not have soundobject data");
        }
        GetSoundObject()->PlayOneShotCue(pCue, nParam);
    }

    void PlayImpactSoundCue(const CExoString* pCue, int nParam);
};

void PlayCombatImpactSound(CGameObject* pTarget, CGameObject* pSource, int nMoveIndex, unsigned int nStyleId) {
    CExoString sSoundCue;
    CExoString sOverrideCue;

    if (pTarget->IsCreature() && pTarget->GetMaterialType() == 0x2a) {
        sOverrideCue = "hams";
    } else if (pTarget->IsCreature() && pTarget->GetMaterialType() == 0x2b) {
        sOverrideCue = "cb_hit_lmetal_wood";
    } else if (pTarget->IsCreature() && pTarget->GetMaterialType() == 0x2c) {
        sOverrideCue = "cb_hit_smetal_gen";
    } else if (pTarget->IsCreature() && pTarget->GetMaterialType() == 0x2d) {
        sOverrideCue = "cb_hit_wood_wood";
    }

    int nSoundRow;
    CRules* pRules = g_pClientExoApp->GetRules();
    if (pRules->GetStyleTable()->GetStyle(nStyleId) != NULL) {
        nSoundRow = pRules->GetStyleTable()->GetStyle(nStyleId)->GetMoveTable()->GetMove(nMoveIndex)->m_nHitSoundRow;
    } else {
        nSoundRow = 0;
    }

    if (sOverrideCue.GetLength() != 0) {
        pSource->SoundSource_PlayOneShotCue(&sOverrideCue, -1);
    } else {
        if ((*g_pp2DAManager)->Get2DA(0x2d)->GetCExoStringEntry(nSoundRow, 3, &sSoundCue)) {
            pSource->PlayImpactSoundCue(&sSoundCue, -1);
        }
    }
}
