// Function: je_render_00645c00
// Address:  0x00645c00 (820 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:11:22.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645c00
/*
 * Notes:
 * Subsystem & Role:
 * PreloadPackFiles() opens and caches Win32 unbuffered/overlapped file handles for every indexed pack-file pair registered in the Aurora resource/streaming pack table, warming each file's final 1 KB sector via asynchronous ReadFileEx I/O (Aurora_Renderer_D3D9 / asset I/O subsystem).
 * 
 * Globals & Key Struct Layout:
 * - `g_fileHandleMap` (std::map<const char*, HANDLE>): Dinkumware MSVC 7.1 RB-tree map (head pointer at +0x4, size at +0x8) mapping pack filename pointers to opened Win32 HANDLEs.
 * - `g_pPackFileMap` (std::map<int, SPackFilePair>*): pointer to an integer-keyed RB-tree map whose value is SPackFilePair { const char* m_szFirstFile; const char* m_szSecondFile; } (stored at node offset +0x10).
 * - `OVERLAPPED` (20 bytes): Win32 async I/O descriptor; AsyncReadCompletionRoutine sets lpOverlapped->hEvent = (HANDLE)1 (offset +0x10) when the APC completes.
 * - `CExoString` (12 bytes): returned by value from BuildPackFilePath(const char*) via hidden sret pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Clears g_fileHandleMap (erasing the RB-tree root and resetting head links and size to 0).
 * 2. Iterates uint8_t nIndex = 0, 1, ... looking up nIndex in g_pPackFileMap (via inline GetPackFilePair) until lookup returns null.
 * 3. For each pair, builds the full path for m_szFirstFile and then reassigns sPath for m_szSecondFile. For each file:
 *    - Opens with CreateFileA(GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, FILE_FLAG_NO_BUFFERING | FILE_FLAG_OVERLAPPED).
 *    - On success (hFile != INVALID_HANDLE_VALUE), queries GetFileSize, copies a 3-char prefix into a local 4-byte buffer, allocates a 0x400-byte read buffer via malloc, configures OVERLAPPED with Offset aligned down to a 1024-byte boundary (((nFileSize - 1) / 1024) * 1024), and invokes ReadFileEx with AsyncReadCompletionRoutine.
 *    - If ReadFileEx returns 0, calls GetLastError(); otherwise spins in alertable SleepEx(1000, TRUE) until ov.hEvent != 0. Frees the buffer and inserts (szFile, hFile) into g_fileHandleMap.
 *    - If CreateFileA fails, evaluates sPath.CStr() (residual logging expression).
 * 
 * Compiler Codegen Notes:
 * Using real MSVC 7.1 <map> produces the exact same-TU RB-tree clear/find/insert calls, 8-byte stack alignment (`and esp, 0xfffffff8`), and 0x6c-byte frame with shared slot reuse across find/insert/malloc temporaries. Writing `((nFileSize - 1) / 1024) * 1024` preserves `shr 0xa; shl 0xa` (whereas shift-then-shift folds to `and 0xfffffc00`), and capturing ReadFileEx's return value in a local `int` compared `== 0` emits `cmp eax, ebx` instead of `test eax, eax`, achieving a 100% exact 242-instruction match.
 */

#include <stdlib.h>
#include <string.h>
#include <map>

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef void* HANDLE;

struct OVERLAPPED {
    uint32_t Internal;
    uint32_t InternalHigh;
    uint32_t Offset;
    uint32_t OffsetHigh;
    HANDLE hEvent;
};

typedef void (__stdcall *LPOVERLAPPED_COMPLETION_ROUTINE)(uint32_t dwErrorCode, uint32_t dwNumberOfBytesTransfered, OVERLAPPED* lpOverlapped);

