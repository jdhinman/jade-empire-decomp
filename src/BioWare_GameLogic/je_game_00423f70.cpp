// Function: je_game_00423f70
// Address:  0x00423f70 (1354 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:12:09.322Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423f70
/*
 * Notes:
 * BioWare Jade Empire PC save-archive unpacker UnpackSaveArchive (VA 0x00423f70, 1,354 bytes, 322 instructions, BioWare_GameLogic, called by 0x00409b00, 0x0042f560, 0x00448fc0, 0x004f3b30, 0x005579e0, 0x0055e880). Clears and prepares the `currentgame:` staging directory and extracts (or validates when bExtract == 0) all packed save-game entry files from a Jade Empire binary save archive.
 * 
 * Calling Convention & Stack Frame:
 * - __cdecl free function taking two 32-bit stack arguments: CExoString* pArchiveName ([esp+4]) and int32_t bExtract ([esp+8]); returns int32_t status code in EAX (0 = success, 1 = output file open failure, 3 = archive open/read failure, 4 = delete or write failure). Uses a 0x1C0-byte local stack frame with VC7.1 /GS security cookie (triggered by WIN32_FIND_DATAA_LOCAL.cFileName[260]) and C++ SEH unwind handler (fs:0x0) tracking sDir, sPattern, sOutPath, sFile, inFile, and outFile.
 * 
 * Struct Layouts, Globals & Callees:
 * - CExoString (12 bytes): char* m_sString (+0x00), uint32_t m_nBufferLength (+0x04), uint32_t m_nExtra (+0x08); ctor (0x00653480), dtor (0x005a1a50), operator= (0x00653700), CStr() (0x00653f10), Format (0x00653fc0).
 * - CAliasHolder* g_pAliasHolder -> CAliasManager* m_pAlias (+0x0C) -> ResolveAlias (0x0065b4c0).
 * - CExoFile (28 bytes): int32_t m_hFile (+0x04, -1 when invalid/unopened), padded with uint32_t[5] so /GS does not classify CExoFile as a char array; ctor (0x0065bbd0), Read/Write (0x0065b750).
 * - Win32 API imports: CreateDirectoryA, FindFirstFileA, FindNextFileA, FindClose, DeleteFileA; CRT operator new[] (0x006b27aa) and delete[] (0x006b2306).
 * 
 * Algorithm & Edge Cases:
 * - Resolves `currentgame:` via CAliasManager::ResolveAlias. When bExtract != 0, ensures the directory exists and deletes all non-dot entries returned by FindFirstFileA/FindNextFileA (returning 4 if DeleteFileA fails, after closing hFind). Opens the archive via CExoFile(sFile, 0xffff, g_szReadMode, 0, 0), reads uint32_t nFileCount, and for each entry reads length-prefixed filename + data buffers (allocating/freeing via new[]/delete[]), writing each file into `currentgame:` when bExtract != 0.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * - Storing the DeleteFileA return value in a local `int32_t bDel` before testing `if (!bDel)` shifts the Chaitin-Briggs graph-coloring tie-break between EBP and EDI so constant -1 (`or ebp, 0xffffffff`, used for INVALID_HANDLE_VALUE, m_hFile == -1, and EH state -1) is assigned to EBP while the non-overlapping FindClose IAT pointer and loop counter i share EDI, achieving an exact 322/322 (100.00%) instruction match.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef void* HANDLE;

struct WIN32_FIND_DATAA_LOCAL {
    uint8_t m_pad0[0x2c];
    char cFileName[260];
    uint8_t m_pad1[0x140 - 0x2c - 260];
};

extern "C" {
    __declspec(dllimport) int32_t __stdcall CreateDirectoryA(const char* lpPathName, void* lpSec);
    __declspec(dllimport) HANDLE __stdcall FindFirstFileA(const char* lpFileName, WIN32_FIND_DATAA_LOCAL* lpFindFileData);
    __declspec(dllimport) int32_t __stdcall FindNextFileA(HANDLE hFindFile, WIN32_FIND_DATAA_LOCAL* lpFindFileData);
    __declspec(dllimport) int32_t __stdcall FindClose(HANDLE hFindFile);
    __declspec(dllimport) int32_t __stdcall DeleteFileA(const char* lpFileName);
}

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    const char* CStr() const;
    static void __cdecl Format(CExoString* pOut, const char* szFmt, ...);
};

struct CAliasManager {
    CExoString ResolveAlias(const CExoString& sPath, uint32_t nType, int32_t bFlag);
};

struct CAliasHolder {
    uint8_t m_pad[0x0c];
    CAliasManager* m_pAlias;
};

extern CAliasHolder* g_pAliasHolder;
extern const char* g_szReadMode;
extern const char* g_szWriteMode;

struct CExoFile {
    uint32_t m_pad0;
    int32_t m_hFile;
    uint32_t m_pad1[5];

    CExoFile(const CExoString& sName, uint32_t nType, const char* szMode, int32_t a, int32_t b);
    ~CExoFile();
    uint32_t Read(void* pBuf, uint32_t nSize, uint32_t nCount);
    uint32_t Write(const void* pBuf, uint32_t nSize, uint32_t nCount);
};

int32_t __cdecl UnpackSaveArchive(CExoString* pArchiveName, int32_t bExtract) {
    CExoString sDir;
    CExoString sPattern;
    CExoString sOutPath;
    CExoString sFile;

    CExoString::Format(&sDir, "%s", "currentgame:");
    CAliasManager* pAlias = g_pAliasHolder->m_pAlias;
    sDir = pAlias->ResolveAlias(sDir, 0xffff, 0);

    if (bExtract != 0) {
        WIN32_FIND_DATAA_LOCAL findData;
        CreateDirectoryA(sDir.CStr(), 0);
        CExoString::Format(&sPattern, "%s%s", sDir.CStr(), "*.*");
        HANDLE hFind = FindFirstFileA(sPattern.CStr(), &findData);
        if (hFind != (HANDLE)-1) {
            do {
                if (findData.cFileName[0] != '.') {
                    CExoString::Format(&sFile, "%s%s", sDir.CStr(), findData.cFileName);
                    int32_t bDel = DeleteFileA(sFile.CStr());
                    if (!bDel) {
                        FindClose(hFind);
                        return 4;
                    }
                }
            } while (FindNextFileA(hFind, &findData));
            FindClose(hFind);
        }
    }

    CExoString::Format(&sFile, "%s", pArchiveName->CStr());
    CExoFile inFile(sFile, 0xffff, g_szReadMode, 0, 0);
    if (inFile.m_hFile == -1) {
        return 3;
    }

    uint32_t nFileCount;
    if (inFile.Read(&nFileCount, 4, 1) != 4) {
        return 3;
    }

    for (uint32_t i = 0; i < nFileCount; ++i) {
        uint32_t nLen;
        if (inFile.Read(&nLen, 4, 1) != 4) {
            return 3;
        }
        char* pNameBuf = new char[nLen];
        if (inFile.Read(pNameBuf, nLen, 1) != nLen) {
            delete[] pNameBuf;
            return 3;
        }
        CExoString::Format(&sOutPath, "%s%s", "currentgame:", pNameBuf);
        delete[] pNameBuf;

        if (inFile.Read(&nLen, 4, 1) != 4) {
            return 3;
        }
        uint8_t* pDataBuf = new uint8_t[nLen];
        if (inFile.Read(pDataBuf, nLen, 1) != nLen) {
            delete[] pDataBuf;
            return 3;
        }

        if (bExtract != 0) {
            CExoFile outFile(sOutPath, 0xffff, g_szWriteMode, 0, 0);
            if (outFile.m_hFile == -1) {
                delete[] pDataBuf;
                return 1;
            }
            if (outFile.Write(pDataBuf, nLen, 1) != nLen) {
                delete[] pDataBuf;
                return 4;
            }
        }
        delete[] pDataBuf;
    }

    return 0;
}
