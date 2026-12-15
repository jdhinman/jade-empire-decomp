// Function: je_game_004244c0
// Address:  0x004244c0 (471 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:09:10.696Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004244c0
/*
 * Notes:
 * DeleteSaveGameDirectory(const unsigned short* wszSaveName) is a __stdcall utility function in the save-game subsystem that removes a save slot's files and directory from disk and always returns 1.
 * 
 * Parameters and key structures:
 * - wszSaveName: UTF-16 wide string naming the save slot directory.
 * - CExoBase (global g_pExoBase): holds CExoAliasList* m_pExoAliasList at +0x0c (accessed via inline GetExoAliasList()).
 * - CExoString (12 B): local sPath at [esp+0x08] and a shared 12-byte temporary return slot at [esp+0x14] for ResolveFileName; variadic CExoString::Format uses __cdecl with explicit `this`.
 * 
 * Algorithm:
 * 1. Converts wszSaveName to UTF-8 (code page 65001 / 0xfde9) via WideCharToMultiByte into a 128-byte /GS-protected buffer szSaveName and null-terminates at the returned byte length.
 * 2. Formats "SAVE:%s\\SaveImage.tga", resolves the SAVE: alias via CExoAliasList::ResolveFileName(sPath, 0xffff, 0), and deletes it with DeleteFileA.
 * 3. Repeats the format/resolve/DeleteFileA sequence for "SAVE:%s\\save.sac".
 * 4. Formats and resolves "SAVE:%s", removes the directory with RemoveDirectoryA, and returns 1.
 * 
 * Using inline CExoBase::GetExoAliasList() reproduces MSVC 7.1's exact scratch-register phase (eax/ecx/edx) across all three ResolveFileName calls, along with the 4-state C++ EH frame (states 0..3) and /GS stack cookie.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    void Format(const char* szFmt, ...);
    char* CStr();
};

class CExoAliasList {
public:
    CExoString ResolveFileName(const CExoString& sFileName, unsigned short nResType, int bSearchPath);
};

class CExoBase {
public:
    unsigned char m_pad00[0x0c];
    CExoAliasList* m_pExoAliasList;

    CExoAliasList* GetExoAliasList() {
        return m_pExoAliasList;
    }
};

extern CExoBase* g_pExoBase;

extern "C" {
    unsigned int __cdecl wcslen(const unsigned short* wszStr);
    __declspec(dllimport) int __stdcall WideCharToMultiByte(
        unsigned int CodePage,
        unsigned long dwFlags,
        const unsigned short* lpWideCharStr,
        int cchWideChar,
        char* lpMultiByteStr,
        int cbMultiByte,
        const char* lpDefaultChar,
        int* lpUsedDefaultChar
    );
    __declspec(dllimport) int __stdcall DeleteFileA(const char* lpFileName);
    __declspec(dllimport) int __stdcall RemoveDirectoryA(const char* lpPathName);
}

int __stdcall DeleteSaveGameDirectory(const unsigned short* wszSaveName) {
    CExoString sPath;
    char szSaveName[128];

    int nLen = WideCharToMultiByte(65001, 0, wszSaveName, wcslen(wszSaveName), szSaveName, 128, 0, 0);
    szSaveName[nLen] = '\0';

    sPath.Format("SAVE:%s\\SaveImage.tga", szSaveName);
    sPath = g_pExoBase->GetExoAliasList()->ResolveFileName(sPath, 0xffff, 0);
    DeleteFileA(sPath.CStr());

    sPath.Format("SAVE:%s\\save.sac", szSaveName);
    sPath = g_pExoBase->GetExoAliasList()->ResolveFileName(sPath, 0xffff, 0);
    DeleteFileA(sPath.CStr());

    sPath.Format("SAVE:%s", szSaveName);
    sPath = g_pExoBase->GetExoAliasList()->ResolveFileName(sPath, 0xffff, 0);
    RemoveDirectoryA(sPath.CStr());

    return 1;
}
