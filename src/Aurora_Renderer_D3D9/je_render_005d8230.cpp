// Function: je_render_005d8230
// Address:  0x005d8230 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:40:46.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8230
/*
 * Notes:
 * CompareMaterialSortOrder(const CAurMaterial* pLeft, const CAurMaterial* pRight) is a __cdecl three-way comparator in Jade Empire's Aurora D3D9 material subsystem (adjacent to .mat/.mab material loading routines and called from 0x005d8420).
 * 
 * Struct layout and parameters:
 * - pLeft ([esp+0x4]), pRight ([esp+0x8]): pointers to CAurMaterial objects.
 * - +0x120 (int m_nSortOrder): signed 32-bit material sort key, where -1 (0xffffffff) acts as an unassigned/sentinel value that sorts before all non-sentinel entries.
 * 
 * Algorithm and edge cases:
 * Loads nLeftKey = pLeft->m_nSortOrder and nRightKey = pRight->m_nSortOrder:
 * 1. If both keys equal -1 (nLeftKey == nRightKey && nLeftKey == -1), returns 0.
 * 2. If only nLeftKey == -1, returns -1 (sorts left before right).
 * 3. If only nRightKey == -1, returns 1 (sorts right before left).
 * 4. Otherwise returns nLeftKey - nRightKey for ascending numeric order.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) keeps nLeftKey in EAX and nRightKey in ECX. On the nLeftKey == -1 branch, EAX already holds 0xffffffff, so the compiler emits the 2-byte idiom or eax, eax before ret instead of reloading -1, and uses xor eax, eax (0), mov eax, 1 (+1), and sub eax, ecx for the remaining paths.
 */

#include "je_common.h"

struct CAurMaterial {
    uint8_t m_pad00[0x120];
    int m_nSortOrder; // +0x120
};

int __cdecl CompareMaterialSortOrder(const CAurMaterial* pLeft, const CAurMaterial* pRight) {
    int nLeftKey = pLeft->m_nSortOrder;
    int nRightKey = pRight->m_nSortOrder;
    if (nLeftKey == nRightKey && nLeftKey == -1) {
        return 0;
    }
    if (nLeftKey == -1) {
        return -1;
    }
    if (nRightKey == -1) {
        return 1;
    }
    return nLeftKey - nRightKey;
}
