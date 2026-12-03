// Function: je_crt_0058b6d0
// Address:  0x0058b6d0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:15.228Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b6d0
/*
 * Notes:
 * Purpose: Keyed array/table lookup in Engine_Runtime_CRT.cpp that resolves a 32-bit key to an index via je_crt_0058b5c0 and returns the corresponding pointer entry or NULL when absent. Struct offsets on this (CLookupArray): +0x00 int32_t m_nCount (element count used for signed upper-bound check), +0x04 int32_t m_nCapacity (4-byte padding/capacity field), +0x08 void** m_pData (backing pointer array indexed as [edx+esi*4]). Assertion global CAssertMgr* holds CAssertSink* at +0x08, invoked via je_res_006531f0(__thiscall with args line=0x72b, file_str, 0). ABI & codegen: Non-static __thiscall member (ecx=this, 1 stack arg, ret 0x4). Initializing void* result = 0 before the FindIndex call causes MSVC .NET 2003 (/O2) to allocate result to callee-saved EBX (xor ebx, ebx before call) and split the return path into two epilogues (direct eax=m_pData[idx] vs je to mov eax, ebx). Edge cases: idx == -1 returns NULL safely; any other negative idx (< 0) or idx >= m_nCount triggers the runtime assertion before still indexing m_pData[idx].
 */

#include "je_common.h"

struct CAssertSink {
    void Report(int line, const char* file, int flags);
};

struct CAssertMgr {
    uint32_t unk0;
    uint32_t unk4;
    CAssertSink* m_pSink;
};

extern CAssertMgr* g_pAssertMgr;

class CLookupArray {
public:
    int32_t m_nCount;
    int32_t m_nCapacity;
    void** m_pData;

    int32_t FindIndex(uint32_t key);
    void* sub_0058b6d0(uint32_t key);
};

void* CLookupArray::sub_0058b6d0(uint32_t key) {
    void* result = 0;
    int32_t idx = FindIndex(key);
    if (idx != -1) {
        if (idx < 0 || idx >= m_nCount) {
            g_pAssertMgr->m_pSink->Report(0x72b, "assert", 0);
        }
        result = m_pData[idx];
    }
    return result;
}
