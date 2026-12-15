// Function: je_game_00654320
// Address:  0x00654320 (236 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:17:06.190Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654320
/*
 * Notes:
 * CExoString::AsLowerCase returns a new lowercase copy of the string by value while leaving the source CExoString unmodified.
 * 
 * Parameters & Key Layouts:
 * - Implicit `this` (const CExoString*, passed in `ecx` / saved in `edi`): 12-byte BioWare string with `char* m_sString` (`+0x00`), `int m_nBufferLength` (`+0x04`), and `int m_nPoolIndex` (`+0x08`).
 * - Hidden return-value pointer (`sret`, `CExoString*` at `[esp+0x2c]` / `[esp+0x38]`, cleaned via `ret 4` and returned in `eax`).
 * - Global allocator override flags `g_bUseCustomPool` and `g_nDefaultPoolIndex` checked by the inlined `CExoString()` default constructor (setting `m_nPoolIndex` to `g_nDefaultPoolIndex` and clearing `g_bUseCustomPool` if equal to 1, otherwise `-1`).
 * 
 * Algorithm & Edge Cases:
 * 1. Default-constructs local `CExoString sResult` on the stack (`[esp+0x10..0x18]`, SEH state 1).
 * 2. If `m_sString == NULL`, copy-constructs `*sret` from empty `sResult` via `CExoString::CExoString(const CExoString&)` and returns immediately without allocating.
 * 3. Otherwise computes `nLen = strlen(m_sString) + 1`, stores `sResult.m_nBufferLength = nLen`, allocates `new char[nLen]` into `sResult.m_sString`, copies `nLen` bytes via `memcpy` (`rep movsd` + `rep movsb`), lowercases in place with `_strlwr`, copy-constructs `*sret` from `sResult`, marks the return-value flag (`[esp+0x10] = 1`), drops SEH state to 0, frees `sResult.m_sString` via `operator delete`, and returns `sret`.
 * 
 * Compiler Codegen Notes:
 * Because `CExoString::CExoString(const CExoString&)` resides in the same translation unit, MSVC 7.1 `/O2 /G7 /EHsc` proves it does not mutate `sResult.m_sString`, shrink-wrapping `ebp` (`push ebp` inside the non-null branch, `pop ebp` after `operator delete`) to hold `sResult.m_sString` across both `_strlwr` and the copy constructor without reloading from the stack.
 */

#include <string.h>

extern int g_bUseCustomPool;
extern int g_nDefaultPoolIndex;

static inline int GetNextPoolIndex() {
    if (g_bUseCustomPool == 1) {
        g_bUseCustomPool = 0;
        return g_nDefaultPoolIndex;
    }
    return -1;
}

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nPoolIndex;

    CExoString() : m_sString(0), m_nBufferLength(0), m_nPoolIndex(GetNextPoolIndex()) {}
    CExoString(const CExoString& sOther);
    ~CExoString() {
        if (m_sString != 0) {
            delete[] m_sString;
        }
    }
};

__declspec(noinline) CExoString::CExoString(const CExoString& sOther) {
    m_sString = sOther.m_sString;
    m_nBufferLength = sOther.m_nBufferLength;
    m_nPoolIndex = -1;
}

class CExoStringHelper : public CExoString {
public:
    CExoString AsLowerCase() const;
};

CExoString CExoStringHelper::AsLowerCase() const {
    CExoString sResult;
    if (m_sString == 0) {
        return sResult;
    }
    int nLen = (int)strlen(m_sString) + 1;
    sResult.m_nBufferLength = nLen;
    sResult.m_sString = new char[nLen];
    memcpy(sResult.m_sString, m_sString, nLen);
    _strlwr(sResult.m_sString);
    return sResult;
}
