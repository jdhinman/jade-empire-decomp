// Function: je_game_00654690
// Address:  0x00654690 (236 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:31:03.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654690
/*
 * Notes:
 * CGameString::UpperCase() const (CExoString::UpperCase in the Aurora string library) returns a new uppercase copy of this 12-byte string object by value via hidden sret pointer.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> edi): const CGameString* source string.
 * - __$ReturnUdt (stack +0x4, ret 0x4): hidden sret destination pointer returned in eax.
 * - CGameString (12 bytes): char* m_sString (+0x0), uint32_t m_nBufferLength (+0x4), int32_t m_nPoolId (+0x8).
 * - Global pool override: g_bUseCustomStringPool (checked for == 1 and reset to 0) and g_nCustomStringPoolId (otherwise m_nPoolId = -1).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs local sResult (inlining the pool-ID check) under C++ EH unwinding.
 * 2. If m_sString is null, copy-constructs the empty sResult into __$ReturnUdt and returns immediately (dead-code-eliminating ~CGameString since sResult.m_sString is known null).
 * 3. Otherwise computes strlen(m_sString) + 1, allocates sResult.m_sString = new char[nLength], copies via rep movsd/movsb memcpy, converts in place with CRT _strupr, copy-constructs __$ReturnUdt from sResult, and destroys sResult.
 * 
 * Compiler Codegen:
 * Defining the non-inlined copy constructor in the same TU enables MSVC 7.1's mod-ref analysis to keep sResult.m_sString live in ebp across the copy constructor call, reproducing the lazy push ebp and all 80 instructions with stack_delta=0.
 */

#include <string.h>

typedef unsigned int uint32_t;
typedef int int32_t;

extern int g_bUseCustomStringPool;
extern int32_t g_nCustomStringPoolId;

inline int32_t GetNextPoolId() {
    if (g_bUseCustomStringPool == 1) {
        g_bUseCustomStringPool = 0;
        return g_nCustomStringPoolId;
    }
    return -1;
}

class CGameString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CGameString() {
        m_sString = 0;
        m_nBufferLength = 0;
        m_nPoolId = GetNextPoolId();
    }

    __declspec(noinline) CGameString(const CGameString& sOther);

    ~CGameString() {
        if (m_sString != 0) {
            delete[] m_sString;
        }
    }

    CGameString UpperCase() const;
};

__declspec(noinline) CGameString::CGameString(const CGameString& sOther) {
    m_sString = 0;
    m_nBufferLength = 0;
    m_nPoolId = -1;
    if (sOther.m_sString != 0) {
        uint32_t nLen = (uint32_t)strlen(sOther.m_sString) + 1;
        m_sString = new char[nLen];
        m_nBufferLength = nLen;
        memcpy(m_sString, sOther.m_sString, nLen);
    }
}

CGameString CGameString::UpperCase() const {
    CGameString sResult;
    if (m_sString == 0) {
        return sResult;
    }
    uint32_t nLength = (uint32_t)strlen(m_sString) + 1;
    sResult.m_nBufferLength = nLength;
    sResult.m_sString = new char[nLength];
    memcpy(sResult.m_sString, m_sString, nLength);
    _strupr(sResult.m_sString);
    return sResult;
}
