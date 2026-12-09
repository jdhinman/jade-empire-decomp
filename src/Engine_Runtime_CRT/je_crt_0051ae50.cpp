// Function: je_crt_0051ae50
// Address:  0x0051ae50 (564 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:43:19.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ae50
/*
 * Notes:
 * CWidgetGroupManager::AddWidgetFromDesc(CWidgetDesc* pDesc, int nParam) instantiates a GUI overlay/HUD widget corresponding to pDesc->m_nType, attaches it to the manager's rendering/UI context, and inserts it into the matching owner's CWidgetGroup (creating a new group if none exists for that owner ID).
 * 
 * Parameters and key structures:
 * - this (CWidgetGroupManager*): contains m_groups (CExoManagedArray<CWidgetGroup*> at +0x04: m_nNum +0x04, m_nAllocated +0x08, m_pData +0x0c) and m_pContext (void* at +0x10).
 * - pDesc (CWidgetDesc*): contains m_nType (int at +0x00, values 1..3) and m_pOwner (CWidgetOwner* at +0x18, holding 4-byte CGroupId m_groupId at +0x08).
 * - nParam (int): stored directly into pWidget->m_nParam (+0x08).
 * - CGroupId (4 bytes): value-type handle whose default constructor initializes m_nValue from g_nDefaultGroupId (0xffffffff) and whose copy constructor delegates to operator=, which performs an explicit self-assignment check (`if (this != &other) m_nValue = other.m_nValue;`).
 * - CWidgetGroup (0x18 bytes): vptr (+0x00), CGroupId m_groupId (+0x04, overridden in constructor body to g_nInvalidGroupId), int m_bActive (+0x08, initialized to 1), and CExoManagedArray<CWidgetBase*> m_widgets (+0x0c).
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if ContainsWidget(pDesc) is already non-zero.
 * 2. Switches on pDesc->m_nType: 1 allocates CWidgetType1 (0x40 B), 2 allocates CWidgetType2 (0x40 B), 3 allocates CWidgetType3 (0x38 B); any other value returns early. Returns if allocation fails.
 * 3. Calls pWidget->AttachContext(m_pContext) (vtable slot +0x0c) and sets pWidget->m_nParam = nParam.
 * 4. Copies pDesc->m_pOwner->m_groupId into targetGroupId and scans m_groups[0..nCount-1] (using bounds-checked operator[] asserting line 0x72b of ../commoninclude\exobase.h). For every group matching targetGroupId, calls group->AddWidget(targetGroupId, pWidget) and sets bFound = 1.
 * 5. If no matching group was found, heap-allocates a new CWidgetGroup (0x18 B), calls pGroup->AddWidget(pDesc->m_pOwner->m_groupId, pWidget), and appends pGroup to m_groups via m_groups.Add(pGroup).
 * 
 * Compiler codegen details (MSVC 7.1 /O2 /EHsc):
 * Giving CExoManagedArray(int nInitialSize = 0) a conditional Allocate(nInitialSize) makes the front-end reserve EH unwind state 3 ([ebp-0x1c]) for `new CWidgetGroup()` while the optimizer constant-folds Allocate(0) away, leaving only the post-merge `mov [esp+0x30], -1`. Defining header template CExoManagedArray<T>::Add as `__declspec(noinline)` in the same TU enables MSVC 7.1 mod/ref escape analysis so pGroup stays live in eax across AddWidget instead of spilling early.
 */

struct CExoAssertHandler {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBaseGlobals* g_pExoBase;
extern unsigned int g_nDefaultGroupId;
extern unsigned int g_nInvalidGroupId;

struct CGroupId {
    unsigned int m_nValue;

    CGroupId() {
        m_nValue = g_nDefaultGroupId;
    }

    CGroupId(const CGroupId& other) {
        *this = other;
    }

    CGroupId& operator=(const CGroupId& other) {
        if (this != &other) {
            m_nValue = other.m_nValue;
        }
        return *this;
    }

    bool operator==(const CGroupId& other) const {
        return m_nValue == other.m_nValue;
    }
};

template <typename T>
struct CExoManagedArray {
    int m_nNum;
    int m_nAllocated;
    T* m_pData;

    CExoManagedArray(int nInitialSize = 0) {
        m_nNum = 0;
        m_nAllocated = 0;
        m_pData = 0;
        if (nInitialSize > 0) {
            Allocate(nInitialSize);
        }
    }

    void Allocate(int nSize);

    __declspec(noinline) void Add(const T& item) {
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 4);
        }
        m_pData[m_nNum++] = item;
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pAssertHandler->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CWidgetOwner {
    unsigned char m_pad00[0x8];
    CGroupId m_groupId;
};

struct CWidgetDesc {
    int m_nType;
    unsigned char m_pad04[0x14];
    CWidgetOwner* m_pOwner;
};

struct CWidgetBase {
    int m_nField04;
    int m_nParam;

    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void AttachContext(void* pContext);
};

struct CWidgetType1 : public CWidgetBase {
    unsigned char m_pad0C[0x34]; // total 0x40
    CWidgetType1(CWidgetDesc* pDesc);
};

struct CWidgetType2 : public CWidgetBase {
    unsigned char m_pad0C[0x34]; // total 0x40
    CWidgetType2(CWidgetDesc* pDesc);
};

struct CWidgetType3 : public CWidgetBase {
    unsigned char m_pad0C[0x2c]; // total 0x38
    CWidgetType3(CWidgetDesc* pDesc);
};

struct CWidgetGroup {
    CGroupId m_groupId;
    int m_bActive;
    CExoManagedArray<CWidgetBase*> m_widgets;

    CWidgetGroup() {
        m_groupId.m_nValue = g_nInvalidGroupId;
        m_bActive = 1;
    }

    virtual ~CWidgetGroup();

    void AddWidget(CGroupId groupId, CWidgetBase* pWidget);
};

struct CWidgetGroupManager {
    unsigned char m_pad00[0x4];
    CExoManagedArray<CWidgetGroup*> m_groups;
    void* m_pContext;

    int ContainsWidget(CWidgetDesc* pDesc);
    void AddWidgetFromDesc(CWidgetDesc* pDesc, int nParam);
};

void CWidgetGroupManager::AddWidgetFromDesc(CWidgetDesc* pDesc, int nParam) {
    if (ContainsWidget(pDesc)) {
        return;
    }

    CWidgetBase* pWidget = 0;
    switch (pDesc->m_nType) {
        case 1:
            pWidget = new CWidgetType1(pDesc);
            break;
        case 2:
            pWidget = new CWidgetType2(pDesc);
            break;
        case 3:
            pWidget = new CWidgetType3(pDesc);
            break;
        default:
            return;
    }

    if (!pWidget) {
        return;
    }

    pWidget->AttachContext(m_pContext);
    pWidget->m_nParam = nParam;

    CGroupId targetGroupId(pDesc->m_pOwner->m_groupId);
    int nCount = m_groups.m_nNum;
    int bFound = 0;
    for (int i = 0; i < nCount; ++i) {
        if (m_groups[i]->m_groupId == targetGroupId) {
            m_groups[i]->AddWidget(targetGroupId, pWidget);
            bFound = 1;
        }
    }

    if (!bFound) {
        CWidgetGroup* pGroup = new CWidgetGroup();
        pGroup->AddWidget(pDesc->m_pOwner->m_groupId, pWidget);
        m_groups.Add(pGroup);
    }
}