extern "C" {
__declspec(dllimport) HANDLE __stdcall CreateFileA(const char* lpFileName, uint32_t dwDesiredAccess, uint32_t dwShareMode, void* lpSecurityAttributes, uint32_t dwCreationDisposition, uint32_t dwFlagsAndAttributes, HANDLE hTemplateFile);
__declspec(dllimport) uint32_t __stdcall GetFileSize(HANDLE hFile, uint32_t* lpFileSizeHigh);
__declspec(dllimport) int __stdcall ReadFileEx(HANDLE hFile, void* lpBuffer, uint32_t nNumberOfBytesToRead, OVERLAPPED* lpOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
__declspec(dllimport) uint32_t __stdcall GetLastError();
__declspec(dllimport) uint32_t __stdcall SleepEx(uint32_t dwMilliseconds, int bAlertable);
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

struct SPackFilePair {
    const char* m_szFirstFile;
    const char* m_szSecondFile;
};

typedef std::map<const char*, HANDLE> CFileHandleMap;
typedef std::map<int, SPackFilePair> CPackFileMap;

extern CFileHandleMap g_fileHandleMap;
extern CPackFileMap* g_pPackFileMap;

extern CExoString BuildPackFilePath(const char* szFileName);
extern void __stdcall AsyncReadCompletionRoutine(uint32_t dwErrorCode, uint32_t dwBytesTransferred, OVERLAPPED* lpOverlapped);

static inline SPackFilePair* GetPackFilePair(uint8_t nIndex) {
    CPackFileMap* pMap = g_pPackFileMap;
    if (pMap != 0) {
        CPackFileMap::iterator it = pMap->find((int)nIndex);
        if (it != pMap->end()) {
            return &it->second;
        }
    }
    return 0;
}

void PreloadPackFiles() {
    g_fileHandleMap.clear();

    uint8_t nIndex = 0;
    SPackFilePair* pPair = GetPackFilePair(nIndex);
    while (pPair != 0) {
        CExoString sPath = BuildPackFilePath(pPair->m_szFirstFile);

        HANDLE hFile = CreateFileA(sPath.CStr(), 0x80000000, 1, 0, 3, 0x60000000, 0);
        if (hFile != (HANDLE)-1) {
            uint32_t nFileSize = GetFileSize(hFile, 0);
            char szPrefix[4];
            strncpy(szPrefix, pPair->m_szFirstFile, 3);
            szPrefix[3] = '\0';

            void* pBuffer = malloc(0x400);
            OVERLAPPED ov;
            ov.hEvent = 0;
            ov.Internal = 0;
            ov.InternalHigh = 0;
            ov.Offset = ((nFileSize - 1) / 1024) * 1024;
            ov.OffsetHigh = 0;

            int bOk = ReadFileEx(hFile, pBuffer, 0x400, &ov, AsyncReadCompletionRoutine);
            if (bOk == 0) {
                GetLastError();
            } else {
                while (ov.hEvent == 0) {
                    SleepEx(1000, 1);
                }
            }

            free(pBuffer);
            g_fileHandleMap.insert(CFileHandleMap::value_type(pPair->m_szFirstFile, hFile));
        } else {
            sPath.CStr();
        }

        sPath = BuildPackFilePath(pPair->m_szSecondFile);
        HANDLE hFile2 = CreateFileA(sPath.CStr(), 0x80000000, 1, 0, 3, 0x60000000, 0);
        if (hFile2 != (HANDLE)-1) {
            uint32_t nFileSize2 = GetFileSize(hFile2, 0);
            char szPrefix2[4];
            strncpy(szPrefix2, pPair->m_szSecondFile, 3);
            szPrefix2[3] = '\0';

            void* pBuffer2 = malloc(0x400);
            OVERLAPPED ov2;
            ov2.hEvent = 0;
            ov2.Internal = 0;
            ov2.InternalHigh = 0;
            ov2.Offset = ((nFileSize2 - 1) / 1024) * 1024;
            ov2.OffsetHigh = 0;

            int bOk2 = ReadFileEx(hFile2, pBuffer2, 0x400, &ov2, AsyncReadCompletionRoutine);
            if (bOk2 == 0) {
                GetLastError();
            } else {
                while (ov2.hEvent == 0) {
                    SleepEx(1000, 1);
                }
            }

            free(pBuffer2);
            g_fileHandleMap.insert(CFileHandleMap::value_type(pPair->m_szSecondFile, hFile2));
        } else {
            sPath.CStr();
        }

        nIndex++;
        pPair = GetPackFilePair(nIndex);
    }
}
