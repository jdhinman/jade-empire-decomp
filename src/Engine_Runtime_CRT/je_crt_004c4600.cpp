// Function: je_crt_004c4600
// Address:  0x004c4600 (459 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:02:01.633Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c4600
/*
 * Notes:
 * CServerCreature::CheckTriggerPermissions(Vector3 vPosition) validates whether a server creature is permitted to move to a candidate world position by evaluating trigger-volume exit and entry permissions against the active module.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CServerCreature*`): creature object whose `m_idSelf` (`uint32_t` at `+0x08`) identifies the actor and whose `m_pActiveTriggers` (`CExoArrayList<uint32_t>*` at `+0x550`) holds the object IDs of triggers currently containing the creature.
 * - `vPosition` (stack `+0x04..+0x0c`, `Vector3` by value, `ret 0xc`): candidate 3D target position.
 * - Globals: `g_pAppManager->m_pServerExoApp` (`+0xa0`) provides module lookup (`GetModule()`) and object resolution (`GetGameObject(const uint32_t&)`); `g_pExoBase->m_pExoDebug` (`+0x08`) handles bounds-check assertions in `CExoArrayList::operator[]` (`exobase.h` line 1835).
 * 
 * Algorithm & Edge Cases:
 * - Returns `0` immediately if `GetModule()` returns null.
 * - Otherwise constructs two stack `CExoArrayList<uint32_t>` lists (`aEnterTriggers` and `aExitTriggers`), copies `*m_pActiveTriggers` into `aExitTriggers`, sets `bResult = 1`, and queries `pModule->GetTriggerTransitions(vPosition, aExitTriggers, aEnterTriggers)`.
 * - If transitions exist, iterates through `aExitTriggers` checking `AsTrigger()->CanObjectExit(m_idSelf)` (vtable `+0x24`), breaking with `bResult = 0` on denial, then unconditionally iterates `aEnterTriggers` checking `CanObjectEnter(m_idSelf)` and breaking with `bResult = 0` on denial.
 * 
 * Codegen Notes:
 * - Two local `CExoArrayList<uint32_t>` objects with non-trivial `delete[]` destructors generate a two-state SEH unwind frame (`fs:0`), exact `sub esp, 0x1c`, and `CAppManager::GetServerExoApp()` inline accessors reproduce MSVC 7.1's exact scratch-register coloring.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    CExoArrayList() : m_nCount(0), m_nAllocated(0), m_pElements(0) {}
    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    CExoArrayList<T>& operator=(const CExoArrayList<T>& other);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CServerTrigger {
public:
    int CanObjectExit(const uint32_t& oidObject);
    int CanObjectEnter(const uint32_t& oidObject);
};

class CGameObject {
public:
    virtual void DestructorSlot0();
    virtual void DestructorSlot1();
    virtual void DestructorSlot2();
    virtual void DestructorSlot3();
    virtual void DestructorSlot4();
    virtual void DestructorSlot5();
    virtual void DestructorSlot6();
    virtual void DestructorSlot7();
    virtual void DestructorSlot8();
    virtual CServerTrigger* AsTrigger();
};

class CServerModule {
public:
    int GetTriggerTransitions(const Vector3& vPosition, CExoArrayList<uint32_t>& aExitTriggers, CExoArrayList<uint32_t>& aEnterTriggers);
};

class CServerExoApp {
public:
    CServerModule* GetModule();
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CServerCreature {
public:
    unsigned char m_pad00[0x8];
    uint32_t m_idSelf;
    unsigned char m_pad0c[0x544];
    CExoArrayList<uint32_t>* m_pActiveTriggers;

    int CheckTriggerPermissions(Vector3 vPosition);
};

int CServerCreature::CheckTriggerPermissions(Vector3 vPosition) {
    int bResult = 0;
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CServerModule* pModule = pServer->GetModule();
    if (pModule != 0) {
        CExoArrayList<uint32_t> aEnterTriggers;
        CExoArrayList<uint32_t> aExitTriggers;
        CExoArrayList<uint32_t>* pActive = m_pActiveTriggers;
        aExitTriggers = *pActive;

        bResult = 1;
        int bTransitions = pModule->GetTriggerTransitions(vPosition, aExitTriggers, aEnterTriggers);
        if (bTransitions != 0) {
            for (int i = 0; i < aExitTriggers.m_nCount; ++i) {
                CServerTrigger* pTrigger = g_pAppManager->GetServerExoApp()->GetGameObject(aExitTriggers[i])->AsTrigger();
                if (!pTrigger->CanObjectExit(m_idSelf)) {
                    bResult = 0;
                    break;
                }
            }
            for (int i = 0; i < aEnterTriggers.m_nCount; ++i) {
                CServerTrigger* pTrigger = g_pAppManager->GetServerExoApp()->GetGameObject(aEnterTriggers[i])->AsTrigger();
                if (!pTrigger->CanObjectEnter(m_idSelf)) {
                    bResult = 0;
                    break;
                }
            }
        }
    }
    return bResult;
}
