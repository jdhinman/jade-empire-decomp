// Function: je_crt_004bd400
// Address:  0x004bd400 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:20.235Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bd400
/*
 * Notes:
 * RuntimeManager::sub_004bd400 (thiscall, 1 stack arg, ret 0x4) looks up an indexed ItemEntry* in an embedded bounds-checked pointer array at offset +0x464 and returns its 32-bit identifier (offset +0x0 of the entry) if valid, or -1 otherwise.
 * 
 * Struct layout:
 * - RuntimeManager+0x464 (int32_t m_nCount): current element count of the embedded array.
 * - RuntimeManager+0x468 (int32_t m_nCapacity): allocated capacity of the embedded array.
 * - RuntimeManager+0x46C (ItemEntry **m_pData): pointer to the array of entry pointers.
 * - ItemEntry+0x00 (int32_t m_nValue): stored signed/bit-flagged 32-bit value; bit 31 (sign bit) set indicates an invalid or unassigned entry.
 * - AssertSystem+0x08 (AssertLogger *m_pLogger): assertion reporter invoked via Report(0x72b, file, 0) on out-of-range array access (je_res_006531f0).
 * 
 * ABI and codegen notes:
 * - Compiled under MSVC .NET 2003 (/O2 /Ob2 /Oy), CheckedArray<ItemEntry *>::operator[] is force-inlined twice. Because operator[] operates on the embedded sub-object at +0x464, the compiler preserves the redundant upper-bound comparison (cmp esi, [edi+0x464]; jl) immediately after the outer (index < GetCount()) guard while eliminating any intermediate lea of this+0x464.
 * - Checking (~(int32_t)((uint32_t)m_nValue >> 31) & 1) reproduces the exact shr eax, 0x1f / not eax / test al, 0x1 / je sequence and causes the second assertion path to allocate ecx instead of eax when loading g_pAssertSystem.
 * 
 * Edge cases:
 * - If index >= m_nCount, the function immediately returns -1 without invoking the assertion handler.
 * - If index < 0, the outer signed check (index < m_nCount) passes whenever m_nCount > 0, triggering the assertion logger inside operator[] before dereferencing m_pData[index] (a notable engine quirk if negative indices are passed by scripts or mods).
 * - If the dereferenced entry has bit 31 set (negative int32_t), the function returns -1; otherwise it re-indexes the array (re-checking bounds) and returns m_nValue.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int line, const char *file, int flags);
};

struct AssertSystem {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    AssertLogger *m_pLogger;
};

extern AssertSystem *g_pAssertSystem;
static const char g_szSourceFile[] = "Engine_Runtime_CRT.cpp";

struct ItemEntry {
    int32_t m_nValue;
};

template <typename T>
struct CheckedArray {
    int32_t m_nCount;
    int32_t m_nCapacity;
    T *m_pData;

    int32_t GetCount() const { return m_nCount; }

    __forceinline T &operator[](int32_t index) {
        if (index < 0 || index >= m_nCount) {
            g_pAssertSystem->m_pLogger->Report(0x72b, g_szSourceFile, 0);
        }
        return m_pData[index];
    }
};

struct RuntimeManager {
    uint8_t m_aPad00[0x464];
    CheckedArray<ItemEntry *> m_aItems;

    int32_t sub_004bd400(int32_t index);
};

int32_t RuntimeManager::sub_004bd400(int32_t index) {
    if (index < m_aItems.GetCount()) {
        uint32_t signBit = (uint32_t)m_aItems[index]->m_nValue >> 31;
        if (~(int32_t)signBit & 1) {
            return m_aItems[index]->m_nValue;
        }
    }
    return -1;
}
