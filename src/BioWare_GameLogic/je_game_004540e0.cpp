// Function: je_game_004540e0
// Address:  0x004540e0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:28:12.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004540e0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall loader method (VA 0x004540E0, 134 bytes, 1 stack arg, ret 0x4) returning an int32_t boolean status (1 on success, 0 on failure). It invokes virtual slot +0x0C on the passed DataProvider interface with argument 0xFF to obtain a backing data pointer. If that pointer is null, it reports an assertion at source line 0x61 (97) through the global assertion logger ([g_pAssertSystem+0x8]) and returns 0. Otherwise, it iterates a signed int32_t index from 0 while less than m_nCount (+0x18), calling __thiscall member helper je_crt_00454040(pData, m_pKeys[i]) using the key array at +0x28 and storing each returned pointer into m_pEntries[i] (+0x14). If any stored entry is null, it resets m_nCount (+0x18) to 0 and aborts returning 0 (leaving prior entries in m_pEntries[0..i-1] untouched); if m_nCount <= 0, the loop is skipped and 1 is returned. Codegen rationale: declaring int32_t bResult = 1 before the virtual call with a single return bResult causes MSVC .NET 2003 (/O2) to allocate bResult in ebp (hoisting mov ebp, 1 ahead of the vcall), shrink-wrap edi into the non-null branch, and tail-duplicate both failure epilogues as xor eax, eax; checking m_pEntries[i] == 0 directly reproduces the conservative reload of [esi+0x14] after the array store.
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

struct DataProvider {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void *GetData(uint32_t flags);
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];

struct ResourceTable {
    uint32_t m_pad00[5];
    void **m_pEntries;
    int32_t m_nCount;
    uint32_t m_pad1C[3];
    void **m_pKeys;

    void *LoadEntry(void *pData, void *pKey);
    int32_t sub_004540e0(DataProvider *pProvider);
};

int32_t ResourceTable::sub_004540e0(DataProvider *pProvider) {
    int32_t bResult = 1;
    void *pData = pProvider->GetData(0xff);
    if (pData != 0) {
        for (int32_t i = 0; i < m_nCount; ++i) {
            m_pEntries[i] = LoadEntry(pData, m_pKeys[i]);
            if (m_pEntries[i] == 0) {
                m_nCount = 0;
                bResult = 0;
                break;
            }
        }
    } else {
        g_pAssertSystem->logger->Report(0x61, g_szAssertFile, g_szAssertExpr);
        bResult = 0;
    }
    return bResult;
}
