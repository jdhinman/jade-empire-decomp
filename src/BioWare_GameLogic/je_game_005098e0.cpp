// Function: je_game_005098e0
// Address:  0x005098e0 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:48:00.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005098e0
/*
 * Notes:
 * Effect-apply handler, __thiscall with three stack arguments (object, effect, unused third), ret 0xc. A null effect returns the first status global. The object is converted through virtual slot +0x18, and slot +0x28 of the result returns the block holding the integer at +0x70c. If that block is missing, an assert-style reporter is called with line 0xfcf and the first status is returned. Otherwise effect+0xd8 is added to +0x70c. The low three bits of the 16-bit field at effect+0x0a are compared with a global to choose between two status globals. A null converted object passes the guard and would fault afterwards. Names are inferred. Twin: sub_00509a00 for +0x710.
 */

class CNWSCreatureStats {
public:
    char m_pad000[0x70c];
    int m_nFortitudeBonus; // +0x70c

    int GetFortitudeBonus() { return m_nFortitudeBonus; }
    void SetFortitudeBonus(int nBonus) { m_nFortitudeBonus = nBonus; }
};

class CNWSCreature {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual CNWSCreatureStats* GetStats(); // +0x28
};

class CNWSObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual CNWSCreature* AsCreature(); // +0x18
};

class CGameEffect {
public:
    char m_pad00[0x0a];
    unsigned short m_nSubType; // +0x0a
    char m_pad0c[0xcc];
    int m_nAmount; // +0xd8

    unsigned short GetDurationType() { return m_nSubType & 7; }
};

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;
extern const char g_sEffectHandlerFile[];
extern const char g_sCreatureAssert[];
extern int g_nEffectDelete;
extern int g_nEffectKeep;
extern unsigned short g_nDurationTypeInstant;

class CNWSEffectListHandler {
public:
    int OnApplyBonus(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame);
};

int CNWSEffectListHandler::OnApplyBonus(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame) {
    if (!pEffect) {
        return g_nEffectDelete;
    }

    CNWSCreature* pCreature = pObject->AsCreature();
    if (pCreature && !pCreature->GetStats()) {
        g_pExoBase->m_pDebug->Assert(0xfcf, g_sEffectHandlerFile, g_sCreatureAssert);
        return g_nEffectDelete;
    }

    int nAmount = pEffect->m_nAmount;
    int nBonus = pCreature->GetStats()->GetFortitudeBonus();
    nBonus += nAmount;
    pCreature->GetStats()->SetFortitudeBonus(nBonus);
    if (pEffect->GetDurationType() == g_nDurationTypeInstant) {
        return g_nEffectDelete;
    }
    return g_nEffectKeep;
}
