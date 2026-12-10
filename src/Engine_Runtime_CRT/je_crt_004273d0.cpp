// Function: je_crt_004273d0
// Address:  0x004273d0 (840 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:42:38.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004273d0
/*
 * Notes:
 * Subsystem & Role:
 * CClientExoAppInternal::GetNextSaveGameNumber(int* pOutNextNumber) enumerates existing save files in the resolved "SAVE:*" directory to compute the next sequential save slot index and enforces the maximum save count cap by deleting the oldest regular save when the limit is reached (Engine_Runtime_CRT / save-game management subsystem).
 * 
 * Parameters & Key Struct Layout:
 * - `this` (CClientExoAppInternal*): saved on the stack and used to call DeleteSaveGame(const wchar_t*) if the save limit is exceeded.
 * - `pOutNextNumber` (int*): output pointer receiving `nMaxSaveNum + 1`.
 * - `g_pExoBase`: exposes m_pExoAliasList at +0xc (accessed via GetExoAliasList()) and m_pTlkTable at +0x10 (accessed via GetTlkTable()).
 * - `g_nMaxSaveGames` (0x6fd194, default 100 / 0x64): upper bound on regular saves before oldest-save pruning.
 * - Local stack frame (0x4a0 bytes, /GS protected): three 12-byte CExoString locals, a shared 12-byte return temporary, SYSTEMTIME (16 bytes), FILETIME (8 bytes), WIN32_FIND_DATAA (320 bytes), char szOldestName[260], and wchar_t wszOldestName[261].
 * 
 * Algorithm & Side Effects:
 * 1. Loads localized save prefixes via CTlkTable::GetSimpleString for StrRefs 0xe1d2 (standard save) and 0x16c14 (secondary/autosave), assigns "SAVE:*" into sSearchPath, and resolves the alias via CExoAliasList::ResolveFileName(..., 0xffff, 0).
 * 2. Captures current local time via GetLocalTime + SystemTimeToFileTime as the initial oldest timestamp baseline, then iterates matching files with FindFirstFileA / FindNextFileA / FindClose.
 * 3. For entries matching sSavePrefix (_strnicmp), parses the trailing numeric suffix with atoi, compares ftCreationTime against ftOldest (updating ftOldest and copying cFileName into szOldestName if older), and increments nSaveCount. Entries matching sAutoSavePrefix also parse their numeric suffix to contribute to nMaxSaveNum without incrementing nSaveCount.
 * 4. Writes `*pOutNextNumber = nMaxSaveNum + 1`. If `nSaveCount >= g_nMaxSaveGames`, converts szOldestName from UTF-8 (code page 65001) to UTF-16 via MultiByteToWideChar into wszOldestName[261] and calls DeleteSaveGame(wszOldestName). Returns 1.
 * 
 * Compiler Codegen Notes:
 * Accessing m_pTlkTable and m_pExoAliasList through inline getters CExoBase::GetTlkTable() and CExoBase::GetExoAliasList() aligns MSVC 7.1 (/O2 /GS /EHsc /G7) scratch-register round-robin phase from L22 through the epilogue, yielding a 100% exact 229-instruction match with 6 SEH unwind states and /GS cookie verification.
 */

#include <stdlib.h>
#include <string.h>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef void* HANDLE;

struct FILETIME {
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
};

struct SYSTEMTIME {
    uint16_t wYear;
    uint16_t wMonth;
    uint16_t wDayOfWeek;
    uint16_t wDay;
    uint16_t wHour;
    uint16_t wMinute;
    uint16_t wSecond;
    uint16_t wMilliseconds;
};

