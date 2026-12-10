// Function: je_crt_004bdce0
// Address:  0x004bdce0 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:58:56.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bdce0
/*
 * Notes:
 * CServerCreature::SharesActiveEffectWith (server creature / area-effect tracking subsystem) tests whether two creatures currently share any active tracked effect/trigger object whose runtime active state count is non-zero.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CServerCreature instance.
 *   - +0x550: m_pEffectObjectList (CObjectIdList*) whose +0x00 holds the integer element count m_nCount and whose GetObjectId(int32_t) method returns a CObjectId by value via hidden sret pointer.
 * - pOther ([esp+0x1C] after prologue): target CServerCreature* to compare against.
 * 
 * Algorithm & Side Effects:
 * 1. If pOther is null, branches directly to the shared return 0 epilogue.
 * 2. Performs an O(N * M) nested loop over i = 0..this->m_pEffectObjectList->m_nCount-1 and j = 0..pOther->m_pEffectObjectList->m_nCount-1, fetching oidSelf and oidOther via CObjectIdList::GetObjectId.
 * 3. Whenever oidSelf.m_nId == oidOther.m_nId, resolves oidOther through g_pAppManager->GetServerExoApp()->GetGameObject(oidOther). If the returned CGameObject is non-null, its virtual slot +0x24 (AsEffectObject) returns non-null, m_pActiveState at +0x1B8 is non-null, and m_pActiveState->m_nActiveCount at +0x00 is non-zero, returns 1 immediately.
 * 4. Returns 0 if no matching active object is found. Pure read-only query with no state mutations.
 * 
 * Compiler Codegen Notes:
 * Guarding the nested loops with if (pOther) shares the bottom return 0 epilogue and prevents callee-saved shrink-wrapping of push ebp/push edi. Because CObjectId has a user-defined copy constructor, GetObjectId uses hidden-sret delivery, and MSVC reuses the dead parameter slot [esp+0x1C] for oidOther while spilling this to [esp+0x14].
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CObjectIdList {
public:
    int32_t m_nCount;

    CObjectId GetObjectId(int32_t nIndex);
};

struct SActiveEffectState {
    int32_t m_nActiveCount;
};

class CServerEffectObject {
public:
    uint8_t m_pad00[0x1B8];
    SActiveEffectState* m_pActiveState;
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08();
    virtual CServerEffectObject* AsEffectObject();
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CServerCreature {
public:
    uint8_t m_pad00[0x550];
    CObjectIdList* m_pEffectObjectList;

    int32_t SharesActiveEffectWith(CServerCreature* pOther);
};

int32_t CServerCreature::SharesActiveEffectWith(CServerCreature* pOther) {
    if (pOther) {
        for (int32_t i = 0; i < m_pEffectObjectList->m_nCount; ++i) {
            for (int32_t j = 0; j < pOther->m_pEffectObjectList->m_nCount; ++j) {
                CObjectId oidSelf = m_pEffectObjectList->GetObjectId(i);
                CObjectId oidOther = pOther->m_pEffectObjectList->GetObjectId(j);
                if (oidSelf.m_nId == oidOther.m_nId) {
                    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(oidOther);
                    if (pObj &&
                        pObj->AsEffectObject() &&
                        pObj->AsEffectObject()->m_pActiveState &&
                        pObj->AsEffectObject()->m_pActiveState->m_nActiveCount) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
