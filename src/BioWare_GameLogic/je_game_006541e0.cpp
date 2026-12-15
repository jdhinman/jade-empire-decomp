// Function: je_game_006541e0
// Address:  0x006541e0 (306 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:53:02.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006541e0
/*
 * Notes:
 * Subsystem & Role: Core BioWare Aurora string utility method CExoStringEx::Left(int32_t nCount) const, returning a new 12-byte CExoStringEx containing the leftmost nCount characters of the string (clamped to string length).
 * 
 * Parameters & Layout: __thiscall returning CExoStringEx by value via hidden return-value pointer (__$ReturnUdt) and taking int32_t nCount (ret 0x8). Jade Empire's CExoStringEx is 12 bytes: char* m_sString (+0x00), uint32_t m_nBufferLength (+0x04), and uint32_t m_nTag (+0x08), where the default constructor consumes a one-shot global tag (g_bUseDefaultTag/g_nDefaultTag) or defaults to 0xFFFFFFFF.
 * 
 * Algorithm & Side Effects:
 * Constructs an empty CExoStringEx sResult. If m_sString is NULL, nCount < 0, or strlen(m_sString) == 0, returns the empty sResult immediately. Otherwise clamps nCount to nLength via unsigned comparison, allocates new char[nCount + 1], copies nCount bytes via memcpy, NUL-terminates at index nCount, and returns sResult by value.
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) inlines default ctor/dtor, strlen, and memcpy (rep movsd + rep movsb). Defining the copy constructor (__declspec(noinline)) in the same TU enables interprocedural mod/ref analysis, proving sResult.m_sString stays NULL on all three early returns (eliminating dead dtor calls) and stays in EBP on the final return.
 */

#include "je_common.h"
#include <string.h>

extern int32_t g_bUseDefaultTag;
extern uint32_t g_nDefaultTag;

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nTag;

    static uint32_t NextTag() {
        if (g_bUseDefaultTag == 1) {
            g_bUseDefaultTag = 0;
            return g_nDefaultTag;
        }
        return 0xffffffff;
    }

    CExoStringEx() {
        m_sString = 0;
        m_nBufferLength = 0;
        m_nTag = NextTag();
    }

    __declspec(noinline) CExoStringEx(const CExoStringEx& other);

    ~CExoStringEx() {
        if (m_sString) {
            delete[] m_sString;
        }
    }

    CExoStringEx Left(int32_t nCount) const;
};

__declspec(noinline) CExoStringEx::CExoStringEx(const CExoStringEx& other) {
    m_sString = 0;
    m_nBufferLength = other.m_nBufferLength;
    m_nTag = other.m_nTag;
    if (other.m_sString) {
        size_t nLen = strlen(other.m_sString) + 1;
        m_sString = new char[nLen];
        memcpy(m_sString, other.m_sString, nLen);
    }
}

CExoStringEx CExoStringEx::Left(int32_t nCount) const {
    CExoStringEx sResult;
    if (!m_sString) {
        return sResult;
    }
    uint32_t nLength = (uint32_t)strlen(m_sString);
    if (nCount < 0) {
        return sResult;
    }
    if (nLength == 0) {
        return sResult;
    }
    if ((uint32_t)nCount > nLength) {
        nCount = (int32_t)nLength;
    }
    sResult.m_nBufferLength = nCount + 1;
    sResult.m_sString = new char[sResult.m_nBufferLength];
    memcpy(sResult.m_sString, m_sString, nCount);
    sResult.m_sString[nCount] = '\0';
    return sResult;
}
