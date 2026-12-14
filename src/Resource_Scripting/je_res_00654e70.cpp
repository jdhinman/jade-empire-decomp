// Function: je_res_00654e70
// Address:  0x00654e70 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:04:56.672Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654e70
/*
 * Notes:
 * CExoResRef::GetResRefStr copies a 16-byte BioWare Aurora resource reference into a caller-supplied character buffer, appends a null terminator at byte 16, and returns the buffer pointer.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`const CExoResRef*`, passed in ECX): 16-byte fixed-width resource name (`char m_resRef[16]` at offset `0x00`), which is not guaranteed to be null-terminated when all 16 characters are used.
 * - `pOutBuffer` (`char*`, `[esp + 0x04]`): caller-provided destination buffer of at least 17 bytes.
 * 
 * Algorithm and side effects:
 * 1. Loads `pOutBuffer` into `eax` and copies it into `edx`.
 * 2. Copies all 16 bytes of `m_resRef` from `[ecx + 0x00..0x0F]` to `[edx + 0x00..0x0F]` as four unrolled 32-bit dword moves (via intrinsic `memcpy`).
 * 3. Writes the null terminator `0x00` to `pOutBuffer[16]` (`[eax + 0x10]`).
 * 4. Returns `pOutBuffer` in `eax` and cleans 4 bytes from the stack (`ret 0x4`).
 * 
 * Edge cases and invariants:
 * - `pOutBuffer` must be non-null and have capacity for at least 17 bytes (`16 + 1` for the NUL byte); no null check is performed.
 * - Safe for full-length 16-character ResRefs without embedded NULs because byte 16 is unconditionally zeroed.
 * 
 * Compiler codegen details:
 * - Under MSVC 7.1 `/O2 /Oi`, `memcpy(pOutBuffer, m_resRef, 16)` expands inline into four 32-bit `mov` load/store pairs using `esi` for the first three dwords and `ecx` for the final dword, preserving `eax = pOutBuffer` for `mov BYTE PTR [eax+0x10], 0` and the return value (37 bytes, 14 instructions, `stack_delta == 0`).
 */

#include "je_common.h"
#include <string.h>

class CExoResRef {
public:
    char m_resRef[16];

    char* GetResRefStr(char* pOutBuffer) const;
};

char* CExoResRef::GetResRefStr(char* pOutBuffer) const {
    memcpy(pOutBuffer, m_resRef, 16);
    pOutBuffer[16] = '\0';
    return pOutBuffer;
}
