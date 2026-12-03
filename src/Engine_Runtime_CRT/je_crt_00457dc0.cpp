// Function: je_crt_00457dc0
// Address:  0x00457dc0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:55.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457dc0
/*
 * Notes:
 * Purpose: Iterates through all active pointer entries in a dynamic pointer array, frees each element via the CRT __cdecl deallocator (je_crt_006b2306 / free), and resets the active element count to 0 while preserving the backing buffer pointer.
 * 
 * Struct Offsets:
 * - this+0x10 (int32_t m_nCount): Signed active element count, cached into EBX before the loop and cleared to 0 after completion.
 * - this+0x14 (int32_t m_nAlloc): Capacity field separating m_nCount and m_pData.
 * - this+0x18 (void** m_pData): Backing array of 4-byte pointers indexed as [ecx + esi*4].
 * - Global ptr+0x8 (CDebugLog* m_pLog): Debug/logging object loaded from global pointer ds:<addr> at offset +0x8.
 * 
 * ABI & Codegen Rationale:
 * - Non-static member function using __thiscall (this in ECX, 0 stack args, plain ret).
 * - Caching m_nCount in a local variable before the for-loop explains why EBX holds the upper bound while the inlined operator[] still re-loads [edi+0x10] for its bounds check (idx < 0 || idx >= m_nCount), calling __thiscall je_res_006531f0(0x72b, filename, 0) on failure.
 * - Passing (*this)[i] to __cdecl free emits push edx / call / add esi, 1 / add esp, 4 under P4 (/G7) scheduling, along with the mov edi, edi loop-alignment NOP.
 * 
 * Edge Cases:
 * - When m_nCount <= 0 (test ebx, ebx; jle), the loop body is bypassed and m_nCount is still explicitly zeroed at exit; m_pData itself is not freed.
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
extern "C" void __cdecl je_crt_006b2306(void *ptr);

struct PtrArray {
    uint32_t pad00[4];
    int32_t m_nCount;
    uint32_t pad14;
    void **m_pData;

    void *GetAt(int32_t idx) {
        if (idx < 0 || idx >= m_nCount) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pData[idx];
    }

    void sub_00457dc0();
};

void PtrArray::sub_00457dc0() {
    int32_t count = m_nCount;
    for (int32_t i = 0; i < count; ++i) {
        je_crt_006b2306(GetAt(i));
    }
    m_nCount = 0;
}
