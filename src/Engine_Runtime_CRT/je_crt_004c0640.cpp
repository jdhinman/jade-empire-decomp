// Function: je_crt_004c0640
// Address:  0x004c0640 (271 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:59:51.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c0640
/*
 * Notes:
 * CGameActor::UpdateAreaTriggers queries area triggers at a world position and updates the actor's tracked trigger list if the active set has changed.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `CGameActor*`):
 *   - `+0x550`: `CTriggerTracker* m_pTriggerTracker`, whose `+0x00` holds `int32_t m_nCount`.
 * - `vPos` (`Vector3`, `[esp+0x30..0x38]`): 12-byte world position passed by value.
 * - `idArea` (`uint32_t`, `[esp+0x3c]`): area object ID (`0xffffffff` means no area).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs a local `CExoArrayList<uint32_t> aTriggers` (EH state 0).
 * 2. If `idArea != 0xffffffff`, resolves the object via `g_pEngineApp->GetObjectMgr()->GetGameObject(idArea, &pObj)` (`0x4610b0`) and fetches `CGameArea*` via vtable `+0x2c`; otherwise `pArea = 0`.
 * 3. Checks `bHasItems = (GetTracker()->m_nCount > 0)` and, if `pArea != 0`, queries `bFound = pArea->QueryTriggers(vPos, &aTriggers, 1)` (`0x410a70`).
 * 4. If `bHasItems || bFound`, compares `aTriggers` via `CompareList(&aTriggers, 0)` (`0x4fc340`); when it returns `1`, passes a by-value copy of `aTriggers` (`0x4bf5d0`) to `SetTriggerList` (`0x4bf6e0`) and sets `nRet = 1`.
 * 5. Destroys `aTriggers` (`delete[]` if non-null) and returns `nRet`.
 * 
 * Codegen: Using inline `GetTracker()` and declaring `nRet = 0` right before `nCount` causes MSVC 7.1 to assign `ebx` to `bHasItems` (`setg bl`), `edi` to `nRet`, and `esi` to `this` with `stack_delta = 0`.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct Vector3 {
    float x, y, z;
};

struct CExoArrayListUInt32 {
    int32_t m_nCount;
    int32_t m_nAllocated;
    uint32_t* m_pData;

    CExoArrayListUInt32() : m_nCount(0), m_nAllocated(0), m_pData(0) {}
    CExoArrayListUInt32(const CExoArrayListUInt32& rhs);
    ~CExoArrayListUInt32() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CGameArea {
    int32_t QueryTriggers(Vector3 vPos, CExoArrayListUInt32* pOutList, int32_t bFlag);
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10();
    virtual CGameArea* GetArea();
};

struct CObjectManager {
    void GetGameObject(const uint32_t& id, CGameObject** ppObj);
};

struct CEngineApp {
    char m_pad0[0xa0];
    CObjectManager* m_pObjectMgr;

    CObjectManager* GetObjectMgr() { return m_pObjectMgr; }
};

extern CEngineApp* g_pEngineApp;

struct CTriggerTracker {
    int32_t m_nCount;

    int32_t CompareList(CExoArrayListUInt32* pList, int32_t nFlag);
    void SetTriggerList(CExoArrayListUInt32 aList);
};

struct CGameActor {
    char m_pad0[0x550];
    CTriggerTracker* m_pTriggerTracker;

    CTriggerTracker* GetTracker() { return m_pTriggerTracker; }
    int32_t UpdateAreaTriggers(Vector3 vPos, uint32_t idArea);
};

int32_t CGameActor::UpdateAreaTriggers(Vector3 vPos, uint32_t idArea) {
    CExoArrayListUInt32 aTriggers;
    CGameArea* pArea;
    if (idArea != 0xffffffff) {
        CGameObject* pObj;
        g_pEngineApp->GetObjectMgr()->GetGameObject(idArea, &pObj);
        pArea = pObj->GetArea();
    } else {
        pArea = 0;
    }
    int32_t nRet = 0;
    int32_t nCount = GetTracker()->m_nCount;
    int32_t bHasItems = (nCount > 0);
    int32_t bFound;
    if (pArea != 0) {
        bFound = pArea->QueryTriggers(vPos, &aTriggers, 1);
    } else {
        bFound = 0;
    }
    if (bHasItems != 0 || bFound != 0) {
        if (GetTracker()->CompareList(&aTriggers, 0) == 1) {
            GetTracker()->SetTriggerList(aTriggers);
            nRet = 1;
        }
    }
    return nRet;
}
