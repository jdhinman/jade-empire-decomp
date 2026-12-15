// Function: je_res_00657910
// Address:  0x00657910 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:19:30.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657910
/*
 * Notes:
 * CExoResMan::CExoResMan (0x00657910, __thiscall, 0 stack args) is the default constructor for the Aurora/Odyssey engine resource manager in Resource_Scripting.cpp. It initializes its resource table containers, queries system physical RAM to size the resource cache budget, and sets the default data directory path.
 * 
 * Member Layout & Key Offsets:
 * - +0x00: m_nTotalPhysicalMemory (from MEMORYSTATUS.dwTotalPhys).
 * - +0x04 / +0x08: m_nTotalAvailableMemory and m_nFreeMemory (initialized to max(dwTotalPhys / 2, 16 MB)).
 * - +0x10..+0x57: six 12-byte CExoResArrayList containers (m_nNum +0x4, m_pElements +0x0, m_nArraySize +0x8), each with a non-trivial destructor.
 * - +0x58, +0x5C, +0x60: m_bSuspendServicing, m_nAsyncReadCount, m_nAsyncBytesRead (zeroed in constructor body).
 * - +0x64..+0x6F: CExoResTableList m_lstActiveResources (zeroed in +0x0/+0x4/+0x8 order, non-trivial destructor).
 * - +0x70..+0x7B: CExoString m_sDataPath (assigned "HD0:\\Data\\" via 0x006537B0).
 * - +0x7C: m_pAsyncLoader (zeroed).
 * 
 * Algorithm & Codegen:
 * Calls KERNEL32!GlobalMemoryStatus into a 0x20-byte stack MEMORYSTATUS struct (local frame 0x24 bytes including the EH this spill slot), clamps the cache budget to at least 0x1000000 bytes (16 MB), and assigns "HD0:\\Data\\". MSVC 7.1 (/O2 /EHsc) elides intermediate EH state writes across the non-throwing list zero-initializations, stepping directly from state 0 to 6 before m_sDataPath and 7 after.
 */

#include <windows.h>

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nLanguageId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* pszSource);
};

class CExoResArrayList {
public:
    void* m_pElements;
    uint32_t m_nNum;
    uint32_t m_nArraySize;

    CExoResArrayList() {
        m_nNum = 0;
        m_pElements = 0;
        m_nArraySize = 0;
    }
    ~CExoResArrayList();
};

class CExoResTableList {
public:
    void* m_pElements;
    uint32_t m_nNum;
    uint32_t m_nArraySize;

    CExoResTableList() {
        m_pElements = 0;
        m_nNum = 0;
        m_nArraySize = 0;
    }
    ~CExoResTableList();
};

class CExoResMan {
public:
    uint32_t m_nTotalPhysicalMemory;
    uint32_t m_nTotalAvailableMemory;
    uint32_t m_nFreeMemory;
    uint32_t m_nReserved0c;
    CExoResArrayList m_lstKeyTables;
    CExoResArrayList m_lstEncapsulatedTables;
    CExoResArrayList m_lstDirectoryTables;
    CExoResArrayList m_lstOverrideTables;
    CExoResArrayList m_lstPatchTables;
    CExoResArrayList m_lstFixedTables;
    uint32_t m_bSuspendServicing;
    uint32_t m_nAsyncReadCount;
    uint32_t m_nAsyncBytesRead;
    CExoResTableList m_lstActiveResources;
    CExoString m_sDataPath;
    uint32_t m_pAsyncLoader;

    CExoResMan();
};

CExoResMan::CExoResMan() {
    m_bSuspendServicing = 0;
    m_nAsyncBytesRead = 0;
    m_nAsyncReadCount = 0;

    MEMORYSTATUS memStatus;
    GlobalMemoryStatus(&memStatus);

    m_nTotalPhysicalMemory = memStatus.dwTotalPhys;
    if ((m_nTotalPhysicalMemory >> 1) > 0x1000000) {
        m_nTotalAvailableMemory = m_nTotalPhysicalMemory >> 1;
        m_nFreeMemory = m_nTotalPhysicalMemory >> 1;
    } else {
        m_nTotalAvailableMemory = 0x1000000;
        m_nFreeMemory = 0x1000000;
    }

    m_pAsyncLoader = 0;
    m_sDataPath = "HD0:\\Data\\";
}
