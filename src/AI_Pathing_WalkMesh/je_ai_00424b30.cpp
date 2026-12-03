// Function: je_ai_00424b30
// Address:  0x00424b30 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:31:09.424Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00424b30
/*
 * Notes:
 * CSaveFileCheck::CheckFileExists (0x00424b30, 241 bytes) checks whether a file at a UTF-16 wchar_t* path can be opened through the Aurora file layer. It allocates a 12-byte CExoString sPath (EH state 0), a 28-byte CExoFile, and a 128-byte char buffer (triggering the MSVC /GS security cookie). It converts wszPath to UTF-8 via imported Win32 WideCharToMultiByte(65001, 0, wszPath, wcslen(wszPath), szBuf, 128, 0, 0), NUL-terminates szBuf[nLen], formats szBuf into sPath via CExoString::Format (0x00653fc0), and calls file.Open(sPath, 0xffff, g_nFileMode, 0, 0) (0x0065bbd0). It tests file.m_hFile (+0x04) != -1 into a boolean return value, calls file.Close() (0x0065b670), destroys sPath, and returns the result. Note that szBuf is fixed at 128 bytes, so UTF-8 paths >= 128 bytes would overflow szBuf[nLen] = 0.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short wchar_t;

extern "C" int32_t MyWcsLen(const wchar_t* s);
extern "C" __declspec(dllimport) int32_t __stdcall WideCharToMultiByte(
    uint32_t CodePage, uint32_t dwFlags, const wchar_t* lpWideCharStr,
    int32_t cchWideChar, char* lpMultiByteStr, int32_t cbMultiByte,
    const char* lpDefaultChar, int32_t* lpUsedDefaultChar);

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
    void __cdecl Format(const char* szFmt, ...);
};

struct CExoFile {
    int32_t m_nPad00;
    int32_t m_hFile;
    int32_t m_nPad08[5];

    void Open(const CExoString& sPath, int32_t nResType, int32_t nMode, int32_t a, int32_t b);
    void Close();
};

extern int32_t g_nFileMode;

struct CSaveFileCheck {
    int32_t CheckFileExists(const wchar_t* wszPath);
};

int32_t CSaveFileCheck::CheckFileExists(const wchar_t* wszPath) {
    CExoString sPath;
    char szBuf[128];
    int32_t nLen = WideCharToMultiByte(0xfde9, 0, wszPath, MyWcsLen(wszPath), szBuf, 0x80, 0, 0);
    szBuf[nLen] = 0;
    sPath.Format("%s", szBuf);
    CExoFile file;
    file.Open(sPath, 0xffff, g_nFileMode, 0, 0);
    int32_t bExists = (file.m_hFile != -1);
    file.Close();
    return bExists;
}
