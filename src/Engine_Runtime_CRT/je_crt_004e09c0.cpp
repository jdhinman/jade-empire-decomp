// Function: je_crt_004e09c0
// Address:  0x004e09c0 (507 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:30:23.872Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e09c0
/*
 * Notes:
 * Subsystem & Purpose: CGameObject_Effects::RemoveEffectById(uint64_t nEffectId, int bSkipDelayed) (VA 0x004E09C0, 507 bytes, Engine_Runtime_CRT / BioWare Aurora gameplay effect component) removes all active CGameEffect instances matching a 64-bit effect ID from a game object's active effect array, notifying each effect's creator component so dependent target links are cleared; if no active effect matched and bSkipDelayed is zero, it scans and deletes the first matching entry in the delayed/pending effect array.
 * 
 * Calling Convention & Registers: __thiscall with CGameObject_Effects* this in ECX and 3 stack dwords (uint64_t nEffectId at [esp+0x24..0x28] after the 0x10-byte local frame and 4 callee-saved pushes, plus int bSkipDelayed at [esp+0x2C]), callee-cleaned via ret 0xC. Returns int bRemoved in EAX (1 if at least one active effect was removed, 0 otherwise—note that removing a delayed effect leaves bRemoved == 0).
 * 
 * Struct Layouts & Callees: CGameObject_Effects holds CGameObject* m_pOwner at +0x00, CExoArrayList<CGameEffect*> m_aActiveEffects at +0x10 (m_nCount +0x00, m_nAlloc +0x04, m_pElements +0x08), and m_aDelayedEffects at +0x34. CGameEffect holds uint64_t m_nId at +0x00, uint32_t m_oidCreator at +0x18, and int m_bRemoving at +0xC4, with non-virtual ~CGameEffect at 0x0050F7D0 and operator delete at 0x006B2306. CAppManager (g_pAppManager) exposes CServerExoApp* at +0xA0 (GetGameObject at 0x00461950) and CEffectListHandler* at +0xA8 (OnEffectRemoved at 0x00401270). CGameObject stores uint32_t m_oidSelf at +0x08 and virtual GetCGameObject_Effects() at vtable +0x80 (slot 32), whose RemoveEffectTarget is at 0x004E0800. CExoArrayList::DelIndex is at 0x00471480 and bounds assertions invoke CExoDebug::AssertFail (0x006531F0) for exobase.h line 0x72B.
 * 
 * Edge Cases & Invariants: Active removal sets m_bRemoving = 1 before OnEffectRemoved and restores m_bRemoving = 0 if the handler rejects removal (!= g_nEffectRemoveSuccess). On successful removal, i is not incremented (continue) because DelIndex shifts subsequent elements down; delayed removal breaks after the first match and returns 0.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) Codegen Rationale: Guarding the active-effects while loop with if (pActive->m_nCount > 0) and binding CGameEffectArray* pActive = &m_aActiveEffects lets MSVC 7.1 /G7 unify the base register [ebx] for both pActive->m_nCount and (*pActive)[i], triggering CSE of m_nCount into EAX across the loop entry (L3/L19) and back-edge (L98/L99) while assigning ESI to j and EDI to pEffect in the delayed loop for an exact 158/158 instruction, 0 stack-delta match.
 */

#include "je_common.h"

extern int g_nEffectRemoveSuccess;

class CExoDebug {
public:
    void AssertFail(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pcExoDebug;
    CExoDebug* GetExoDebug() { return m_pcExoDebug; }
};
extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    uint64_t m_nId;
    unsigned char m_pad08[0x10];
    uint32_t m_oidCreator;
    unsigned char m_pad1C[0xA8];
    int m_bRemoving;

    ~CGameEffect();
};

class CGameObject_Effects;

