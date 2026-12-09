// Function: je_crt_004c0750
// Address:  0x004c0750 (593 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:05:35.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c0750
/*
 * Notes:
 * CNWSCreature::UpdateTriggerOverlap (0x004c0750) updates the set of area triggers currently overlapped by a creature as it moves from vOldPos to vNewPos, firing exit and enter callbacks on affected CNWSTrigger objects.
 * 
 * Parameters & Key Offsets:
 * - `this` (CNWSCreature*): reads `m_oidSelf` (CGameObjectId) at +0x08 and `m_pCurrentTriggers` (CExoArrayList<CGameObjectId>*) at +0x550.
 * - `vOldPos` (CVector, by value, 12 bytes): previous world position used for swept segment trigger intersection.
 * - `vNewPos` (CVector, by value, 12 bytes): new world position used for point-in-trigger queries and segment endpoint.
 * - `bSkipLineCheck` (int32_t): when non-zero, bypasses swept-segment intersection (used for teleports or discrete spawns).
 * - Global `g_pClientExoApp` (+0xA0 `m_pServer`) resolves the active CNWSArea via `GetArea()` and looks up trigger objects via `GetGameObject(oid)`.
 * - `CExoArrayList<CGameObjectId>` layout: `m_nCount` (+0x00), `m_nAllocated` (+0x04), `m_pElements` (+0x08); bounds-checked `operator[]` invokes `g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` on out-of-range indices.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the active CNWSArea; if null, immediately returns 0.
 * 2. Constructs two stack-allocated `CExoArrayList<CGameObjectId>` lists (`aEntered` and `aExited`), initializing `aExited` by deep-copying `*m_pCurrentTriggers`.
 * 3. Queries `pArea->CheckTriggersAtPoint(&vNewPos, &aExited, &aEntered)` and, unless `bSkipLineCheck` is set, also calls `pArea->CheckTriggersAlongSegment(&vOldPos, &vNewPos, &aExited, &aEntered)`. Triggers still containing the creature are removed from `aExited`; newly entered triggers are appended to `aEntered`.
 * 4. If either query reports trigger state changes, iterates `aExited`, checking `GetGameObject` for null before calling `AsNWSTrigger()` (vtable slot +0x24) and `CNWSTrigger::OnExit(m_oidSelf)`. Then iterates `aEntered`, calling `AsNWSTrigger()->OnEnter(m_oidSelf)`. Any callback returning 0 clears `bResult`.
 * 5. Only when `bResult` remains 1 does `m_pCurrentTriggers->ApplyTriggerChanges(&aEntered, &aExited)` commit the updated overlap list.
 * 
 * Compiler / Codegen Notes:
 * - Single-return structure (`int32_t bResult = 0; if (pArea) { ... } return bResult;`) preserves callee-saved register allocation and avoids shrink-wrapping `edi`.
 * - Two local `CExoArrayList` instances establish an MSVC 7.1 C++ EH frame (`fs:[0]`) with unwind states 0 and 1, inlining the null-checked `operator delete` destructor on scope exit.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CVector {
    float x;
    float y;
    float z;
};

struct CGameObjectId {
    uint32_t m_nId;
};

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    CExoArrayList() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    CExoArrayList& operator=(const CExoArrayList& other);

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(
                0x72B,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElements[nIndex];
    }

    void ApplyTriggerChanges(CExoArrayList* pEntered, CExoArrayList* pExited);
};

class CNWSTrigger {
public:
    int32_t OnExit(const CGameObjectId& oidObject);
    int32_t OnEnter(const CGameObjectId& oidObject);
};

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(CGameObjectId oidObject);
    virtual void ResetUpdateTimes(uint32_t nCalendarDay, uint32_t nTimeOfDay);
    virtual void* AsNWSObject();
    virtual void* AsNWSItem();
    virtual void* AsNWSCreature();
    virtual void* AsNWSPlaceable();
    virtual void* AsNWSDoor();
    virtual void* AsNWSArea();
    virtual CNWSTrigger* AsNWSTrigger();
};

class CNWSArea {
public:
    int32_t CheckTriggersAtPoint(CVector* pPos, CExoArrayList<CGameObjectId>* pExited, CExoArrayList<CGameObjectId>* pEntered);
    int32_t CheckTriggersAlongSegment(CVector* pOldPos, CVector* pNewPos, CExoArrayList<CGameObjectId>* pExited, CExoArrayList<CGameObjectId>* pEntered);
};

class CServerExoAppInternal {
public:
    CNWSArea* GetArea();
    CGameObject* GetGameObject(const CGameObjectId& oidObject);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0xA0];
    CServerExoAppInternal* m_pServer;
    CServerExoAppInternal* GetServer() { return m_pServer; }
};

extern CClientExoApp* g_pClientExoApp;

class CNWSCreature {
public:
    uint8_t m_pad00[0x08];
    CGameObjectId m_oidSelf;
    uint8_t m_pad0C[0x550 - 0x0C];
    CExoArrayList<CGameObjectId>* m_pCurrentTriggers;

    int32_t UpdateTriggerOverlap(CVector vOldPos, CVector vNewPos, int32_t bSkipLineCheck);
};

int32_t CNWSCreature::UpdateTriggerOverlap(CVector vOldPos, CVector vNewPos, int32_t bSkipLineCheck) {
    int32_t bResult = 0;
    CNWSArea* pArea = g_pClientExoApp->GetServer()->GetArea();
    if (pArea) {
        CExoArrayList<CGameObjectId> aEntered;
        CExoArrayList<CGameObjectId> aExited;
        CExoArrayList<CGameObjectId>* pCur = m_pCurrentTriggers;
        aExited = *pCur;

        bResult = 1;
        int32_t bMoved = 0;
        bMoved = pArea->CheckTriggersAtPoint(&vNewPos, &aExited, &aEntered);
        if ((!bSkipLineCheck && pArea->CheckTriggersAlongSegment(&vOldPos, &vNewPos, &aExited, &aEntered)) || bMoved) {
            for (int32_t i = 0; i < aExited.m_nCount; i++) {
                if (g_pClientExoApp->GetServer()->GetGameObject(aExited[i])) {
                    CNWSTrigger* pTrigger = g_pClientExoApp->GetServer()->GetGameObject(aExited[i])->AsNWSTrigger();
                    if (!pTrigger->OnExit(m_oidSelf)) {
                        bResult = 0;
                    }
                }
            }
            for (int32_t i = 0; i < aEntered.m_nCount; i++) {
                CNWSTrigger* pTrigger = g_pClientExoApp->GetServer()->GetGameObject(aEntered[i])->AsNWSTrigger();
                if (!pTrigger->OnEnter(m_oidSelf)) {
                    bResult = 0;
                }
            }
            if (bResult) {
                CExoArrayList<CGameObjectId>* pTriggers = m_pCurrentTriggers;
                pTriggers->ApplyTriggerChanges(&aEntered, &aExited);
            }
        }
    }
    return bResult;
}
