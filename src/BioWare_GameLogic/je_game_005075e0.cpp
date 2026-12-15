// Function: je_game_005075e0
// Address:  0x005075e0 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:57:24.608Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005075e0
/*
 * Notes:
 * CNWSEffectListHandler::OnApplyCompoundEffect (BioWare Aurora Engine game effect list handler, BioWare_GameLogic.cpp).
 * 
 * Role & Parameters:
 * Applies a compound/derived game effect to a creature target (__thiscall, 2 stack arguments: CGameObject* pTarget, CGameEffect* pEffect). Always returns the global status value g_nEffectReturnOk (0).
 * 
 * Algorithm & Side Effects:
 * 1. Validates pTarget != NULL, pTarget->AsCreature() != NULL (vtable+0x18), and pEffect != NULL.
 * 2. Reads pEffect->GetInteger(0) and copy-constructs a local 12-byte CExoString sParam from *pEffect->GetString(0) under SEH unwinding.
 * 3. Calls g_pApp->GetObjectArray()->CreateEffect(nIntParam, sParam.AsINT()) (CServerExoApp::m_pObjectArray at +0xa0).
 * 4. If the spawned CGameEffect* pNewEffect is non-NULL, propagates creator ID via SetCreator(&pEffect->m_oidCreator) (+0x18), copies m_nSpellId (+0x1c), and applies pNewEffect to pTarget->AsCreature()->ApplyEffect(pNewEffect, 0, 0).
 * 5. Destroys sParam via ~CExoString() and returns g_nEffectReturnOk.
 * 
 * Codegen:
 * Using inline CServerExoApp::GetObjectArray() and CGameEffect::GetSpellId()/SetSpellId() accessors reproduces MSVC 7.1's exact callee-saved coloring (pTarget in EBX, pEffect in EDI, m_pObjectArray in EBP across AsINT(), and in-place EDI reload for m_nSpellId).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const CExoString& sSource);
    ~CExoString();
    int AsINT() const;
};

class CGameEffect {
public:
    unsigned char m_pad00[0x18];
    unsigned int m_oidCreator;
    int m_nSpellId;

    int GetInteger(int nIndex) const;
    const CExoString* GetString(int nIndex) const;
    void SetCreator(const unsigned int* pCreator);
    int GetSpellId() const { return m_nSpellId; }
    void SetSpellId(int nId) { m_nSpellId = nId; }
};

class CNWSCreature {
public:
    void ApplyEffect(CGameEffect* pEffect, int bParam1, int bParam2);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsCreature();
};

class CGameObjectArray {
public:
    CGameEffect* CreateEffect(int nIntParam, int nStrIntParam);
};

class CServerExoApp {
public:
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() {
        return m_pObjectArray;
    }
};

extern CServerExoApp* g_pApp;
extern int g_nEffectReturnOk;

class CNWSEffectListHandler {
public:
    int OnApplyCompoundEffect(CGameObject* pTarget, CGameEffect* pEffect);
};

int CNWSEffectListHandler::OnApplyCompoundEffect(CGameObject* pTarget, CGameEffect* pEffect) {
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        int nIntParam = pEffect->GetInteger(0);
        CExoString sParam(*pEffect->GetString(0));
        CGameEffect* pNewEffect = g_pApp->GetObjectArray()->CreateEffect(nIntParam, sParam.AsINT());
        if (pNewEffect != 0) {
            pNewEffect->SetCreator(&pEffect->m_oidCreator);
            pNewEffect->SetSpellId(pEffect->GetSpellId());
            pTarget->AsCreature()->ApplyEffect(pNewEffect, 0, 0);
        }
    }
    return g_nEffectReturnOk;
}
