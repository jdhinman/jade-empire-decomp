// Function: je_crt_0065dc00
// Address:  0x0065dc00 (1066 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:52.233Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065dc00
/*
 * Notes:
 * Purpose: CExoBase::GetDirectoryList (VA 0x0065dc00, Engine_Runtime_CRT.cpp) enumerates files matching a resource-type extension or subdirectories inside an alias-resolved directory using Win32 FindFirstFileA, FindNextFileA, GetLastError, and FindClose. Each entry name is lowercased and either inserted in sorted order or appended into the caller-supplied CExoArrayList of 12-byte ExoString entries.
 * 
 * Struct Offsets:
 * - CExoBase (global g_pExoBase): +0x08 CExoDebug* m_pExoDebug, +0x0c CExoAliasList* m_pExoAliasList, +0x18 int32_t m_nNumResTypes, +0x1c uint16_t* m_pResTypeIds, +0x20 ExoString* m_pResTypeExts (12-byte stride; fallback entry at index 100, byte offset 0x4b0).
 * - CExoArrayList_ExoString (pList): +0x00 int32_t m_nNumElements, +0x04 int32_t m_nArraySize, +0x08 ExoString* m_pElements (12-byte stride 0x0c).
 * - ExoString (12 bytes): +0x00 char* m_sString, +0x04 uint32_t m_nBufferLength, +0x08 uint32_t m_nStringLength.
 * 
 * ABI & Codegen Rationale: Non-static __thiscall member function with 5 stack arguments (ret 0x14; this in ECX is unused because lookups go through g_pExoBase). The 0x17c-byte local frame holds WIN32_FIND_DATAA (0x140 bytes at [esp+0x48], triggering the MSVC 7.1 /GS stack cookie at [esp+0x188]), HANDLE hFind ([esp+0x44]), three local ExoString instances (sDir at 0x20, sFileName at 0x14, sExtension at 0x2c) plus a compiler temporary slot (0x38) tracked across /EHsc SEH states 0..5, and a 4-byte slot at [esp+0x10] shared between the short-circuit temporary destruction guard bitmask and DWORD dwError. GetStringFromResType, IsEmpty, CExoArrayList::operator[] (bounds assert line 0x72b), and /Oi intrinsic strcmp calls for "." and ".." are inlined.
 * 
 * Edge Cases: Asserts at lines 0x175 (g_pExoBase) and 0x176 (pList). Unknown nResType falls back to m_pResTypeExts[100]; empty extensions or bGetSubDirs != 0 force the "*" wildcard. Trailing backslash detection switches between "%s*.%s" and "%s\\*.%s". Subdirectory mode skips non-directories, ".", and ".."; file mode skips directories (FILE_ATTRIBUTE_DIRECTORY, 0x10). Invalid FindFirstFileA handles return cleanly without FindClose; otherwise enumeration loops until GetLastError() == ERROR_NO_MORE_FILES (0x12).
 */

#include "je_common.h"
#include <windows.h>
#include <string.h>

class ExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    ExoString();
    ~ExoString();
    ExoString& operator=(const ExoString& rhs);
    ExoString& operator=(const char* rhs);
    int32_t operator==(const char* rhs) const;
    int32_t operator>(const ExoString& rhs) const;
    ExoString Right(int32_t nCount) const;
    ExoString LowerCase() const;
    const char* CStr() const;
    void Format(const char* fmt, ...);

    bool IsEmpty() const {
        return m_sString == 0 || m_sString[0] == '\0';
    }
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* sFile, const char* sMsg);
};

struct CExoAliasList {
    ExoString ResolveFileName(const ExoString& sAlias, uint16_t nResType, int32_t bFlag);
};

struct CExoBase {
    uint32_t m_nPad0;
    uint32_t m_nPad4;
    CExoDebug* m_pExoDebug;
    CExoAliasList* m_pExoAliasList;
    uint32_t m_nPad10;
    uint32_t m_nPad14;
    int32_t m_nNumResTypes;
    uint16_t* m_pResTypeIds;
    ExoString* m_pResTypeExts;

    const ExoString& GetStringFromResType(uint16_t nResType) {
        for (int32_t i = 0; i < m_nNumResTypes; ++i) {
            if (m_pResTypeIds[i] == nResType) {
                return m_pResTypeExts[i];
            }
        }
        return m_pResTypeExts[100];
    }

    void sub_0065dc00(struct CExoArrayList_ExoString* pList, const ExoString& sAlias, uint16_t nResType, int32_t bGetSubDirs, int32_t bSort);
};

extern CExoBase* g_pExoBase;
extern CExoDebug* g_pExoDebug;

struct CExoArrayList_ExoString {
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    ExoString* m_pElements;

    ExoString& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "ExoArrayList.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Insert(const ExoString& sVal, int32_t nIndex);
    void Add(const ExoString& sVal);
};

void CExoBase::sub_0065dc00(CExoArrayList_ExoString* pList, const ExoString& sAlias, uint16_t nResType, int32_t bGetSubDirs, int32_t bSort) {
    ExoString sDir;
    ExoString sFileName;
    ExoString sExtension;

    if (!g_pExoBase) {
        g_pExoDebug->Assert(0x175, "ExoBase.cpp", 0);
    }
    if (!pList) {
        g_pExoBase->m_pExoDebug->Assert(0x176, "ExoBase.cpp", 0);
    }

    sExtension = g_pExoBase->GetStringFromResType(nResType);
    if (sExtension == "" || bGetSubDirs) {
        sExtension = "*";
    }

    sDir = g_pExoBase->m_pExoAliasList->ResolveFileName(sAlias, 0xFFFF, 0);

    if (!sDir.IsEmpty() && sDir.Right(1) == "\\") {
        sDir.Format("%s*.%s", sDir.CStr(), sExtension.CStr());
    } else {
        sDir.Format("%s\\*.%s", sDir.CStr(), sExtension.CStr());
    }

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(sDir.CStr(), &findData);
    if (hFind != INVALID_HANDLE_VALUE) {
        DWORD dwError = 0;
        while (dwError != ERROR_NO_MORE_FILES) {
            sFileName = findData.cFileName;
            sFileName = sFileName.LowerCase();

            if (bGetSubDirs) {
                if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                    strcmp(sFileName.CStr(), ".") != 0 &&
                    strcmp(sFileName.CStr(), "..") != 0)
                {
                    if (bSort) {
                        int32_t i;
                        for (i = 0; i < pList->m_nNumElements; ++i) {
                            if ((*pList)[i] > sFileName) {
                                break;
                            }
                        }
                        pList->Insert(sFileName, i);
                    } else {
                        pList->Add(sFileName);
                    }
                }
            } else {
                if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    if (bSort) {
                        int32_t i;
                        for (i = 0; i < pList->m_nNumElements; ++i) {
                            if ((*pList)[i] > sFileName) {
                                break;
                            }
                        }
                        pList->Insert(sFileName, i);
                    } else {
                        pList->Add(sFileName);
                    }
                }
            }

            if (!FindNextFileA(hFind, &findData)) {
                dwError = GetLastError();
            }
        }
        FindClose(hFind);
    }
}
