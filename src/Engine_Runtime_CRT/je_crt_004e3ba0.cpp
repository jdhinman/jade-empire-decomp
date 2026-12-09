// Function: je_crt_004e3ba0
// Address:  0x004e3ba0 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:13:50.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3ba0
/*
 * Notes:
 * CEffectGroupManager::ResolveGroupPriority(uint8_t nGroup, int32_t nFlags) (0x004e3ba0, 233 bytes) performs a two-pass priority resolution over a creature's linked list of active status effects for a given stacking group, ensuring priority-0 (non-exclusive) effects stay active and only the lowest-numbered (highest-priority) exclusive effect remains active.
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CEffectGroupManager instance with CExoLinkedList m_lEffects at +0x04 (head node pointer at +0x04, node payload CGameEffect* at node+0x08, GetNext at 0x00654bc0).
 * - nGroup (stack +0x4, uint8_t): effect stacking group ID; 0xff is the ungrouped sentinel and returns immediately.
 * - nFlags (stack +0x8, int32_t): unused argument cleaned by ret 0x8.
 * - CGameEffect fields: m_bExpired (+0x6c), m_nPriority (+0x84, uint8_t; 0 = always active, 1..255 = exclusive priority where smaller values win), m_nGroup (+0x85, uint8_t), m_bActive (+0x88); Activate at 0x00513140, Deactivate at 0x00511d80.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if nGroup == 0xff.
 * 2. Pass 1: iterates m_lEffects; for non-expired effects matching nGroup, immediately activates inactive priority-0 effects, and tracks the last effect achieving the minimum non-zero m_nPriority (<= nBestPriority) in pBestEffect.
 * 3. Pass 2: iterates m_lEffects again; for non-expired non-zero-priority effects matching nGroup, activates pBestEffect if inactive and deactivates all other effects in the group if currently active.
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7. Writing CExoLinkedList::GetHead() with if (m_pHead == 0) return 0; reproduces both the zero-redundant first-pass null check and the jne/xor ecx,ecx second-pass sequence along with the exact lea esp,[esp+0x0] loop alignment.
 */

class CGameEffect {
public:
    uint8_t  m_pad00[0x6c];
    int32_t  m_bExpired;
    uint8_t  m_pad70[0x14];
    uint8_t  m_nPriority;
    uint8_t  m_nGroup;
    uint8_t  m_pad86[0x2];
    int32_t  m_bActive;

    void Activate();
    void Deactivate();
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CGameEffect*        m_pObject;
};

struct CExoLinkedList {
    CExoLinkedListNode* m_pHead;

    CGameEffect* GetHead() {
        if (m_pHead == 0) {
            return 0;
        }
        return m_pHead->m_pObject;
    }

    CExoLinkedListNode* GetHeadPos() {
        return m_pHead;
    }

    CGameEffect* GetNext(CExoLinkedListNode*& pPos);
};

class CEffectGroupManager {
public:
    uint8_t        m_pad00[0x4];
    CExoLinkedList m_lEffects;

    void ResolveGroupPriority(uint8_t nGroup, int32_t nFlags);
};

void CEffectGroupManager::ResolveGroupPriority(uint8_t nGroup, int32_t nFlags) {
    uint8_t nBestPriority = 0xff;
    if (nGroup == 0xff) {
        return;
    }

    CGameEffect* pBestEffect = 0;
    CGameEffect* pEffect = m_lEffects.GetHead();
    CExoLinkedListNode* pPos = m_lEffects.GetHeadPos();
    while (pPos != 0) {
        if (pEffect->m_bExpired == 0 && pEffect->m_nGroup == nGroup) {
            if (pEffect->m_nPriority == 0) {
                if (pEffect->m_bActive == 0) {
                    pEffect->Activate();
                }
            } else if (pEffect->m_nPriority <= nBestPriority) {
                nBestPriority = pEffect->m_nPriority;
                pBestEffect = pEffect;
            }
        }
        pEffect = m_lEffects.GetNext(pPos);
    }

    pEffect = m_lEffects.GetHead();
    pPos = m_lEffects.GetHeadPos();
    while (pPos != 0) {
        if (pEffect->m_bExpired == 0 &&
            pEffect->m_nGroup == nGroup &&
            pEffect->m_nPriority != 0) {
            if (pEffect == pBestEffect) {
                if (pEffect->m_bActive == 0) {
                    pEffect->Activate();
                }
            } else {
                if (pEffect->m_bActive != 0) {
                    pEffect->Deactivate();
                }
            }
        }
        pEffect = m_lEffects.GetNext(pPos);
    }
}
