// Function: je_crt_00511780
// Address:  0x00511780 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:49:19.206Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511780
/*
 * Notes:
 * ### Overview
 * `sub_00511780` (`CItemList::RemoveMatching`) removes entries from a dynamic list of `0x30`-byte items whose 12-byte string field at item offset `+0x24` matches the normalized `sFilter` argument (passed by value, `ret 0xC`).
 * 
 * ### Behavior
 * 1. **Early Exit:** If `this->m_n18 == 0`, or `sFilter.m_sString == NULL`, or `sFilter.m_sString[0] == '\0'`, destroys `sFilter` (`sub_005a1a50`) and returns immediately.
 * 2. **Normalization:** Sets `this->m_n1C = 1` (dirty/modified flag) and normalizes `sFilter` via `sub_00654690` + `operator=` (`sub_00653700`), destroying the temporary return value.
 * 3. **Reverse Scan:** Iterates backward from `i = m_nCount` down while `i > m_n20`, decrementing `i` before each bounds check (`i < 0 || i >= m_nCount` logs error `0x72b` via `g_pApp->m_p08->Log`). For each item whose `m_sName` matches `sFilter` (`sub_00653860`), calls `this->Remove(i, 0, 0)` (`sub_005115d0`).
 * 
 * ### Modding Notes
 * - Entries with indices `< m_n20` are protected from removal by the `while (i > m_n20)` lower bound, preserving pinned/header entries at the front of the list.
 */

#include "je_common.h"

struct CLogger {
    void Log(int32_t nCode, const char* sFile, const char* sMsg);
};

struct CAppManager {
    uint8_t m_pad00[0x08];
    CLogger* m_p08;
};

extern CAppManager* g_pApp;

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    ~CString0C();
    CString0C ToLower() const;
    CString0C& operator=(const CString0C& rhs);
    int32_t Equals(const CString0C& rhs) const;
};

struct CItem30 {
    uint8_t m_pad00[0x24];
    CString0C m_sName;
};

class CItemList {
public:
    int32_t m_nCount;
    int32_t m_nAlloc;
    CItem30* m_pItems;
    uint8_t m_pad0C[0x0c];
    int32_t m_n18;
    int32_t m_n1C;
    int32_t m_n20;

    CItem30& GetAt(int32_t nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pApp->m_p08->Log(0x72b, "file.cpp", 0);
        }
        return m_pItems[nIdx];
    }

    void Remove(int32_t nIdx, int32_t a2, int32_t a3);
    void RemoveMatching(CString0C sFilter);
};

void CItemList::RemoveMatching(CString0C sFilter) {
    if (m_n18 == 0 || !sFilter.m_sString || sFilter.m_sString[0] == '\0') {
        return;
    }
    m_n1C = 1;
    sFilter = sFilter.ToLower();
    int32_t i = m_nCount;
    while (i > m_n20) {
        --i;
        if (GetAt(i).m_sName.Equals(sFilter)) {
            Remove(i, 0, 0);
        }
    }
}
