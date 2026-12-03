// Function: je_ui_0046def0
// Address:  0x0046def0 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:48.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046def0
/*
 * Notes:
 * Purpose: Deserializes a count-prefixed array of fixed-size 48-byte (0x30) UI menu records from a contiguous binary buffer into a heap-allocated array owned by this container, returning 1 (success).
 * 
 * Struct Layout & Offsets:
 * - this+0x00 (MenuItem* m_pItems): Pointer to the allocated array of 0x30-byte MenuItem entries. Assigned only when m_nCount > 0.
 * - this+0x04 (int32_t m_nCount): Signed 32-bit element count read from [pData+0x00].
 * - Input buffer (const uint8_t* pData): 4-byte little-endian signed count followed at pData+0x04 by m_nCount * 0x30 raw bytes copied directly over the allocated elements.
 * 
 * ABI & Codegen Rationale:
 * - Uses __thiscall (ecx = this, one stack argument pData, callee cleanup ret 0x4) with a 32-bit integer return (mov eax, 1).
 * - MenuItem has an out-of-line default constructor and a trivial destructor. Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /EHsc), new MenuItem[m_nCount] allocates count * 0x30 bytes via operator new[] with no array cookie, installs an SEH frame (fs:0x0, state 0) to call operator delete[] if construction throws, and invokes the 4-argument vector constructor iterator (je_ai_004010d0). Because intrinsic memcpy cannot throw, MSVC elides the EH state reset to -1 before the epilogue.
 * - After storing m_pItems, MSVC reloads this->m_nCount from [ebx+0x4] and expands /Oi memcpy into rep movsd plus the standard and ecx, 3 / rep movsb tail.
 * 
 * Edge Cases & Modding Notes:
 * - When m_nCount <= 0, no allocation or copy happens and any prior m_pItems pointer is neither freed nor cleared, so callers must initialize or clean up beforehand.
 * - There is no null check after new[] before memcpy; OOM causes a null-pointer write.
 * - Because memcpy overwrites constructed 0x30-byte elements bitwise, any mod extending MenuItem must keep the binary format synchronized and avoid non-trivial owning fields.
 */

#include "je_common.h"
#include <string.h>

struct MenuItem {
    MenuItem();
    uint8_t m_raw[0x30];
};

struct MenuArray {
    MenuItem* m_pItems;
    int32_t m_nCount;

    int32_t sub_0046def0(const uint8_t* pData);
};

int32_t MenuArray::sub_0046def0(const uint8_t* pData) {
    m_nCount = *(const int32_t*)pData;
    pData += 4;
    if (m_nCount > 0) {
        m_pItems = new MenuItem[m_nCount];
        memcpy(m_pItems, pData, m_nCount * sizeof(MenuItem));
    }
    return 1;
}
