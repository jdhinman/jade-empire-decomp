// Function: je_res_0065bbd0
// Address:  0x0065bbd0 (659 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:22:48.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065bbd0
/*
 * Notes:
 * CExoFile::CExoFile constructs a BioWare Aurora engine file wrapper (`exofile.cpp`), resolving aliased resource paths and opening the backing Win32 file handle with optional append, random/sequential hint, and asynchronous unbuffered I/O modes.
 * 
 * Parameters & Offsets:
 * - `this` (`CExoFile*` in `ecx`/`ebp`): `m_nField00` (`+0x00`), `void* m_hFile` (`+0x04`), `unsigned long m_bWriteAccess` (`+0x08`), `CExoFileAsyncData* m_pAsyncData` (`+0x0c`, `0x20` B: `+0x00=0`, `+0x04=m_nAlignedSize`, `+0x08=0`), `CExoString m_sFileName` (`+0x10`, SEH state 0).
 * - Parameters (`ret 0x14`): `const CExoString& sFileName`, `unsigned short nResType`, `unsigned long dwAccess` (`0xffffffff` enables append mode with `GENERIC_READ|GENERIC_WRITE = 0xc0000000`), `int bRandomAccess`, `int bAsync`.
 * 
 * Algorithm & Edge Cases:
 * Allocates `m_pAsyncData` when `bAsync != 0`, computes `m_bWriteAccess = dwAccess & GENERIC_WRITE (0x40000000)`, and asserts at `.\exofile.cpp:0x19c` (`"CExoFile::CExoFile() Asynchrounous write access not supported"`) returning early if both write and async are requested. Selects Win32 flags (`FILE_FLAG_OVERLAPPED|FILE_FLAG_NO_BUFFERING = 0x60000000` for async, else `0x08000000` sequential vs `0x10000000` random) and creation disposition (`OPEN_ALWAYS=4` for append, `CREATE_ALWAYS=2` for write, `OPEN_EXISTING=3` for read). Resolves `m_sFileName` via `g_pExoBase->GetAliasList()->ResolveFileName`, opens via `CreateFileA` (`FILE_SHARE_READ=1`), logs errors via `FormatMessageA`/`LocalFree`, seeks to `FILE_END` via `SetFilePointerEx` in append mode, and in async mode splits/concatenates drive+dir (`_splitpath`+`strcat`) and rounds `GetSize()` up to a `0x400`-byte sector multiple.
 * 
 * Compiler Codegen Notes:
 * `char szDrive[260]` (`MAX_PATH`) + `char szDir[256]` (`_MAX_DIR`) yields the exact `/GS`-protected `sub esp, 0x21c` frame, `GetAliasList()` matches receiver scheduling, and Win32 `union LARGE_INTEGER` matches `xor edx,edx; push edx; push edx; xor ecx,ecx; push ecx` across all 193 instructions.
 */

union LARGE_INTEGER { struct { unsigned long LowPart; long HighPart; }; __int64 QuadPart; };
extern "C" {
    __declspec(dllimport) void* __stdcall CreateFileA(
        const char* lpFileName, unsigned long dwDesiredAccess, unsigned long dwShareMode,
        void* lpSecurityAttributes, unsigned long dwCreationDisposition,
        unsigned long dwFlagsAndAttributes, void* hTemplateFile);
    __declspec(dllimport) unsigned long __stdcall GetLastError();
    __declspec(dllimport) unsigned long __stdcall FormatMessageA(
        unsigned long dwFlags, const void* lpSource, unsigned long dwMessageId,
        unsigned long dwLanguageId, char* lpBuffer, unsigned long nSize, void* Arguments);
    __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
    __declspec(dllimport) int __stdcall SetFilePointerEx(
        void* hFile, LARGE_INTEGER liDistanceToMove, LARGE_INTEGER* lpNewFilePointer, unsigned long dwMoveMethod);
    __declspec(dllimport) unsigned long __stdcall GetFileSize(
        void* hFile, unsigned long* lpFileSizeHigh);

    void __cdecl _splitpath(const char* path, char* drive, char* dir, char* fname, char* ext);
    char* __cdecl strcat(char* dst, const char* src);
    void __cdecl DebugLogPrintf(const char* szFmt, ...);
}

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    ~CExoString();

    CExoString& operator=(const CExoString& rOther);
    const char* CStr() const;
};

