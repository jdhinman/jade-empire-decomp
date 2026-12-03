// Function: je_res_006555b0
// Address:  0x006555b0 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:30:57.042Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006555b0
/*
 * Notes:
 * ### Overview
 * `sub_006555b0` (`CResManager::GetStatus`) classifies a named resource/key-table entry (called from `sub_0040ac40`, `sub_0043fc10`, `sub_004a3a40`, `sub_00538ac0`, `sub_00569940`, and `sub_00569d50`) into one of four numeric status codes (`0`, `1`, `2`, `3`) or `-1` on an inconsistent state.
 * 
 * ### Return Codes
 * - `0`: Entry not found (`FindEntry`, `sub_00655510`, returned `NULL`).
 * - `3`: `pEntry->m_n00 != 0`.
 * - `2`: `pEntry->CheckFunc()` (`sub_006603b0`) returned non-zero.
 * - `1`: `pEntry->m_n04 != 0`.
 * - `-1`: Entry exists but matches none of the three states; formats an error string with `pName->CStr()` (`sub_00653fc0`) and logs error code `0xA0E` via `g_pApp->m_p08->Log` before returning `-1`.
 * 
 * ### Modding Notes
 * - The priority order is strictly `m_n00` (`3`) > `CheckFunc()` (`2`) > `m_n04` (`1`); if an entry exists with all three false, it triggers a diagnostic log (`0xA0E`).
 */

#include "je_common.h"

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    ~CString0C();
    const char* CStr() const;
};

extern "C" void FormatString(CString0C* pOut, const char* sFmt, const char* sArg);

struct CLogger {
    void Log(int32_t nCode, const char* sFile, const char* sMsg);
};

struct CAppManager {
    uint8_t m_pad00[0x08];
    CLogger* m_p08;
};

extern CAppManager* g_pApp;

struct CEntry {
    int32_t m_n00;
    int32_t m_n04;
    int32_t CheckFunc();
};

class CResManager {
public:
    CEntry* FindEntry(const CString0C* pName);
    int32_t GetStatus(const CString0C* pName);
};

int32_t CResManager::GetStatus(const CString0C* pName) {
    CEntry* pEntry = FindEntry(pName);
    if (!pEntry) {
        return 0;
    }
    if (pEntry->m_n00 != 0) {
        return 3;
    }
    if (pEntry->CheckFunc()) {
        return 2;
    }
    if (pEntry->m_n04 != 0) {
        return 1;
    }
    CString0C sMsg;
    FormatString(&sMsg, "Error %s", pName->CStr());
    CLogger* pLog = g_pApp->m_p08;
    pLog->Log(0xa0e, "file.cpp", sMsg.CStr());
    return -1;
}
