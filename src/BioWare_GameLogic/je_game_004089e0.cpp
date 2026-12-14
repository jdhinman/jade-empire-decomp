// Function: je_game_004089e0
// Address:  0x004089e0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:06.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004089e0
/*
 * Notes:
 * Subsystem: Aurora Engine String Utility (`CTextString::IsEmpty`).
 * 
 * Role:
 * Tests whether an Aurora string (`CExoString` / `CTextString`) is empty, returning `1` (true) when its backing character buffer pointer is `NULL` or starts with a null terminator (`'\0'`), and `0` (false) otherwise.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, `CTextString*`):
 *   - `+0x00`: `char* m_sString` — heap-allocated null-terminated string pointer (may be `NULL`).
 *   - `+0x04`: `unsigned int m_nBufferLength` — buffer capacity (unused).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_sString` into `EAX` and tests for null (`test eax, eax; je return_one`).
 * 2. Loads the first character (`cmp BYTE PTR [eax], 0; je return_one`).
 * 3. If non-null and non-empty, returns `0` (`xor eax, eax; ret`); otherwise returns `1` (`mov eax, 1; ret`). Pure read-only leaf method.
 * 
 * Edge Cases & Codegen:
 * - Safely handles both unallocated (`NULL`) and empty (`""`) strings without null dereference.
 * - MSVC 7.1 `/O2` emits a compact 9-instruction (20-byte) fallthrough layout with zero stack usage.
 */

class CTextString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int IsEmpty();
};

int CTextString::IsEmpty() {
    if (this->m_sString != 0 && this->m_sString[0] != 0) {
        return 0;
    }
    return 1;
}
