// Function: je_crt_006537b0
// Address:  0x006537b0 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:50:06.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006537b0
/*
 * Notes:
 * Assigns a null-terminated C string (`const char*`) to a `CExoString` (`CExoString::operator=`), reusing the existing heap buffer when it is already large enough or reallocating/freeing as needed.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CExoString`, with `char* m_sString` at `+0x00` and `unsigned int m_nBufferLength` at `+0x04`.
 * - `sSource`: `const char*` source string (may be null or empty `""`).
 * 
 * Algorithm and edge cases:
 * - Computes `nLen = sSource ? strlen(sSource) : 0`.
 * - If `m_sString` is currently allocated and either `sSource` is null or `nLen + 1 > m_nBufferLength`, deletes `m_sString` via `delete[]` (0x006b2306) and resets `m_nBufferLength = 0` and `m_sString = 0`.
 * - If `sSource` is non-null and `nLen > 0`, allocates `new char[nLen + 1]` (0x006b27aa) whenever `m_sString` is null (updating `m_nBufferLength = nLen + 1`), copies `sSource` into `m_sString` with `strcpy`, and returns `*this`.
 * - Otherwise (null or empty source string), frees any remaining `m_sString` buffer, resets both fields to zero, and returns `*this`.
 * 
 * Compiler codegen notes:
 * - Declaring `nLen` as `unsigned int` produces the exact unsigned `cmp ecx, [esi+0x4]; jbe` and `test edi, edi; jbe` checks, while `/Oi` expands both `strlen` and `strcpy` inline with zero local stack frame.
 */

extern "C" unsigned int strlen(const char* s);
extern "C" char* strcpy(char* dst, const char* src);

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString& operator=(const char* sSource);
};

CExoString& CExoString::operator=(const char* sSource) {
    unsigned int nLen = 0;
    if (sSource) {
        nLen = strlen(sSource);
    }

    if (m_sString) {
        if (!sSource || nLen + 1 > m_nBufferLength) {
            delete[] m_sString;
            m_nBufferLength = 0;
            m_sString = 0;
        }
    }

    if (sSource && nLen > 0) {
        if (!m_sString) {
            m_nBufferLength = nLen + 1;
            m_sString = new char[m_nBufferLength];
        }
        strcpy(m_sString, sSource);
        return *this;
    }

    if (m_sString) {
        delete[] m_sString;
        m_sString = 0;
        m_nBufferLength = 0;
    }
    return *this;
}
