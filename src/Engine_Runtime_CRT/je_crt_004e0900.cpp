// Function: je_crt_004e0900
// Address:  0x004e0900 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:20:11.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0900
/*
 * Notes:
 * Function: CEffectComponent::RemoveEffect(CGameEffect* pEffect)
 * Subsystem: Gameplay / Game Object Effect Component
 * 
 * Role: Removes an active CGameEffect from a game object's effect component: marks the effect as removing, invokes the global effect manager's removal handler, and on success deletes the effect from the component's CExoArrayList, unregisters the owner from the creator's effect component, and frees pEffect.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CEffectComponent:
 *   - +0x00: CGameObject* m_pOwner (m_nObjectId at +0x08; virtual GetEffectComponent() at vtable +0x80).
 *   - +0x10: CExoArrayList<CGameEffect*> m_aEffects (DelIndex at 0x00471480).
 * - pEffect (CGameEffect*):
 *   - +0x18: CObjectID m_oidCreator.
 *   - +0xc4: int m_bRemoving.
 *   - Non-virtual destructor ~CGameEffect() at 0x0050f7d0.
 * - Global g_pGameApp (0x0076c924):
 *   - +0xa0: CClientExoApp* m_pClientApp (GetGameObject at 0x00461950).
 *   - +0xa8: CEffectManager* m_pEffectManager (OnEffectRemoved at 0x00401270).
 * - Global g_nEffectRemovedSuccess (0x006f4e74 == 1).
 * 
 * Algorithm & Side Effects:
 * 1. Sets pEffect->m_bRemoving = 1 and calls m_pEffectManager->OnEffectRemoved(m_pOwner, pEffect).
 * 2. If return != g_nEffectRemovedSuccess, resets pEffect->m_bRemoving = 0 and returns.
 * 3. Otherwise removes pEffect from m_aEffects via inline IndexOf + DelIndex.
 * 4. Resolves pCreator via GetGameObject(pEffect->m_oidCreator); if pCreator and its effect component exist, calls RemoveDependent(m_pOwner->m_nObjectId) (0x004e0800).
 * 5. Deletes pEffect (~CGameEffect + operator delete).
 * 
 * Compiler Notes:
 * Caching pMgr before setting m_bRemoving = 1, calling inline GetOwner() and GetClientApp(), and binding nId = m_pOwner->m_nObjectId align MSVC 7.1's scratch register round-robin phase across all 64 instructions.
 */

extern const int g_nEffectRemovedSuccess;

struct CObjectID {
    unsigned int m_nId;
};

struct CGameEffect {
    unsigned char m_pad00[0x18];
    CObjectID m_oidCreator;
    unsigned char m_pad1C[0xa8];
    int m_bRemoving;

    ~CGameEffect();
};

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    void DelIndex(int nIndex);

    int IndexOf(T elem) {
        for (int i = 0; i < m_nCount; i++) {
            if (m_pElements[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    void Remove(T elem) {
        DelIndex(IndexOf(elem));
    }
};

class CEffectComponent {
public:
    struct CGameObject* m_pOwner;
    unsigned char m_pad04[0xc];
    CExoArrayList<CGameEffect*> m_aEffects;

    struct CGameObject* GetOwner() { return m_pOwner; }
    void RemoveDependent(unsigned int nObjectId);
    void RemoveEffect(CGameEffect* pEffect);
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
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
    virtual CEffectComponent* GetEffectComponent();

    unsigned char m_pad04[0x4];
    unsigned int m_nObjectId;
};

struct CEffectManager {
    int OnEffectRemoved(CGameObject* pTarget, CGameEffect* pEffect);
};

struct CClientExoApp {
    CGameObject* GetGameObject(const CObjectID& oid);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientApp;
    unsigned char m_padA4[0x4];
    CEffectManager* m_pEffectManager;

    CClientExoApp* GetClientApp() { return m_pClientApp; }
};

extern CGameApp* g_pGameApp;

void CEffectComponent::RemoveEffect(CGameEffect* pEffect) {
    CEffectManager* pMgr = g_pGameApp->m_pEffectManager;
    pEffect->m_bRemoving = 1;
    if (pMgr->OnEffectRemoved(GetOwner(), pEffect) == g_nEffectRemovedSuccess) {
        m_aEffects.Remove(pEffect);
        CGameObject* pCreator = g_pGameApp->GetClientApp()->GetGameObject(pEffect->m_oidCreator);
        if (pCreator && pCreator->GetEffectComponent()) {
            unsigned int nId = m_pOwner->m_nObjectId;
            pCreator->GetEffectComponent()->RemoveDependent(nId);
        }
        delete pEffect;
    } else {
        pEffect->m_bRemoving = 0;
    }
}
