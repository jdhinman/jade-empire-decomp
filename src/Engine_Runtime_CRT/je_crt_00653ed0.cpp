// Function: je_crt_00653ed0
// Address:  0x00653ed0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:05.171Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653ed0
/*
 * Notes:
 * Subsystem: Aurora Engine String Utility (`CExoString::AsInt`).
 * 
 * Role:
 * Converts the null-terminated character buffer of a `CExoString` to a signed 32-bit integer using the C runtime `atoi` function, safely returning `0` if the string buffer pointer is null.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, `CExoString*`):
 *   - `+0x00`: `char* m_sString` — heap-allocated null-terminated string pointer (may be `NULL`).
 *   - `+0x04`: `unsigned int m_nBufferLength` — buffer capacity (unused).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_sString` into `EAX` and tests for null (`test eax, eax; je return_zero`).
 * 2. If non-null, pushes `EAX`, calls `atoi` (`0x6b2c72`), cleans the stack with `add esp, 4`, and returns `EAX`.
 * 3. If null, clears `EAX` (`xor eax, eax`) and returns `0`. Pure read-only method.
 * 
 * Edge Cases & Codegen:
 * - Safely guards against null `m_sString` pointers (empty default-constructed `CExoString`s).
 * - MSVC 7.1 `/O2` emits a compact 9-instruction (19-byte) `__thiscall` wrapper with an inline `xor eax, eax; ret` null branch.
 */

extern "C" int __cdecl ParseDecimalInt(const char* szStr);

class CTextString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int AsInt();
};

int CTextString::AsInt() {
    if (this->m_sString != 0) {
        return ParseDecimalInt(this->m_sString);
    }
    return 0;
}
