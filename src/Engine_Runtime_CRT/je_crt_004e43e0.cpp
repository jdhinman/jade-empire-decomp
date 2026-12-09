// Function: je_crt_004e43e0
// Address:  0x004e43e0 (240 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:20:52.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e43e0
/*
 * Notes:
 * CEffectGroupManager::UpdateEffects() (0x004e43e0, 240 bytes) ticks every active CGameEffect in a creature's effect linked list, enforces group stacking priorities, removes and deletes expired effects, and updates attached visuals for active type-0x1f49 effects.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> ebp): CEffectGroupManager instance with CExoLinkedList m_lEffects at +0x04 (head pointer at +0x04; GetNext 0x00654bc0; Remove 0x00654c40).
 * - CGameEffect fields: m_pVisual (+0x4c, CEffectVisual* with SetActive at vtable +0x40 and Update at vtable +0x14), m_nType (+0x70, uint16_t), m_bPersists (+0x74, uint8_t), m_nGroup (+0x85, uint8_t). Methods: Update (0x00513900), IsExpired (0x00511c70), ~CGameEffect (0x00512f50).
 * - CEffectGroupManager helpers: ResolveGroupPriority (0x004e3ba0), OnEffectRemoved (0x004e3c90).
 * - g_pAppManager (0x0076c924): float m_fFrameTime at +0x20, int32_t m_bUpdateVisuals at +0x48.
 * 
 * Algorithm & Side Effects:
 * 1. Obtains pPos = m_lEffects.GetHeadPos() and pEffect = m_lEffects.GetHead(); exits immediately if either is null.
 * 2. For each non-null effect: calls pEffect->Update() and ResolveGroupPriority(pEffect->m_nGroup, pEffect).
 * 3. If pEffect->IsExpired() is nonzero: when m_bPersists == 0 calls OnEffectRemoved(pEffect) and ResolveGroupPriority again; advances a copy pNextPos via GetNext, removes pPos from m_lEffects, deletes pEffect, and moves to pNextPos/pNextEffect.
 * 4. Otherwise, if g_pAppManager->m_bUpdateVisuals != 0 and pEffect->m_nType == 0x1f49, activates and updates pEffect->m_pVisual with m_fFrameTime, then advances via GetNext(pPos).
 * 
 * Codegen Notes:
 * Calling m_lEffects.GetHead() immediately after m_lEffects.GetHeadPos() allows MSVC 7.1 CSE to share the head pointer load while advancing its round-robin scratch register counter by +1, aligning every scratch register (eax/ecx/edx) through the entire loop body.
 */

class CEffectVisual {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Update(float fFrameTime);
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void SetActive(int32_t bActive);
};

struct CAppManager {
    uint8_t m_pad00[0x20];
    float   m_fFrameTime;
    uint8_t m_pad24[0x24];
    int32_t m_bUpdateVisuals;
};

extern CAppManager* g_pAppManager;

class CGameEffect {
public:
    uint8_t        m_pad00[0x4c];
    CEffectVisual* m_pVisual;
    uint8_t        m_pad50[0x20];
    uint16_t       m_nType;
    uint8_t        m_pad72[0x2];
    uint8_t        m_bPersists;
    uint8_t        m_pad75[0x10];
    uint8_t        m_nGroup;

    ~CGameEffect();
    void Update();
    int32_t IsExpired();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CGameEffect*        m_pObject;
};

struct CExoLinkedList {
    CExoLinkedListNode* m_pHead;

    CExoLinkedListNode* GetHeadPos() {
        return m_pHead;
    }

    CGameEffect* GetHead() {
        if (m_pHead == 0) {
            return 0;
        }
        return m_pHead->m_pObject;
    }

    CGameEffect* GetNext(CExoLinkedListNode*& pPos);
    void Remove(CExoLinkedListNode* pPos);
};

class CEffectGroupManager {
public:
    uint8_t        m_pad00[0x4];
    CExoLinkedList m_lEffects;

    void ResolveGroupPriority(uint8_t nGroup, CGameEffect* pEffect);
    void OnEffectRemoved(CGameEffect* pEffect);
    void UpdateEffects();
};

void CEffectGroupManager::UpdateEffects() {
    CExoLinkedListNode* pPos = m_lEffects.GetHeadPos();
    CGameEffect* pEffect = m_lEffects.GetHead();
    while (pEffect != 0) {
        pEffect->Update();
        ResolveGroupPriority(pEffect->m_nGroup, pEffect);
        if (pEffect->IsExpired()) {
            if (pEffect->m_bPersists == 0) {
                OnEffectRemoved(pEffect);
                ResolveGroupPriority(pEffect->m_nGroup, pEffect);
            }
            CExoLinkedListNode* pNextPos = pPos;
            CGameEffect* pNextEffect = m_lEffects.GetNext(pNextPos);
            m_lEffects.Remove(pPos);
            delete pEffect;
            pEffect = pNextEffect;
            pPos = pNextPos;
        } else {
            if (g_pAppManager->m_bUpdateVisuals != 0 && pEffect->m_nType == 0x1f49) {
                pEffect->m_pVisual->SetActive(1);
                pEffect->m_pVisual->Update(g_pAppManager->m_fFrameTime);
            }
            pEffect = m_lEffects.GetNext(pPos);
        }
    }
}
