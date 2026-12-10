// Function: je_anim_004aaa10
// Address:  0x004aaa10 (331 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:40:08.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaa10
/*
 * Notes:
 * CCreatureObject::HasSharedActiveTrigger (0x004aaa10, 331 bytes) determines whether the creature shares an active trigger/link object with a target object identified by CExoObjectId, delegating directly to a creature-to-creature relation check when the target is a creature.
 * 
 * Parameters:
 * - this (CCreatureObject*, ecx): Source creature holding m_pLinkList (+0x4FC, CObjectIdList* with m_nCount at +0x00 and CExoObjectId GetAt(int32_t) at 0x004fbe70).
 * - targetId (CExoObjectId, by value): 4-byte object ID of the target entity.
 * 
 * Algorithm & Side Effects:
 * 1. Resolves pTarget = g_pAppManager->m_pObjectTable->GetObjectById(targetId) [0x0076c924 + 0xA0 / 0x00461950]; returns 0 if null.
 * 2. Calls pTarget->AsCreature() (vtable +0x3C). If non-null, returns HasSharedRelationWithCreature(pTarget->AsCreature()) [0x004aa970].
 * 3. Calls pTarget->AsPlaceable() (vtable +0x18). If non-null, runs a nested loop over i in [0, m_pLinkList->m_nCount) and j in [0, pTarget->m_pTargetLinkList->m_nCount) (target list at +0x550).
 * 4. Whenever m_pLinkList->GetAt(i) == pTarget->m_pTargetLinkList->GetAt(j), resolves pShared = g_pAppManager->m_pObjectTable->GetObjectById(m_pLinkList->GetAt(i)). If pShared is non-null, pShared->AsTrigger() (vtable +0x24) is non-null, and its m_pActiveFlag (+0x1B8) pointer and pointed integer are both nonzero, returns 1 immediately.
 * 5. Returns 0 if no active shared trigger is found.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 /G7 allocates a 0x14-byte stack frame for spilled this, pTarget, and three sret CExoObjectId temporaries returned by GetAt (0x004fbe70). Member operator== evaluates rhs (target list j) before lhs (creature list i), and caching pObjTable, pMyList, pList, and pTable aligns scratch register phase across the entire loop.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CExoObjectId {
    uint32_t m_nId;

    CExoObjectId() : m_nId(0xFFFFFFFFu) {}

    bool operator==(const CExoObjectId& rhs) const {
        return m_nId == rhs.m_nId;
    }
};

class CObjectIdList {
public:
    int32_t m_nCount;

    CExoObjectId GetAt(int32_t nIndex);
};

struct CTriggerObject {
    uint8_t m_pad00[0x1B8];
    int32_t* m_pActiveFlag;
};

class CCreatureObject;

class CGameObject {
public:
    uint8_t m_pad04[0x54C];
    CObjectIdList* m_pTargetLinkList;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void* AsPlaceable();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual CTriggerObject* AsTrigger();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CCreatureObject* AsCreature();
};

class CObjectTable {
public:
    CGameObject* GetObjectById(const CExoObjectId& id);
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CObjectTable* m_pObjectTable;
};

extern CAppManager* g_pAppManager;

class CCreatureObject {
public:
    uint8_t m_pad00[0x4FC];
    CObjectIdList* m_pLinkList;

    int32_t HasSharedRelationWithCreature(CCreatureObject* pCreature);
    int32_t HasSharedActiveTrigger(CExoObjectId targetId);
};

int32_t CCreatureObject::HasSharedActiveTrigger(CExoObjectId targetId) {
    CObjectTable* pObjTable = g_pAppManager->m_pObjectTable;
    CGameObject* pTarget = pObjTable->GetObjectById(targetId);
    if (!pTarget) {
        return 0;
    }

    if (pTarget->AsCreature()) {
        return HasSharedRelationWithCreature(pTarget->AsCreature());
    }

    if (pTarget->AsPlaceable()) {
        for (int32_t i = 0; i < m_pLinkList->m_nCount; ++i) {
            for (int32_t j = 0; j < pTarget->m_pTargetLinkList->m_nCount; ++j) {
                CObjectIdList* pMyList = m_pLinkList;
                if (pMyList->GetAt(i) == pTarget->m_pTargetLinkList->GetAt(j)) {
                    CObjectIdList* pList = m_pLinkList;
                    CObjectTable* pTable = g_pAppManager->m_pObjectTable;
                    CGameObject* pShared = pTable->GetObjectById(pList->GetAt(i));
                    if (pShared && pShared->AsTrigger() && pShared->AsTrigger()->m_pActiveFlag && *pShared->AsTrigger()->m_pActiveFlag) {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}
