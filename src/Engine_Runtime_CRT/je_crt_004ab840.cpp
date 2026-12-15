// Function: je_crt_004ab840
// Address:  0x004ab840 (482 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:22:35.611Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ab840
/*
 * Notes:
 * Role & Subsystem: CServerCreature::CheckTriggerTransitions (Engine_Runtime_CRT.cpp) validates whether a moving server object can transition out of its current area triggers and into any triggers at a target position, updating its active trigger list on success.
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CServerCreature instance; m_idSelf at +0x08 (OBJECT_ID), m_pTriggerList at +0x4FC (CTriggerList* derived from CExoArrayList<OBJECT_ID>).
 * - vOldPos, vNewPos (CVector, 12 bytes each by value), bForce (int): only vNewPos is queried against the area trigger set; vOldPos and bForce are unused in this path.
 * - g_pAppManager->m_pServerExoApp at +0xA0 provides GetCurrentArea() and GetGameObject(OBJECT_ID*).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the active CServerArea via g_pAppManager->GetServerExoApp()->GetCurrentArea(); returns 0 immediately if null.
 * 2. Constructs two stack-allocated CExoArrayList<OBJECT_ID> lists (arrEntered, arrExited), copies *m_pTriggerList into arrExited, and defaults bCanMove to 1.
 * 3. Calls pArea->QueryTriggerTransitions(&vNewPos, &arrExited, &arrEntered) to compute exited and entered trigger IDs.
 * 4. If transitions occurred, iterates over arrExited calling AsTrigger()->CanExitTrigger(&m_idSelf) and over arrEntered calling AsTrigger()->CanEnterTrigger(&m_idSelf), clearing bCanMove to 0 on any refusal without short-circuiting so all trigger checks execute.
 * 5. If bCanMove remains non-zero, commits the transition via m_pTriggerList->UpdateTriggers(&arrEntered, &arrExited).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 emits C++ EH unwinding (states 0 and 1) for the two local CExoArrayList<OBJECT_ID> destructors, inlines CExoArrayList::operator[] bounds-checking asserts (exobase.h line 0x72b), and preserves exact argument/receiver evaluation order via CAppManager::GetServerExoApp() and local pTrigger/bChanged temporaries.
 */

typedef unsigned long OBJECT_ID;

struct CVector {
    float x;
    float y;
    float z;
};

struct CExoAssertManager {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoDebug {
    unsigned char m_pad00[0x08];
    CExoAssertManager* m_pAssert;
};

extern CExoDebug* g_pExoDebug;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    CExoArrayList() : m_nNum(0), m_nArraySize(0), m_pElements(0) {}
    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    CExoArrayList<T>& operator=(const CExoArrayList<T>& other);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoDebug->m_pAssert->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CTriggerList : public CExoArrayList<OBJECT_ID> {
public:
    void UpdateTriggers(CExoArrayList<OBJECT_ID>* pEntered, CExoArrayList<OBJECT_ID>* pExited);
};

class CServerTrigger {
public:
    int CanExitTrigger(OBJECT_ID* pObjectId);
    int CanEnterTrigger(OBJECT_ID* pObjectId);
};

class CGameObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual CServerTrigger* AsTrigger();
};

class CServerArea {
public:
    int QueryTriggerTransitions(
        CVector* pNewPos,
        CExoArrayList<OBJECT_ID>* pExited,
        CExoArrayList<OBJECT_ID>* pEntered);
};

class CServerExoApp {
public:
    CServerArea* GetCurrentArea();
    CGameObject* GetGameObject(OBJECT_ID* pObjectId);
};

struct CAppManager {
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CServerCreature {
public:
    unsigned char m_pad00[0x08];
    OBJECT_ID m_idSelf;
    unsigned char m_pad0c[0x4f0];
    CTriggerList* m_pTriggerList;

    int CheckTriggerTransitions(CVector vOldPos, CVector vNewPos, int bForce);
};

int CServerCreature::CheckTriggerTransitions(CVector vOldPos, CVector vNewPos, int bForce) {
    int bCanMove = 0;
    CServerArea* pArea = g_pAppManager->GetServerExoApp()->GetCurrentArea();
    if (pArea != 0) {
        CExoArrayList<OBJECT_ID> arrEntered;
        CExoArrayList<OBJECT_ID> arrExited;
        arrExited = *m_pTriggerList;

        bCanMove = 1;
        int bChanged = pArea->QueryTriggerTransitions(&vNewPos, &arrExited, &arrEntered);
        if (bChanged != 0) {
            for (int i = 0; i < arrExited.m_nNum; i++) {
                CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(&arrExited[i]);
                CServerTrigger* pTrigger = pObj->AsTrigger();
                if (pTrigger->CanExitTrigger(&m_idSelf) == 0) {
                    bCanMove = 0;
                }
            }
            for (int i = 0; i < arrEntered.m_nNum; i++) {
                CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(&arrEntered[i]);
                CServerTrigger* pTrigger = pObj->AsTrigger();
                if (pTrigger->CanEnterTrigger(&m_idSelf) == 0) {
                    bCanMove = 0;
                }
            }
            if (bCanMove != 0) {
                m_pTriggerList->UpdateTriggers(&arrEntered, &arrExited);
            }
        }
    }
    return bCanMove;
}
