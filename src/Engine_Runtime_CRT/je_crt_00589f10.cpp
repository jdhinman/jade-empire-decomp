// Function: je_crt_00589f10
// Address:  0x00589f10 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:15:30.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589f10
/*
 * Notes:
 * CTrackedRecordManager::ClearRecords (0x00589f10, 116 B) in Engine_Runtime_CRT.cpp destroys and frees every non-NULL heap-allocated CTrackedRecordItem* stored in the embedded CExoArrayList at +0x1a58 and resets the active record count to 0.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> EBX): CTrackedRecordManager* instance.
 * - +0x1a58 (CTrackedRecordList m_aRecords): CExoArrayList<CTrackedRecordItem*> (+0x1a58 int m_nNum, +0x1a5c int m_nArraySize, +0x1a60 CTrackedRecordItem** m_pElements).
 * - CTrackedRecordItem::~CTrackedRecordItem (0x00589c90) + operator delete (0x006b2306).
 * 
 * Algorithm & Side Effects:
 * - Caches nCount = m_aRecords.m_nNum in EBP and loops i = 0 .. nCount - 1 in ESI.
 * - Indexes m_aRecords[i] through bounds-checked CExoArrayList::operator[] (asserting via 0x006531f0 at ../commoninclude\exobase.h:0x72b on out-of-range access).
 * - For each non-NULL element pointer, invokes ~CTrackedRecordItem (0x00589c90) followed by operator delete (0x006b2306).
 * - Resets m_aRecords.m_nNum = 0 while keeping the allocated backing pointer array intact for future reuse.
 * 
 * Compiler Codegen & Modding Notes:
 * - Caching nCount before the loop reproduces MSVC 7.1's exact dual-epilogue layout (empty-list path stores ESI=0 without saving EDI; loop path shrink-wraps push/pop edi and stores literal 0) across all 42 instructions on first attempt.
 * - Modders debugging tracked record cleanup or UI list resets can hook this method to log destroyed items or verify memory release.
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

class CTrackedRecordItem {
public:
    ~CTrackedRecordItem();
};

class CTrackedRecordList {
public:
    int m_nNum;
    int m_nArraySize;
    CTrackedRecordItem** m_pElements;

    CTrackedRecordItem*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CTrackedRecordManager {
public:
    unsigned char m_pad00[0x1a58];
    CTrackedRecordList m_aRecords;

    void ClearRecords();
};

void CTrackedRecordManager::ClearRecords() {
    int nCount = m_aRecords.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        CTrackedRecordItem* pItem = m_aRecords[i];
        if (pItem != 0) {
            delete pItem;
        }
    }
    m_aRecords.m_nNum = 0;
}
