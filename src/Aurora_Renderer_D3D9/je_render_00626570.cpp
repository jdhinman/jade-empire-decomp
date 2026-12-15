// Function: je_render_00626570
// Address:  0x00626570 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:18:55.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00626570
/*
 * Notes:
 * C-string constructor CAuroraStdString::CAuroraStdString(const char* pStr) in Aurora_Renderer_D3D9.cpp (MSVC 7.1 Dinkumware `std::basic_string<char>` layout, called by static/dynamic initializers at 0x006c15d7 and 0x006c1617) that initializes small-string-optimization (SSO) metadata and assigns the input null-terminated string.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CAuroraStdString*`, 28 bytes / `0x1c`):
 *   - `+0x00`: allocator/base storage (`uint32_t`).
 *   - `+0x04..+0x13`: 16-byte SSO union (`char m_szBuf[16]` or heap `char* m_pPtr`).
 *   - `+0x14`: `m_nSize` (`uint32_t`, initialized to `0`).
 *   - `+0x18`: `m_nCapacity` (`uint32_t`, initialized to `0xf` / 15 for inline SSO mode).
 * - `pStr` (`const char*`, stack arg `[esp+4]`, callee-cleaned `ret 0x4`): non-null C-string source.
 * 
 * Algorithm & Side Effects:
 * 1. Sets `m_nCapacity = 15`, `m_nSize = 0`, and null-terminates `m_uStorage.m_szBuf[0] = '\0'`.
 * 2. Computes `strlen(pStr)` and invokes `Assign(pStr, len)` (`0x00626400`), which either copies into the inline 16-byte buffer or allocates heap storage.
 * 3. Returns `this` in `EAX` per MSVC `__thiscall` constructor ABI.
 * 
 * Compiler Codegen:
 * - Compiled with MSVC 7.1 `/O2 /Oi /G7`: under `/G7` (Pentium 4 tuning), the `strlen` intrinsic expands to `lea edi, [eax+1]` + `mov cl, [eax]; add eax, 1; test cl, cl; jne` + `sub eax, edi` instead of `repne scasb`.
 */

#include "je_common.h"
#include <string.h>

class CAuroraStdString {
public:
    uint32_t m_nAllocator;
    union {
        char m_szBuf[16];
        char* m_pPtr;
    } m_uStorage;
    uint32_t m_nSize;
    uint32_t m_nCapacity;

    CAuroraStdString* Assign(const char* pStr, uint32_t nLen);
    CAuroraStdString(const char* pStr);
};

CAuroraStdString::CAuroraStdString(const char* pStr) {
    m_nCapacity = 15;
    m_nSize = 0;
    m_uStorage.m_szBuf[0] = '\0';
    Assign(pStr, (uint32_t)strlen(pStr));
}