class CGameObject {
public:
    virtual void VFunc00(); virtual void VFunc04(); virtual void VFunc08(); virtual void VFunc0C();
    virtual void VFunc10(); virtual void VFunc14(); virtual void VFunc18(); virtual void VFunc1C();
    virtual void VFunc20(); virtual void VFunc24(); virtual void VFunc28(); virtual void VFunc2C();
    virtual void VFunc30(); virtual void VFunc34(); virtual void VFunc38(); virtual void VFunc3C();
    virtual void VFunc40(); virtual void VFunc44(); virtual void VFunc48(); virtual void VFunc4C();
    virtual void VFunc50(); virtual void VFunc54(); virtual void VFunc58(); virtual void VFunc5C();
    virtual void VFunc60(); virtual void VFunc64(); virtual void VFunc68(); virtual void VFunc6C();
    virtual void VFunc70(); virtual void VFunc74(); virtual void VFunc78(); virtual void VFunc7C();
    virtual CGameObject_Effects* GetCGameObject_Effects();

    unsigned char m_pad04[0x04];
    uint32_t m_oidSelf;
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(uint32_t* pOid);
};

class CEffectListHandler {
public:
    int OnEffectRemoved(CGameObject* pOwner, CGameEffect* pEffect);
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServer;
    unsigned char m_padA4[0x04];
    CEffectListHandler* m_pEffectHandler;
    CServerExoApp* GetServerExoApp() { return m_pServer; }
};
extern CAppManager* g_pAppManager;

class CGameEffectArray {
public:
    int m_nCount;
    int m_nAlloc;
    CGameEffect** m_pElements;

    CGameEffect* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->GetExoDebug()->AssertFail(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void DelIndex(int nIndex);

    __forceinline void Remove(CGameEffect* pItem) {
        int nIndex;
        for (nIndex = 0; nIndex < m_nCount; nIndex++) {
            if ((*this)[nIndex] == pItem) {
                break;
            }
        }
        DelIndex(nIndex);
    }
};

class CGameObject_Effects {
public:
    CGameObject* m_pOwner;
    unsigned char m_pad04[0x0C];
    CGameEffectArray m_aActiveEffects;
    unsigned char m_pad1C[0x18];
    CGameEffectArray m_aDelayedEffects;

    void RemoveEffectTarget(uint32_t oidTarget);
    int RemoveEffectById(uint64_t nEffectId, int bSkipDelayed);
};

int CGameObject_Effects::RemoveEffectById(uint64_t nEffectId, int bSkipDelayed) {
    int bRemoved = 0;
    CEffectListHandler* pHandler = g_pAppManager->m_pEffectHandler;
    int i = 0;

    CGameEffectArray* pActive = &m_aActiveEffects;
    if (pActive->m_nCount > 0) {
        while (i < pActive->m_nCount) {
            CGameEffect* pEffect = (*pActive)[i];
            if (pEffect->m_nId == nEffectId) {
                CGameObject* pCreator = g_pAppManager->GetServerExoApp()->GetGameObject(&pEffect->m_oidCreator);
                pEffect->m_bRemoving = 1;
                CGameObject* pOwner = m_pOwner;
                if (pHandler->OnEffectRemoved(pOwner, pEffect) == g_nEffectRemoveSuccess) {
                    pActive->Remove(pEffect);
                    delete pEffect;
                    bRemoved = 1;
                    if (pCreator != 0 && pCreator->GetCGameObject_Effects() != 0) {
                        uint32_t oid = m_pOwner->m_oidSelf;
                        pCreator->GetCGameObject_Effects()->RemoveEffectTarget(oid);
                    }
                    continue;
                } else {
                    pEffect->m_bRemoving = 0;
                }
            }
            i++;
        }
    }

    if (!bRemoved && !bSkipDelayed) {
        for (int j = 0; j < m_aDelayedEffects.m_nCount; j++) {
            CGameEffect* pEffect = m_aDelayedEffects[j];
            if (pEffect->m_nId == nEffectId) {
                delete pEffect;
                m_aDelayedEffects.DelIndex(j);
                break;
            }
        }
    }

    return bRemoved;
}
