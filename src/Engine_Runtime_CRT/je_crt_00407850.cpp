// Function: je_crt_00407850
// Address:  0x00407850 (836 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:52:22.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00407850
/*
 * Notes:
 * CAnimationSystem::~CAnimationSystem tears down the global animation subsystem (`.\canimationsystem.cpp`), destroying all shared animation resources, pooled animation instances, and internal tracking arrays.
 * 
 * Parameters & Key Offsets:
 * - `this` (CAnimationSystem*, vtable 0x6E24A8): `m_bIsUpdating` at +0x04, followed by four `CExoArrayList` members at +0x0C (`m_pData` +0x14), +0x18 (`m_pData` +0x20), +0x24 (`m_aActiveInstances`, `m_pData` +0x2C), and +0x30 (`m_pData` +0x38).
 * - Static globals: `s_nInstanceCount` (0x76AC5C), `s_aPools` (`CExoArrayList<CAnimationPool*>` at 0x76AC60), and `s_aResources` (`CExoArrayList<CAnimationResource*>` at 0x76AC6C).
 * - Each `CAnimationPool` stores `CExoArrayList<CAnimationInstance*> m_aInstances` at +0x08; each `CAnimationInstance` holds an active-flag byte at +0x1E (bit 1 = 0x2).
 * 
 * Algorithm & Side Effects:
 * 1. Loops while `s_aResources.m_nLength > 0`, deleting `s_aResources[0]` via virtual deleting destructor and removing index 0 via `DelIndex(0)` (asserting `../commoninclude\exobase.h` lines 0x7EE/0x7F5), then frees `s_aResources`.
 * 2. Iterates `s_aPools[i]` and each inner `m_aInstances[j]` (bounds-checked at line 0x72B): deletes non-null `CAnimationInstance` (inlined destructor decrements `s_nInstanceCount` and, if flag 0x2 is set, asserts `!m_bIsUpdating` at `.\canimationsystem.cpp` line 0xEE, clears bit 1, and removes `this` from `g_pAppManager->m_pAnimationSystem->m_aActiveInstances`), nulls the slot, and deletes the pool.
 * 3. Frees `s_aPools` and unwinds all four member `CExoArrayList` buffers across EH states 3..0.
 * 
 * Codegen: MSVC 7.1 `/O2 /EHsc` with `int i = nIndex;` hoisted before `Assert(0x7EE)` in `DelIndex` (allocating `i` in `esi`, `this` in `edi`, and lazy-pushing `ebx` for the pool loop).
 */

typedef unsigned char uint8_t;

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int m_nLength;
    int m_nAllocated;
    T* m_pData;

    ~CExoArrayList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }

    void DelIndex(int nIndex) {
        int i = nIndex;
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pExoDebug->Assert(0x7ee, "../commoninclude\\exobase.h", 0);
        }
        m_nLength--;
        for (; i < m_nLength; ++i) {
            m_pData[i] = m_pData[i + 1];
        }
        if (m_nLength < 0) {
            g_pExoBase->m_pExoDebug->Assert(0x7f5, "../commoninclude\\exobase.h", 0);
        }
    }

    void Clear() {
        if (m_pData != 0) {
            delete[] m_pData;
            m_pData = 0;
            m_nAllocated = 0;
        }
        m_nLength = 0;
    }

    void Remove(const T& elem);
};

class CAnimationResource {
public:
    virtual ~CAnimationResource();
};

class CAnimationInstance;
class CAnimationPool;
class CAnimationSystem;

class CAppManager {
public:
    int m_nPad0[15080];
    CAnimationSystem* m_pAnimationSystem;
};

extern CAppManager* g_pAppManager;

class CAnimationInstance {
public:
    uint8_t m_nPad0[0x1e];
    uint8_t m_nFlags;

    ~CAnimationInstance();
};

class CAnimationPool {
public:
    int m_nPad0[2];
    CExoArrayList<CAnimationInstance*> m_aInstances;
};

class CAnimationSystem {
public:
    int m_bIsUpdating;
    int m_nPad08;
    CExoArrayList<void*> m_aList0;
    CExoArrayList<void*> m_aList1;
    CExoArrayList<CAnimationInstance*> m_aActiveInstances;
    CExoArrayList<void*> m_aList3;

    static int s_nInstanceCount;
    static CExoArrayList<CAnimationPool*> s_aPools;
    static CExoArrayList<CAnimationResource*> s_aResources;

    virtual ~CAnimationSystem();


};

inline CAnimationInstance::~CAnimationInstance() {
    CAnimationSystem::s_nInstanceCount--;
    if (m_nFlags & 0x2) {
        CAnimationSystem* pSys = g_pAppManager->m_pAnimationSystem;
        if (pSys->m_bIsUpdating != 0) {
            g_pExoBase->m_pExoDebug->Assert(0xee, ".\\canimationsystem.cpp", 0);
        }
        m_nFlags &= ~0x2;
        pSys->m_aActiveInstances.Remove(this);
    }
}

CAnimationSystem::~CAnimationSystem() {
    while (s_aResources.m_nLength > 0) {
        delete s_aResources[0];
        s_aResources.DelIndex(0);
    }
    s_aResources.Clear();

    for (int i = 0; i < s_aPools.m_nLength; ++i) {
        int nCount = s_aPools[i]->m_aInstances.m_nLength;
        for (int j = 0; j < nCount; ++j) {
            delete s_aPools[i]->m_aInstances[j];
            s_aPools[i]->m_aInstances[j] = 0;
        }
        delete s_aPools[i];
    }
    s_aPools.Clear();
}
