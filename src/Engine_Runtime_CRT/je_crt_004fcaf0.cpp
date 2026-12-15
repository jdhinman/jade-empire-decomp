// Function: je_crt_004fcaf0
// Address:  0x004fcaf0 (237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:54:20.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fcaf0
/*
 * Notes:
 * CObjectGroupController::UpdateObjects snapshots a group's object ID list and updates the active/state flags of each resolved game object based on the current global state.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `CObjectGroupController*`):
 *   - `+0x28`: `CExoArrayList<uint32_t> m_aObjectIds` (`+0x00 m_nCount`, `+0x04 m_nAllocated`, `+0x08 m_pData`).
 * - `g_pEngineApp->m_pObjectMgr` (`+0xa0`): object manager providing `GetStateObj()` (`0x424700`, state field at `+0x08`) and `GetGameObject(const uint32_t&)` (`0x4611b0`).
 * 
 * Algorithm & Side Effects:
 * 1. Evaluates `bFlag = CheckFlag(g_pEngineApp->GetObjectMgr()->GetStateObj()->m_nStateField)` (`0x4fbaf0`).
 * 2. Copy-constructs a local snapshot `CExoArrayList<uint32_t> ids(m_aObjectIds)` (`0x4bf5d0`) so virtual callbacks cannot invalidate iteration, with EH state 0 guarding `~CExoArrayList()`.
 * 3. Loops `i = 0 .. ids.m_nCount - 1`, indexing `ids[i]` (which bounds-checks `i < 0 || i >= m_nCount` against `exobase.h` line `0x72b`), resolves each `CGameObject*`, and if non-null invokes vtable `+0x140` (`OnStateChanged`) and `+0x154` (`SetActive(bFlag == 0)`).
 * 4. Destroys `ids`, freeing `m_pData` via `delete[]` if non-null.
 * 
 * Codegen: Defining the template copy constructor in the same TU lets MSVC 7.1 prove `&ids` does not escape, hoisting `ids.m_nCount` directly into `ebp` before `jle` and `ids.m_pData` into `ebx` inside the loop preheader.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CAssertLog {
    void AssertFail(int32_t nLine, const char* szFile, int32_t nFlag);
};

struct CAssertMgr {
    char m_pad0[8];
    CAssertLog* m_pLog;
};

extern CAssertMgr* g_pAssertMgr;

struct CExoArrayListUInt32 {
    int32_t m_nCount;
    int32_t m_nAllocated;
    uint32_t* m_pData;

    __declspec(noinline) CExoArrayListUInt32(const CExoArrayListUInt32& other) {
        m_nCount = other.m_nCount;
        m_nAllocated = other.m_nAllocated;
        m_pData = other.m_pData;
    }

    ~CExoArrayListUInt32() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }

    const uint32_t& operator[](int32_t nIdx) const {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pAssertMgr->m_pLog->AssertFail(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIdx];
    }
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void OnStateChanged();
    virtual void V81(); virtual void V82(); virtual void V83(); virtual void V84();
    virtual void SetActive(bool bActive);
};

struct CStateObj {
    char m_pad0[8];
    int32_t m_nStateField;
};

struct CObjectManager {
    CStateObj* GetStateObj();
    CGameObject* GetGameObject(const uint32_t& nObjectId);
};

struct CEngineApp {
    char m_pad0[0xa0];
    CObjectManager* m_pObjectMgr;
    CObjectManager* GetObjectMgr() { return m_pObjectMgr; }
};

extern CEngineApp* g_pEngineApp;

struct CObjectGroupController {
    char m_pad0[0x28];
    CExoArrayListUInt32 m_aObjectIds;

    int32_t CheckFlag(const int32_t& nStateField);
    void UpdateObjects();
};

void CObjectGroupController::UpdateObjects() {
    int32_t bFlag = CheckFlag(g_pEngineApp->GetObjectMgr()->GetStateObj()->m_nStateField);
    CExoArrayListUInt32 ids(m_aObjectIds);
    for (int32_t i = 0; i < ids.m_nCount; ++i) {
        CGameObject* pObj = g_pEngineApp->GetObjectMgr()->GetGameObject(ids[i]);
        if (pObj != 0) {
            pObj->OnStateChanged();
            pObj->SetActive(bFlag == 0);
        }
    }
}
