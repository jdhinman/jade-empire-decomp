// Function: je_crt_004e4a10
// Address:  0x004e4a10 (371 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:31:08.900Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e4a10
/*
 * Notes:
 * CGem::RemoveEffects iterates over a gem's m_EffectList and removes or reverses each effect on the target CGameObject according to its DurationType in 2DA table 6 (effects.2da).
 * 
 * Parameters & Key Offsets:
 * - this (ECX, CGem*): +0x40 m_EffectList (bounds-checked array asserting at exobase.h:1835 / 0x72b; +0x44 m_nNumElements, +0x4c m_pElements of 16-byte CGemEffectEntry { m_nEffectTag, m_nMagnitude, ... }).
 * - pTarget (arg1, CGameObject*): +0x08 m_oidSelf, +0x1a0 m_passiveEffects (RemoveEffect), vtable +0x80 FindEffectHandle(int, int), ApplyEffect(pEffect, 0, 0).
 * - nUnused (arg2, ret 0x8): unused parameter.
 * 
 * Algorithm & Side Effects:
 * 1. Loops i = 0..m_EffectList.m_nNumElements-1, reading entry.m_nEffectTag and entry.m_nMagnitude.
 * 2. Fetches 2DA table 6 via g_pResourceTableManager->m_pTables->Get2DA(6) and reads "DurationType" into nDurationType (default 0).
 * 3. If nDurationType == 0 (permanent/stat modifier): creates an inverse effect via g_pAppManager->m_pEffectManager->CreateEffect(nEffectTag, -nMagnitude), asserts at .\cgem.cpp:498 ("Bad effect tag in CGem's m_EffectList.") if NULL, sets creator to &pTarget->m_oidSelf, and applies it with ApplyEffect(pEffect, 0, 0).
 * 4. Else if nDurationType == 2 (passive/equipped): resolves pEffect = pTarget->FindEffectHandle(nEffectTag, nMagnitude)->ResolveEffect() and removes it from pTarget->m_passiveEffects if non-NULL.
 * 
 * Codegen: Scoping CExoString sCol("DurationType") as a named local ensures MSVC passes &sCol via lea ecx, [esp+0x20] instead of reusing eax from the temporary constructor, and destroys sCol before checking nDurationType.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* szSource);
    ~CExoString();
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CTwoDimArray {
public:
    int GetIntEntry(int nRow, const CExoString& sColumn, int* pOutValue);
};

class CTwoDimArrayTable {
public:
    CTwoDimArray* Get2DA(int nIndex);
};

class CResourceTableManager {
public:
    CTwoDimArrayTable* m_pTables;
};

extern CResourceTableManager* g_pResourceTableManager;

class CGameEffect {
public:
    void SetCreator(unsigned int* pCreatorId);
};

class CEffectManager {
public:
    CGameEffect* CreateEffect(int nEffectTag, int nMagnitude);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CEffectManager* m_pEffectManager;
};

extern CAppManager* g_pAppManager;

class CEffectHandle {
public:
    CGameEffect* ResolveEffect();
};

class CPassiveEffectList {
public:
    void RemoveEffect(CGameEffect* pEffect);
};

class CGameObject {
public:
    unsigned char m_pad04[0x04];
    unsigned int m_oidSelf;
    unsigned char m_pad0C[0x194];
    CPassiveEffectList m_passiveEffects;

    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual CEffectHandle* FindEffectHandle(int nEffectTag, int nMagnitude);

    void ApplyEffect(CGameEffect* pEffect, int nFlag1, int nFlag2);
};

struct CGemEffectEntry {
    int m_nEffectTag;
    int m_nMagnitude;
    int m_nReserved8;
    int m_nReservedC;
};

class CGemEffectList {
public:
    unsigned char m_pad00[0x04];
    int m_nNumElements;
    int m_nArraySize;
    CGemEffectEntry* m_pElements;

    CGemEffectEntry& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGem {
public:
    unsigned char m_pad00[0x40];
    CGemEffectList m_EffectList;

    void RemoveEffects(CGameObject* pTarget, int nUnused);
};

void CGem::RemoveEffects(CGameObject* pTarget, int nUnused) {
    for (int i = 0; i < m_EffectList.m_nNumElements; ++i) {
        CGemEffectEntry& entry = m_EffectList[i];
        int nEffectTag = entry.m_nEffectTag;
        int nMagnitude = entry.m_nMagnitude;

        CTwoDimArray* p2DA = g_pResourceTableManager->m_pTables->Get2DA(6);
        int nDurationType = 0;
        {
            CExoString sCol("DurationType");
            p2DA->GetIntEntry(nEffectTag, sCol, &nDurationType);
        }

        if (nDurationType == 0) {
            CGameEffect* pEffect = g_pAppManager->m_pEffectManager->CreateEffect(nEffectTag, -nMagnitude);
            if (!pEffect) {
                g_pExoBase->m_pDebug->Assert(0x1f2, ".\\cgem.cpp", "Bad effect tag in CGem's m_EffectList.");
            }
            pEffect->SetCreator(&pTarget->m_oidSelf);
            pTarget->ApplyEffect(pEffect, 0, 0);
        } else if (nDurationType == 2) {
            CGameEffect* pEffect = pTarget->FindEffectHandle(nEffectTag, nMagnitude)->ResolveEffect();
            if (pEffect) {
                pTarget->m_passiveEffects.RemoveEffect(pEffect);
            }
        }
    }
}