struct CExoAssertHandler {
    void HandleAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoAliasList {
    CExoString ResolveFileName(const CExoString& sFileName, unsigned short nResType, int bFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssertHandler* m_pAssertHandler;    // +0x08
    CExoAliasList* m_pAliasList;            // +0x0c
    CExoAliasList* GetAliasList() { return m_pAliasList; }
};

extern CExoBase* g_pExoBase;

struct CExoFileAsyncData {
    int m_nField00;                 // +0x00
    unsigned long m_nAlignedSize;   // +0x04
    int m_nField08;                 // +0x08
    unsigned char m_pad0c[0x14];    // total 0x20
};

struct CExoFile {
    int m_nField00;                 // +0x00
    void* m_hFile;                  // +0x04
    unsigned long m_bWriteAccess;   // +0x08
    CExoFileAsyncData* m_pAsyncData;// +0x0c
    CExoString m_sFileName;         // +0x10

    unsigned long GetSize() const {
        if (m_hFile == (void*)-1) {
            return (unsigned long)-1;
        }
        return GetFileSize(m_hFile, 0);
    }

    CExoFile(const CExoString& sFileName, unsigned short nResType, unsigned long dwAccess, int bRandomAccess, int bAsync);
};

CExoFile::CExoFile(const CExoString& sFileName, unsigned short nResType, unsigned long dwAccess, int bRandomAccess, int bAsync)
{
    m_nField00 = 0;
    int bAppend = 0;
    m_pAsyncData = 0;

    if (dwAccess == 0xffffffff) {
        dwAccess = 0xc0000000;
        bAppend = 1;
    }

    if (bAsync != 0) {
        m_pAsyncData = new CExoFileAsyncData;
        m_pAsyncData->m_nField08 = 0;
        m_pAsyncData->m_nField00 = 0;
    }

    m_bWriteAccess = dwAccess & 0x40000000;
    unsigned long dwFlags;
    if (m_bWriteAccess != 0) {
        if (bAsync != 0) {
            g_pExoBase->m_pAssertHandler->HandleAssert(0x19c, ".\\exofile.cpp", "CExoFile::CExoFile() Asynchrounous write access not supported");
            return;
        }
        dwFlags = bRandomAccess ? 0x08000000 : 0x10000000;
    } else if (bAsync != 0) {
        dwFlags = 0x60000000;
    } else {
        dwFlags = bRandomAccess ? 0x08000000 : 0x10000000;
    }

    unsigned long dwCreationDisposition;
    if (bAppend != 0) {
        dwCreationDisposition = 4;
    } else {
        dwCreationDisposition = (m_bWriteAccess != 0) ? 2 : 3;
    }

    m_sFileName = g_pExoBase->GetAliasList()->ResolveFileName(sFileName, nResType, 1);

    m_hFile = CreateFileA(m_sFileName.CStr(), dwAccess, 1, 0, dwCreationDisposition, dwFlags, 0);
    if (m_hFile == (void*)-1) {
        char* pMsgBuf;
        if (FormatMessageA(0x1300, 0, GetLastError(), 0x400, (char*)&pMsgBuf, 0, 0)) {
            DebugLogPrintf("CExoFile(%s): FAILED: %s\n", m_sFileName.CStr(), pMsgBuf);
            LocalFree(pMsgBuf);
        }
        return;
    }

    if (bAppend != 0) {
        LARGE_INTEGER liZero;
        liZero.QuadPart = 0;
        SetFilePointerEx(m_hFile, liZero, 0, 2);
    }

    if (bAsync != 0) {
        char szDrive[260];
        char szDir[256];
        _splitpath(m_sFileName.CStr(), szDrive, szDir, 0, 0);
        strcat(szDrive, szDir);
        m_pAsyncData->m_nAlignedSize = GetSize();
        unsigned long nRem = m_pAsyncData->m_nAlignedSize % 0x400;
        if (nRem != 0) {
            m_pAsyncData->m_nAlignedSize += (0x400 - nRem);
        }
    }
}
