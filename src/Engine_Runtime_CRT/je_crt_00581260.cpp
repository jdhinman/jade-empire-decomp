// Function: je_crt_00581260
// Address:  0x00581260 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:22:28.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00581260
/*
 * Notes:
 * Destroys and frees all heap-allocated CStoreItemEntry pointers owned by an Aurora pointer array and resets its logical count to zero (CExoArrayListStoreItem::DeleteAllEntries, __thiscall, no arguments). Iterates from the back of the list while m_nNum (+0x0) > 0: on each step it fetches the tail pointer via the bounds-checked inline operator[](m_nNum - 1) (which asserts at line 0x72b of ../commoninclude\exobase.h if out of range), removes that tail slot with DelIndex(m_nNum - 1), and if the pointer is non-null invokes ~CStoreItemEntry() followed by operator delete. After the loop terminates, m_nNum is explicitly zeroed while keeping the backing pointer buffer m_pElement (+0x8) intact. Edge cases: safely handles an already-empty list (skipping the loop and zeroing m_nNum) as well as null entry pointers stored inside the array. Compiler notes: MSVC 7.1 keeps the loop counter check at the bottom of the do-while form, preserves this in esi and the popped pointer in edi across DelIndex, and emits an explicit non-virtual destructor call followed by scalar delete.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CStoreItemEntry {
public:
    ~CStoreItemEntry();
};

class CExoArrayListStoreItem {
public:
    int m_nNum;
    int m_nArraySize;
    CStoreItemEntry** m_pElement;

    CStoreItemEntry* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void DelIndex(int nIndex);
    void DeleteAllEntries();
};

void CExoArrayListStoreItem::DeleteAllEntries() {
    while (m_nNum > 0) {
        CStoreItemEntry* pEntry = (*this)[m_nNum - 1];
        DelIndex(m_nNum - 1);
        if (pEntry != 0) {
            delete pEntry;
        }
    }
    m_nNum = 0;
}
