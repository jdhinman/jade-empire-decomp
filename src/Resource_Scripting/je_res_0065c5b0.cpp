// Function: je_res_0065c5b0
// Address:  0x0065c5b0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:31:27.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065c5b0
/*
 * Notes:
 * CExoIniFile::ReadIniEntry (VA 0x0065c5b0, 152 bytes, Resource_Scripting.cpp) reads a string value from a BioWare INI configuration file by section and key name, optionally loading and freeing the backing file buffer in a single call.
 * 
 * Struct layout and parameters (__thiscall, 0x18 bytes callee-cleaned):
 * - CExoIniFile +0x00 (m_pBuffer, char*): heap-allocated INI file text buffer loaded by LoadFile (0x0065be80) and released via free (0x006b450d).
 * - szOutValue (+0x04, char*): destination buffer; always cleared to an empty string (`szOutValue[0] = '\0'`) before searching.
 * - szFileName (+0x08, const char*): path to the INI file, passed to LoadFile when bLoadAndFree is non-zero.
 * - szSection (+0x0C, char*): section header name, converted to uppercase in-place via _strupr (0x006b5213) before calling FindSection(szSection, 0) (0x0065c2d0).
 * - szKey (+0x10, char*): entry key name, converted to uppercase in-place via _strupr before calling FindEntry(pSection, szKey, nIndex) (0x0065c3f0).
 * - nIndex (+0x14, int32_t): occurrence index forwarded to FindEntry.
 * - bLoadAndFree (+0x18, int32_t): when non-zero, loads the file on entry and frees m_pBuffer (resetting it to NULL) before returning.
 * 
 * Algorithm and side effects:
 * 1. Initializes bFound = 0; if bLoadAndFree != 0, loads the INI file into m_pBuffer.
 * 2. Null-terminates szOutValue[0]. If m_pBuffer != NULL, uppercases szSection in-place and looks up the section. If found, uppercases szKey in-place and looks up the entry. If found, copies the value into szOutValue with strcpy and sets bFound = 1.
 * 3. If bLoadAndFree != 0, frees m_pBuffer and sets it to NULL. Returns bFound (1 on success, 0 otherwise).
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2 /Oi /G7) expands strcpy into the inline byte-copy loop (`sub edx, eax; mov cl, [eax]; mov [edx+eax], cl; add eax, 1; test cl, cl; jne`), preserves bFound in EBP across all calls, and matches all 59 instructions with zero stack delta.
 */

#include "je_common.h"
#include <string.h>
#include <stdlib.h>

extern "C" char* __cdecl _strupr(char* str);

class CExoIniFile {
public:
    char* m_pBuffer;

    void LoadFile(const char* szFileName);
    char* FindSection(const char* szSection, int32_t bCreate);
    char* FindEntry(char* pSection, const char* szKey, int32_t nIndex);

    int32_t ReadIniEntry(char* szOutValue, const char* szFileName, char* szSection, char* szKey, int32_t nIndex, int32_t bLoadAndFree);
};

int32_t CExoIniFile::ReadIniEntry(char* szOutValue, const char* szFileName, char* szSection, char* szKey, int32_t nIndex, int32_t bLoadAndFree) {
    int32_t bFound = 0;

    if (bLoadAndFree != 0) {
        LoadFile(szFileName);
    }

    szOutValue[0] = '\0';

    if (m_pBuffer != 0) {
        _strupr(szSection);
        char* pSection = FindSection(szSection, 0);
        if (pSection != 0) {
            _strupr(szKey);
            char* pValue = FindEntry(pSection, szKey, nIndex);
            if (pValue != 0) {
                strcpy(szOutValue, pValue);
                bFound = 1;
            }
        }
    }

    if (bLoadAndFree != 0) {
        free(m_pBuffer);
        m_pBuffer = 0;
    }

    return bFound;
}
