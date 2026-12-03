// Function: je_crt_004e1840
// Address:  0x004e1840 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:53.991Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1840
/*
 * Notes:
 * Purpose: sub_004e1840 (je_crt_004e1840 in Engine_Runtime_CRT.cpp, 80 bytes) looks up a 32-bit value for a 16-bit ID stored at this+0x0 by querying a sub-manager at table type 6 via je_res_00658500. Struct layout & offsets: TargetObj has uint16_t m_wId at +0x0. GlobalState (g_pGlobal) holds StructB* m_pB at +0x0; StructB embeds StructC at +0x4 (containing int m_nCount at +0x0 and ResTable* m_pTable at +0x8, i.e. +0xC from StructB). ResTable holds Inner* m_pInner at +0x30. LogMgr (g_pLogMgr) holds Logger* m_pLogger at +0x8. ABI & codegen rationale: This is a __thiscall member method (this in ECX, 0 stack arguments, plain ret). Taking &g_pGlobal->m_pB->m_c into StructC* pC reproduces the prologue mov esi,[eax]; add esi,0x4. Assigning Inner* pInner and widening uint32_t id = m_wId forces MSVC 2003 to load edx=[esi+0x8], ecx=[edx+0x30], movzx eax,WORD PTR [edi], and lea edx,[esp+0x8] in exact order, while ternary ?: emits branchless neg/sbb/and. Edge cases: if m_nCount <= 12, LogError (je_res_006531f0) is called with line 0x72b (1835), filename, and 0, without returning early; if Lookup returns 0, the uninitialized stack slot is masked out so 0 is returned.
 */

#include "je_common.h"

struct Logger {
    void LogError(int line, const char* file, int code);
};

struct LogMgr {
    int m_unk0;
    int m_unk4;
    Logger* m_pLogger;
};

struct Inner {
    int Lookup(uint32_t id, int type, uint32_t* outVal);
};

struct ResTable {
    uint8_t pad[0x30];
    Inner* m_pInner;
};

struct StructC {
    int m_nCount;
    int m_nUnk4;
    ResTable* m_pTable;
};

struct StructB {
    int m_nUnk0;
    StructC m_c;
};

struct GlobalState {
    StructB* m_pB;
};

extern GlobalState* g_pGlobal;
extern LogMgr* g_pLogMgr;

struct TargetObj {
    uint16_t m_wId;
    uint32_t sub_004e1840();
};

uint32_t TargetObj::sub_004e1840() {
    StructC* pC = &g_pGlobal->m_pB->m_c;
    if (pC->m_nCount <= 12) {
        g_pLogMgr->m_pLogger->LogError(0x72b, "Engine_Runtime_CRT.cpp", 0);
    }
    Inner* pInner = pC->m_pTable->m_pInner;
    uint32_t val;
    uint32_t id = m_wId;
    return pInner->Lookup(id, 6, &val) ? val : 0;
}
