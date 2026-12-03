// Function: je_crt_0051b4e0
// Address:  0x0051b4e0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:51.299Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b4e0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall linear search method (VA 0x0051B4E0, 87 bytes, ret 0x4) on EntryList. Struct offsets: EntryList::m_nCount at +0x0C (int32_t), EntryList::m_pEntries at +0x14 (ListEntry**), ListEntry::m_nKey at +0x08 (uint32_t), and AssertSystem::logger at +0x08. ABI/codegen: MSVC 2003 /O2 caches m_nCount in EBX before the loop, allocates EBP for found and ESI for index i, keeping ECX=this in EDI and leaving the 4-byte stack argument at [ESP+0x14] reloaded per iteration. Inlining GetAt(i) emits the signed bounds check (i < 0 || i >= m_nCount) invoking g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0) via je_res_006531f0. Edge cases: returns 0 when m_nCount <= 0; continues iterating after a match without early break, returning 1 if any entry matches.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct ListEntry {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nKey;
};

struct EntryList {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    int32_t m_nCount;
    uint32_t m_nField10;
    ListEntry **m_pEntries;

    ListEntry *GetAt(int32_t index) {
        if (index < 0 || index >= m_nCount) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pEntries[index];
    }

    int32_t sub_0051b4e0(uint32_t key);
};

int32_t EntryList::sub_0051b4e0(uint32_t key) {
    int32_t count = m_nCount;
    int32_t found = 0;
    for (int32_t i = 0; i < count; ++i) {
        if (GetAt(i)->m_nKey == key) {
            found = 1;
        }
    }
    return found;
}
