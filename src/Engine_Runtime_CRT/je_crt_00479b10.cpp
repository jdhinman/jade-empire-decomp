// Function: je_crt_00479b10
// Address:  0x00479b10 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:29:18.964Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479b10
/*
 * Notes:
 * Subsystem & Role: Core engine entity/node classification predicate (`CGameEntityHeader::IsInteractiveType`, in `Engine_Runtime_CRT.cpp`, called from multiple gameplay and runtime routines including `0x0048e9f0`, `0x0049d470`, `0x004c4eb0`, `0x004e0d90`, and `0x0050e1b0`). Tests whether the low 3-bit type code stored at offset `+0x0a` matches any of four externally defined 16-bit type constants.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `__thiscall`, 0 stack arguments):
 *   - `+0x0a`: `uint16_t m_nTypeFlags` — packed 16-bit flags/type word whose low 3 bits (`& 0x7`) encode a 0..7 type identifier retrieved via inline `GetType()`.
 * - External `.rdata` constants compared against `GetType()`:
 *   - `0x006f5608` (`1`), `0x006f5618` (`6`), `0x006f5614` (`5`), `0x006f561c` (`7`).
 * 
 * Algorithm & Return Value:
 * Extracts `m_nTypeFlags & 0x7` via inline `GetType()` and compares the 16-bit value sequentially against the four external constants. Returns `1` (`eax = 1`) on the first match, or `0` (`xor eax, eax`) if none match.
 * 
 * Edge Cases & Codegen:
 * Pure read-only predicate with no stack usage or side effects. Calling the inline `uint16_t GetType() const` helper directly in each `||` clause causes MSVC 7.1 (`/O2`) to CSE the 16-bit result into `mov ax, WORD PTR [ecx+0xa]; and ax, 0x7` rather than narrowing the load to `mov al; and eax, 0x7`, matching all 14 instructions identically.
 */

#include "je_common.h"

extern const uint16_t g_nNodeTypePrimary;
extern const uint16_t g_nNodeTypeSecondary;
extern const uint16_t g_nNodeTypeTertiary;
extern const uint16_t g_nNodeTypeQuaternary;

class CGameEntityHeader {
public:
    uint8_t m_pad00[0x0a];
    uint16_t m_nTypeFlags;

    uint16_t GetType() const { return m_nTypeFlags & 0x7; }
    int IsInteractiveType() const;
};

int CGameEntityHeader::IsInteractiveType() const {
    if (GetType() == g_nNodeTypePrimary ||
        GetType() == g_nNodeTypeSecondary ||
        GetType() == g_nNodeTypeTertiary ||
        GetType() == g_nNodeTypeQuaternary) {
        return 1;
    }
    return 0;
}