struct WIN32_FIND_DATAA {
    uint32_t dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    uint32_t nFileSizeHigh;
    uint32_t nFileSizeLow;
    uint32_t dwReserved0;
    uint32_t dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

extern "C" {
__declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME* lpSystemTime);
__declspec(dllimport) int __stdcall SystemTimeToFileTime(const SYSTEMTIME* lpSystemTime, FILETIME* lpFileTime);
__declspec(dllimport) HANDLE __stdcall FindFirstFileA(const char* lpFileName, WIN32_FIND_DATAA* lpFindFileData);
__declspec(dllimport) int __stdcall FindNextFileA(HANDLE hFindFile, WIN32_FIND_DATAA* lpFindFileData);
__declspec(dllimport) int __stdcall FindClose(HANDLE hFindFile);
__declspec(dllimport) int __stdcall CompareFileTime(const FILETIME* lpFileTime1, const FILETIME* lpFileTime2);
__declspec(dllimport) int __stdcall MultiByteToWideChar(uint32_t CodePage, uint32_t dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
}

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
    const char* CStr() const;
};

extern void AssignExoString(CExoString& sDest, const char* szSrc);

class CTlkTable {
public:
    CExoString GetSimpleString(uint32_t nStrRef, int bParam2, int bParam3);
};

class CExoAliasList {
public:
    CExoString ResolveFileName(const CExoString& sFileName, int nType, int bParam3);
};

class CExoBase {
public:
    int m_nPad0[3];
    CExoAliasList* m_pExoAliasList;
    CExoAliasList* GetExoAliasList() { return m_pExoAliasList; }
    CTlkTable* m_pTlkTable;
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;
extern int g_nMaxSaveGames;

class CClientExoAppInternal {
public:
    void DeleteSaveGame(const wchar_t* wszSaveName);
    int GetNextSaveGameNumber(int* pOutNextNumber);
};

int CClientExoAppInternal::GetNextSaveGameNumber(int* pOutNextNumber) {
    CExoString sSavePrefix;
    CExoString sAutoSavePrefix;
    CExoString sSearchPath;

    sSavePrefix = g_pExoBase->GetTlkTable()->GetSimpleString(0xe1d2, 1, 0);
    sAutoSavePrefix = g_pExoBase->GetTlkTable()->GetSimpleString(0x16c14, 1, 0);

    AssignExoString(sSearchPath, "SAVE:*");
    sSearchPath = g_pExoBase->GetExoAliasList()->ResolveFileName(sSearchPath, 0xffff, 0);

    int nMaxSaveNum = 0;
    int nSaveCount = 0;

    SYSTEMTIME stNow;
    GetLocalTime(&stNow);

    FILETIME ftOldest;
    SystemTimeToFileTime(&stNow, &ftOldest);

    WIN32_FIND_DATAA findData;
    char szOldestName[260];

    HANDLE hFind = FindFirstFileA(sSearchPath.CStr(), &findData);
    if (hFind != (HANDLE)-1) {
        do {
            int nNum = 0;
            if (_strnicmp(findData.cFileName, sSavePrefix.CStr(), strlen(sSavePrefix.CStr())) == 0) {
                nNum = atoi(findData.cFileName + strlen(sSavePrefix.CStr()));
                if (CompareFileTime(&findData.ftCreationTime, &ftOldest) < 0) {
                    ftOldest = findData.ftCreationTime;
                    int i = 0;
                    char c;
                    do {
                        c = findData.cFileName[i];
                        szOldestName[i] = c;
                        i++;
                    } while (c != '\0');
                }
                nSaveCount++;
            } else if (_strnicmp(findData.cFileName, sAutoSavePrefix.CStr(), strlen(sAutoSavePrefix.CStr())) == 0) {
                nNum = atoi(findData.cFileName + strlen(sAutoSavePrefix.CStr()));
            }
            if (nNum > nMaxSaveNum) {
                nMaxSaveNum = nNum;
            }
        } while (FindNextFileA(hFind, &findData) != 0);
        FindClose(hFind);
    }

    *pOutNextNumber = nMaxSaveNum + 1;

    if (nSaveCount >= g_nMaxSaveGames) {
        wchar_t wszOldestName[261];
        MultiByteToWideChar(65001, 0, szOldestName, -1, wszOldestName, 261);
        DeleteSaveGame(wszOldestName);
    }

    return 1;
}
