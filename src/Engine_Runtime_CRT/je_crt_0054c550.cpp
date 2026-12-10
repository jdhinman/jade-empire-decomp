// Function: je_crt_0054c550
// Address:  0x0054c550 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:47:02.261Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c550
/*
 * Notes:
 * CManagedSubItemOwner::ClearItems (0x0054c550, 116 B) in Engine_Runtime_CRT.cpp destroys and frees every non-NULL heap-allocated CManagedSubItem* element stored in its embedded CExoArrayList at +0x2dc and resets the active element count to 0.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> EBX): CManagedSubItemOwner* instance.
 * - +0x2dc (CManagedSubItemList m_aItems): CExoArrayList<CManagedSubItem*> (+0x2dc int m_nNum, +0x2e0 int m_nArraySize, +0x2e4 CManagedSubItem** m_pElements).
 * - CManagedSubItem::~CManagedSubItem (0x0054bcb0) + operator delete (0x006b2306).
 * 
 * Algorithm & Side Effects:
 * - Caches nCount = m_aItems.m_nNum in EBP and iterates i = 0 .. nCount - 1 in ESI.
 * - On each iteration, indexes m_aItems[i] through the bounds-checked CExoArrayList::operator[] (which asserts at ../commoninclude\exobase.h:0x72b via 0x006531f0 if i < 0 || i >= m_nNum).
 * - If the retrieved element pointer is non-NULL, invokes its non-virtual destructor (0x0054bcb0) followed by operator delete (0x006b2306).
 * - Sets m_aItems.m_nNum = 0 upon completion without freeing the underlying pointer array buffer (retaining allocated capacity for reuse).
 * 
 * Compiler Codegen & Modding Notes:
 * - Caching nCount = m_aItems.m_nNum before the loop reproduces MSVC 7.1's exact dual-epilogue split: the empty-list path stores ESI (= 0) into [ebx+0x2dc] without pushing EDI, while the non-empty loop path shrink-wraps push edi/pop edi and writes literal 0 into [ebx+0x2dc] across all 42 instructions.
 * - Modders debugging GUI/sub-item cleanup leaks can hook this method to trace destroyed child items or detect dangling pointers left after m_nNum is zeroed.
 */

class CDebugAssertLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CDebugAssertLogger* m_pLogger;
};

extern CExoBaseGlobals* g_pExoBaseGlobals;

class CManagedSubItem {
public:
    ~CManagedSubItem();
};

class CManagedSubItemList {
public:
    int m_nNum;
    int m_nArraySize;
    CManagedSubItem** m_pElements;

    CManagedSubItem*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CManagedSubItemOwner {
public:
    unsigned char m_pad00[0x2dc];
    CManagedSubItemList m_aItems;

    void ClearItems();
};

void CManagedSubItemOwner::ClearItems() {
    int nCount = m_aItems.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        CManagedSubItem* pItem = m_aItems[i];
        if (pItem != 0) {
            delete pItem;
        }
    }
    m_aItems.m_nNum = 0;
}
