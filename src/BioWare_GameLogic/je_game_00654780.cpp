// Function: je_game_00654780
// Address:  0x00654780 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:40:10.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654780
/*
 * Notes:
 * Function Role & Subsystem:
 * Case-insensitive string equality method CExoString::CompareNoCase(const CExoString&) const (implemented on CExoStringImpl to avoid header collision) in BioWare_GameLogic.cpp. Compares two Aurora engine strings ignoring ASCII case, treating two NULL buffers as equal.
 * 
 * Parameters & Data Structures:
 * - this (const CExoStringImpl*, ecx):
 *   - +0x00: char* m_sString (NULL or NUL-terminated character buffer).
 *   - +0x04: unsigned int m_nBufferLength.
 * - sString (const CExoStringImpl&, [esp+0x04]): Reference to the other string to compare.
 * 
 * Algorithm & Side Effects:
 * Pure read-only predicate. If both sString.m_sString and this->m_sString are NULL, returns 1. If both are non-null, calls _stricmp(sString.CStr(), CStr()) (0x6B56CC) and returns 1 when the result is 0, else 0. If exactly one buffer is NULL, returns 0.
 * 
 * Edge Cases & Codegen Notes:
 * Distinguishes NULL strings from empty strings (""): a NULL string only equals another NULL string, not "". Compiled as __thiscall (ret 0x4) with /Oy; MSVC 7.1 folds `== 0` into the branchless `neg eax; sbb eax, eax; add eax, 1` idiom, and inlining CStr() eliminates the redundant NULL test on `this->m_sString` while retaining the `test eax, eax; jne; mov eax, ""` check on `sString.m_sString`.
 */

extern "C" int CompareStringsNoCase(const char* s1, const char* s2);

class CExoStringImpl {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    const char* CStr() const {
        return m_sString ? m_sString : "";
    }

    int CompareNoCase(const CExoStringImpl& sString) const;
};

int CExoStringImpl::CompareNoCase(const CExoStringImpl& sString) const {
    if (sString.m_sString == 0 && m_sString == 0) {
        return 1;
    }
    if (sString.m_sString != 0 && m_sString != 0) {
        return CompareStringsNoCase(sString.CStr(), CStr()) == 0;
    }
    return 0;
}
