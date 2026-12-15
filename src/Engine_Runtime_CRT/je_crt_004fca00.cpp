// Function: je_crt_004fca00
// Address:  0x004fca00 (236 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:43:41.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fca00
/*
 * Notes:
 * CEffectGroupController::UpdateAffectedObjects (VA 0x004fca00, 236 B, Engine_Runtime_CRT.cpp) snapshots the controller's tracked object ID list and refreshes each referenced game object whose group reference count has dropped to zero or below.
 * 
 * Parameters & Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args): controller with a 4-byte `CObjectId` (`m_GroupId`) at `+0x18` and a 12-byte `CExoArrayList<uint32_t>` (`m_aObjectIds`: `m_nCount` `+0x00`, `m_nAllocated` `+0x04`, `m_pElements` `+0x08`) at `+0x28`.
 * - `g_pServerExoApp` (`0x76c924`) holds `CGameObjectArray*` at `+0xa0`; `g_pExoDebug` (`0x76c588`) holds `CExoDebugInternal*` at `+0x08`.
 * - `CGameObject` holds `CEffectTracker*` at `+0x550` and virtual `SetActive(bool)` at vtable slot 85 (`+0x154`).
 * 
 * Algorithm & Side Effects:
 * 1. Copy-constructs local `aObjectIds` from `m_aObjectIds` under a C++ SEH frame (`fs:[0]`) so `~CExoArrayListObjectId` frees `m_pElements` via `delete[]` on exit/unwind.
 * 2. Loops `i` from `0` to `nCount - 1`, asserting bounds (`exobase.h` line `0x72b`) and resolving each ID via `GetGameObject`.
 * 3. For non-null objects, passes `m_GroupId` by value (self-assignment-guarded copy ctor) to `GetReferenceCount`; if `<= 0`, calls `ClearEffectState(0)` and `SetActive(true)`.
 * 
 * Codegen:
 * Defining the non-inlined `CExoArrayListObjectId` copy constructor in the same TU matches the header-defined `exobase.h` template and lets MSVC 7.1 `/O2` load `m_nCount` directly into `ebp` (`mov ebp, [esp+0x18]; cmp ebp, edi`).
 */

struct CExoDebugInternal {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoDebug {
    char m_pad00[8];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

struct CObjectId {
    unsigned int m_nId;

    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

struct CExoArrayListObjectId {
    int m_nCount;
    int m_nAllocated;
    unsigned int* m_pElements;

    __declspec(noinline) CExoArrayListObjectId(const CExoArrayListObjectId& other)
        : m_nCount(0), m_nAllocated(0), m_pElements(0) {
        if (other.m_nCount > 0) {
            m_pElements = new unsigned int[other.m_nCount];
            m_nCount = other.m_nCount;
            m_nAllocated = other.m_nCount;
        }
    }

    ~CExoArrayListObjectId() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

struct CEffectTracker {
    int GetReferenceCount(CObjectId id);
};

struct CGameObject {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void SetActive(bool bActive);

    char m_pad04[0x54c];
    CEffectTracker* m_pEffectTracker;

    void ClearEffectState(int nState);
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const unsigned int& nObjectId);
};

struct CServerExoApp {
    char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CServerExoApp* g_pServerExoApp;

struct CEffectGroupController {
    char m_pad00[0x18];
    CObjectId m_GroupId;
    char m_pad1c[0x0c];
    CExoArrayListObjectId m_aObjectIds;

    void UpdateAffectedObjects();
};

void CEffectGroupController::UpdateAffectedObjects() {
    CExoArrayListObjectId aObjectIds(m_aObjectIds);
    int nCount = aObjectIds.m_nCount;
    unsigned int* pElements = aObjectIds.m_pElements;
    for (int i = 0; i < nCount; ++i) {
        if (i < 0 || i >= nCount) {
            g_pExoDebug->m_pInternal->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        CGameObject* pObject = g_pServerExoApp->GetObjectArray()->GetGameObject(pElements[i]);
        if (pObject != 0) {
            if (pObject->m_pEffectTracker->GetReferenceCount(m_GroupId) <= 0) {
                pObject->ClearEffectState(0);
                pObject->SetActive(true);
            }
        }
    }
}
