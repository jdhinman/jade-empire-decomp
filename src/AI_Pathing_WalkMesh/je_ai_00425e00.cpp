// Function: je_ai_00425e00
// Address:  0x00425e00 (650 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:59:31.785Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425e00
/*
 * Notes:
 * CSaveGameMgr::SelectSaveDirectory resolves the save directory. Given an explicit name it logs it and assigns it into the global save name; otherwise it converts the current name to wide chars and validates it, clearing it when the path check fails. When the name is still empty it asks the resource manager for the SAVES: alias, enumerates that directory with FindFirstFileA/FindNextFileA, skips dot entries and keeps the newest entry by creation time via CompareFileTime, then stores the chosen name plus a trailing separator at this+0x328 and a fixed sub-directory string at this+0x334. The kernel detail worth remembering for modding: FindClose is invoked even when FindFirstFileA returned INVALID_HANDLE_VALUE - that deliberately sloppy-looking structure is what pins the merge point before the call and controls callee-saved restore placement, so tidying it into the if block silently breaks the match.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef void* HANDLE;

struct FILETIME {
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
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
    void __cdecl LogMsg(const char* szFmt, ...);
    __declspec(dllimport) int32_t __stdcall MultiByteToWideChar(uint32_t cp, uint32_t flags, const char* src, int32_t srcLen, uint16_t* dst, int32_t dstLen);
    __declspec(dllimport) HANDLE __stdcall FindFirstFileA(const char* lpFileName, WIN32_FIND_DATAA* lpFindFileData);
    __declspec(dllimport) int32_t __stdcall FindNextFileA(HANDLE hFindFile, WIN32_FIND_DATAA* lpFindFileData);
    __declspec(dllimport) int32_t __stdcall FindClose(HANDLE hFindFile);
    __declspec(dllimport) int32_t __stdcall CompareFileTime(const FILETIME* lpFileTime1, const FILETIME* lpFileTime2);
}

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const char* szStr);
    void Assign(const char* szStr);
    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs);
    const char* CStr() const;
};

extern CExoString g_sSaveName;

struct CResMan {
    CExoString GetAliasPath(const CExoString& sAlias, uint32_t nFlags, int32_t nArg);
};

struct CEngineHolder {
    uint32_t m_pad[3];
    CResMan* m_pResMan;
    CResMan* GetResMan() { return m_pResMan; }
};

extern CEngineHolder* g_pEngine;

struct CSaveGameMgr {
    uint8_t m_pad[0x328];
    CExoString m_sDir328;
    CExoString m_sDir334;

    int32_t CheckSavePath(const uint16_t* wszPath);
    void SelectSaveDirectory(const char* szSaveDir);
};

void CSaveGameMgr::SelectSaveDirectory(const char* szSaveDir) {
    if (szSaveDir != 0) {
        LogMsg("set %s", szSaveDir);
        g_sSaveName.Assign(szSaveDir);
    } else {
        if (g_sSaveName.m_sString != 0 && g_sSaveName.m_sString[0] != 0) {
            uint16_t wszPath[260];
            MultiByteToWideChar(0xfde9, 0, g_sSaveName.CStr(), -1, wszPath, 0x104);
            if (!CheckSavePath(wszPath)) {
                LogMsg("bad %s", g_sSaveName.CStr());
                g_sSaveName = "";
            }
        }
    }

    if (g_sSaveName.m_sString == 0 || g_sSaveName.m_sString[0] == 0) {
        CExoString sPattern;
        FILETIME bestTime;
        bestTime.dwLowDateTime = 0;
        bestTime.dwHighDateTime = 0;
        {
            CExoString sAlias("SAVES:");
            sPattern = g_pEngine->GetResMan()->GetAliasPath(sAlias, 0xffff, 0);
        }
        WIN32_FIND_DATAA findData;
        HANDLE hFind = FindFirstFileA(sPattern.CStr(), &findData);
        if (hFind != (HANDLE)-1) {
            do {
                if (findData.cFileName[0] != '.') {
                    if (CompareFileTime(&findData.ftCreationTime, &bestTime) > 0) {
                        bestTime = findData.ftCreationTime;
                        g_sSaveName = findData.cFileName;
                    }
                }
            } while (FindNextFileA(hFind, &findData) == 1);
        }
        FindClose(hFind);
        LogMsg("sel %s", g_sSaveName.CStr());
    }

    {
        CExoString sSuffix("\\");
        m_sDir328 = g_sSaveName + sSuffix;
    }
    m_sDir334 = "sub";
}
