// Function: je_crt_00456960
// Address:  0x00456960 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:11.556Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456960
/*
 * Notes:
 * Purpose: Resizes a dynamic array container (CArrayBase::sub_00456960, likely SetSize/Resize in Engine_Runtime_CRT.cpp) using __thiscall (this in ECX, 1 stack arg nSize, callee-cleaned ret 0x4).
 * 
 * Struct offsets:
 * - +0x00: int32_t m_nCount (element/size count, set to nSize on exit)
 * - +0x04: int32_t m_nAlloc (capacity, zeroed when freeing m_pData)
 * - +0x08: void* m_pData (heap allocation freed via __cdecl je_crt_006b2306 and zeroed when nSize == 0)
 * - g_pDebug->+0x08 (m_pLogger): __thiscall logger invoked via je_res_006531f0(0x75f, file, 0) when nSize < 0.
 * 
 * ABI & codegen rationale:
 * MSVC 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) reuses the flags from the initial test edi,edi across jge into jne when nSize >= 0, re-testing edi only after the debug log call. When nSize == 0 and m_pData == NULL, je tail-merges with the Alloc(nSize) (je_crt_00404f00) path at mov [esi],edi; pop edi; pop esi; ret 0x4. When m_pData != NULL, MSVC schedules m_nCount = nSize before pop edi and writes +0x8 then +0x4 to zero.
 * 
 * Edge cases:
 * - Negative nSize logs an error at line/code 0x75f (1887) and still proceeds to Alloc(nSize) and stores nSize into m_nCount.
 * - nSize == 0 with m_pData == NULL skips je_crt_006b2306 and leaves +0x04/+0x08 unmodified while setting m_nCount = 0.
 */

#include "je_common.h"

struct CLogger {
    void Log(int32_t line, const char* file, int32_t code);
};

struct CGlobalDebug {
    uint32_t unk0;
    uint32_t unk4;
    CLogger* m_pLogger;
};

extern CGlobalDebug* g_pDebug;
extern "C" void __cdecl je_crt_006b2306(void* ptr);

struct CArrayBase {
    int32_t m_nCount;
    int32_t m_nAlloc;
    void* m_pData;

    void Alloc(int32_t nSize);
    void sub_00456960(int32_t nSize);
};

void CArrayBase::sub_00456960(int32_t nSize) {
    if (nSize < 0) {
        g_pDebug->m_pLogger->Log(0x75f, "Engine_Runtime_CRT.cpp", 0);
    }
    if (nSize == 0) {
        if (m_pData != 0) {
            je_crt_006b2306(m_pData);
            m_pData = 0;
            m_nAlloc = 0;
        }
    } else {
        Alloc(nSize);
    }
    m_nCount = nSize;
}
