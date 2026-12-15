// Function: je_game_00654550
// Address:  0x00654550 (307 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:56:44.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654550
/*
 * Notes:
 * CExoStr::SubString extracts a clamped substring of length nCount starting at nStart from an Aurora engine string, returning a new 12-byte CExoStr by value (or an empty string on out-of-range inputs).
 * 
 * Parameters & Struct Layout:
 * - this (const CExoStr*): m_sString (char* +0x00), m_nBufferLength (uint32 +0x04), m_nAllocTag (int +0x08).
 * - nStart: zero-based starting character index; nCount: desired character count (negative means through end of string).
 * - Globals: g_bUseNextStringAllocTag and g_nNextStringAllocTag consumed once by the default constructor to tag m_nAllocTag (otherwise -1).
 * 
 * Algorithm & Edge Cases:
 * - Default-constructs empty sResult. Returns empty sResult immediately if m_sString is NULL, nStart < 0, or (uint32)nStart >= strlen(m_sString).
 * - Clamps negative nCount or nStart + nCount > nLength to nLength - nStart.
 * - Allocates nCount + 1 bytes into sResult.m_sString (recording m_nBufferLength = nCount + 1), copies nCount bytes via memcpy, null-terminates sResult.m_sString[nCount], and returns sResult by value.
 * 
 * Codegen: MSVC 7.1 (/O2 /Oi /EHsc) inlines default ctor/dtor, strlen, and memcpy; same-TU copy constructor visibility lets MSVC prove sResult.m_sString stays NULL on early returns (eliding ~CExoStr) and keep sResult.m_sString in ebx across the copy constructor on the main path.
 */

#include <stddef.h>
#include <string.h>

extern int g_bUseNextStringAllocTag;
extern int g_nNextStringAllocTag;

class CExoStr {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoStr() {
        m_sString = 0;
        m_nBufferLength = 0;
        int nTag;
        if (g_bUseNextStringAllocTag == 1) {
            nTag = g_nNextStringAllocTag;
            g_bUseNextStringAllocTag = 0;
        } else {
            nTag = -1;
        }
        m_nAllocTag = nTag;
    }

    __declspec(noinline) CExoStr(const CExoStr& sOther) {
        m_sString = 0;
        m_nBufferLength = sOther.m_nBufferLength;
        m_nAllocTag = sOther.m_nAllocTag;
        if (sOther.m_sString && m_nBufferLength > 0) {
            m_sString = new char[m_nBufferLength];
            memcpy(m_sString, sOther.m_sString, m_nBufferLength);
        }
    }

    ~CExoStr() {
        if (m_sString) {
            delete[] m_sString;
        }
    }

    CExoStr SubString(int nStart, int nCount) const;
};

CExoStr CExoStr::SubString(int nStart, int nCount) const {
    CExoStr sResult;

    if (!m_sString) {
        return sResult;
    }

    unsigned int nLength = strlen(m_sString);
    if (nStart < 0 || (unsigned int)nStart >= nLength) {
        return sResult;
    }

    if (nCount < 0) {
        nCount = nLength - nStart;
    }

    if ((unsigned int)(nStart + nCount) > nLength) {
        nCount = nLength - nStart;
    }

    sResult.m_nBufferLength = nCount + 1;
    sResult.m_sString = new char[sResult.m_nBufferLength];
    memcpy(sResult.m_sString, m_sString + nStart, nCount);
    sResult.m_sString[nCount] = '\0';

    return sResult;
}
