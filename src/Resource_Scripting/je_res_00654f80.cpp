// Function: je_res_00654f80
// Address:  0x00654f80 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:34:03.401Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654f80
/*
 * Notes:
 * CResRef::operator==(const CExoString&) (Resource_Scripting.cpp) compares a 16-byte BioWare Aurora resource reference (`CResRef`) against a `CExoString` for exact byte-level equality (case-sensitive). Because Aurora `CResRef` buffers are fixed-width 16-byte NUL-padded arrays (not guaranteed to be NUL-terminated when all 16 characters are used), the comparison length includes the NUL terminator of `sOther` up to a maximum of 16 bytes.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the `CResRef` instance (`char m_resRef[16]` at +0x00).
 * - `sOther` (stack +0x4, const CExoString&): string reference whose `CStr()` and `GetLength()` methods supply the pointer and character count.
 * 
 * Algorithm & Edge Cases:
 * - Calls `sOther.CStr()` to obtain the NUL-terminated character buffer pointer (`pStr`).
 * - Calls `sOther.GetLength()` and adds 1 (to include the trailing NUL byte so shorter prefixes do not falsely match longer `CResRef` names).
 * - Clamps the byte count `nLen` to at most `16` (`0x10`) using an unsigned comparison (`jbe`), preventing out-of-bounds reads past `m_resRef[16]` when `sOther` is 16 characters or longer.
 * - Returns `memcmp(pStr, m_resRef, nLen) == 0` as a 32-bit boolean (`0` or `1`).
 * - Note: if `sOther` is longer than 16 characters, only its first 16 bytes are compared against `m_resRef`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oi /Oy /G7) emits `add eax, 0x1; cmp eax, 0x10; jbe` for the clamped length and expands `memcmp(pStr, m_resRef, nLen) == 0` into `mov ecx, eax; xor eax, eax; repz cmpsb; pop edi; pop esi; sete al; pop ebx; ret 0x4`.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr() const;
    uint32_t GetLength() const;
};

class CResRef {
public:
    char m_resRef[16];

    int32_t operator==(const CExoString& sOther) const;
};

int32_t CResRef::operator==(const CExoString& sOther) const {
    const char* pStr = sOther.CStr();
    uint32_t nLen = sOther.GetLength() + 1;
    if (nLen > 16) {
        nLen = 16;
    }
    return memcmp(pStr, m_resRef, nLen) == 0;
}
