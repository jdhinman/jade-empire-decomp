// Function: je_ui_00436700
// Address:  0x00436700 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:43:06.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436700
/*
 * Notes:
 * Subsystem & Role:
 * `CStyleStorage::GetStyleEntry` is a `__thiscall` bounds-checked record accessor in the Jade Empire combat style storage container (`cstylestorage.h`, grouped under `UI_GUI_Menus.cpp`) that returns a pointer/reference to a 48-byte (`0x30`) style entry by index.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CStyleStorage`, storing the entry buffer pointer `m_pEntries` (`CStyleStorageEntry*` at `+0x00`) and signed element count `m_nNumEntries` (`int32_t` at `+0x04`).
 * - `nIndex` (`[esp+0x4]`): signed 32-bit zero-based style slot index.
 * - `CStyleStorageEntry`: 48-byte (`0x30`) record describing a stored martial/combat style entry.
 * - `g_pExoBase`: global `CExoBase*` singleton whose `m_pExoDebug` (`+0x08`) handles assertion logging.
 * 
 * Algorithm & Side Effects:
 * The accessor validates `nIndex >= 0 && nIndex < m_nNumEntries`. If out of range, it invokes `g_pExoBase->m_pExoDebug->Assert(593, "c:\\backup\\bioware\\jadepc\\warriors\\cstylestorage.h", 0)`. It then computes and returns `&m_pEntries[nIndex]` (`m_pEntries + nIndex * 48`) in `EAX`.
 * 
 * Edge Cases & Codegen:
 * If `nIndex` is out of range and execution continues past the assertion, the returned pointer will point outside `m_pEntries`. Under MSVC 7.1 `/O2`, the 48-byte stride compiles to `lea eax, [esi+esi*2]; shl eax, 4; add eax, DWORD PTR [edi]`, returning via `ret 4`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    uint8_t m_aHeader[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CStyleStorageEntry {
    uint8_t m_aData[0x30];
};

class CStyleStorage {
public:
    CStyleStorageEntry* m_pEntries;
    int32_t m_nNumEntries;

    CStyleStorageEntry* GetStyleEntry(int32_t nIndex);
};

CStyleStorageEntry* CStyleStorage::GetStyleEntry(int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nNumEntries) {
        g_pExoBase->m_pExoDebug->Assert(593, "c:\\backup\\bioware\\jadepc\\warriors\\cstylestorage.h", 0);
    }
    return &m_pEntries[nIndex];
}
