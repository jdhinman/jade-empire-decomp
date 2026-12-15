// Function: je_game_004e69a0
// Address:  0x004e69a0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:53:45.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e69a0
/*
 * Notes:
 * CStyleTagBuilder::GetStyleZeroTag builds a combat-style or resource tag string by retrieving the base prefix for nStyleId via GetStylePrefix and appending the literal suffix "0", returning the resulting CExoString by value.
 * 
 * Parameters & Struct Layout:
 * - this (CStyleTagBuilder*): forwarded untouched in ecx to GetStylePrefix(int nStyleId).
 * - nStyleId: integer style/category index passed to GetStylePrefix.
 * - Return value: 12-byte CExoString constructed into the caller's hidden return slot (__$ReturnUdt) via copy constructor.
 * 
 * Algorithm & Side Effects:
 * - Calls GetStylePrefix(nStyleId) into local sTag.
 * - Inside an inner scope, constructs a named local CExoString sZero("0"), computes sTag = sTag + sZero using CExoString::operator+ and operator=, and destroys both the concatenation temporary and sZero before copying sTag into the return buffer and destroying sTag.
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) allocates a 0x28-byte frame (4-byte return-constructed flag + three 12-byte CExoString slots: sTag at -0x30, sZero at -0x24, operator+ temp at -0x18) with 4 SEH unwind states (0..3).
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString(const char* pSource);
    CExoString(const CExoString& sOther);
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
    CExoString operator+(const CExoString& sOther) const;
};

class CStyleTagBuilder {
public:
    CExoString GetStylePrefix(int nStyleId);
    CExoString GetStyleZeroTag(int nStyleId);
};

CExoString CStyleTagBuilder::GetStyleZeroTag(int nStyleId) {
    CExoString sTag = GetStylePrefix(nStyleId);
    {
        CExoString sZero("0");
        sTag = sTag + sZero;
    }
    return sTag;
}
