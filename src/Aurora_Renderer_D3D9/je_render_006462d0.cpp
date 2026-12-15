// Function: je_render_006462d0
// Address:  0x006462d0 (358 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:16:13.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006462d0
/*
 * Notes:
 * Role & Subsystem:
 * QueueAsyncFileRead is the Win32 overlapped asynchronous file-streaming dispatch routine in Aurora_Renderer_D3D9.cpp. It issues unbuffered sector-aligned asynchronous disk reads via ReadFileEx for streaming engine assets (such as textures, models, or audio/resource chunks).
 * 
 * Parameters & Struct Layout:
 * - nFileId ([esp+0x2c]): Numeric file identifier used to look up cached handles in g_fileHandleMap (std::map<uint32_t, HANDLE>) or resolve a path via GetFilePathForId.
 * - ppBuffer ([esp+0x30]): Output pointer receiving the malloc-allocated sector-aligned read buffer.
 * - nReadSize ([esp+0x34]): Requested read length in bytes, clamped/aligned against g_nSectorSize (default 0x400 = 1024 B).
 * - nFileOffset ([esp+0x38]): Byte offset in the source file; its remainder modulo g_nSectorSize is stored in pRequest->m_nOffsetRem0 (+0x10) when pRequest->m_nBufferIndex (+0x20) == 0, or m_nOffsetRem1 (+0x14) otherwise.
 * - pRequest ([esp+0x3c]): CAsyncReadRequest* context attached to OVERLAPPED::hEvent (+0x10) for AsyncReadCompletionRoutine.
 * 
 * Algorithm & Side Effects:
 * 1. Aligns nReadSize to g_nSectorSize, records the unaligned offset remainder in pRequest, and allocates *ppBuffer via malloc.
 * 2. Searches g_fileHandleMap for an already-open HANDLE; if missing, resolves the path into a local CExoStringEx (protected by SEH), opens the file with CreateFileA (GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, FILE_FLAG_NO_BUFFERING | FILE_FLAG_OVERLAPPED), and marks bCloseHandle = 1.
 * 3. Allocates a 20-byte OVERLAPPED struct, sets hEvent = pRequest and Offset = (nFileOffset / g_nSectorSize) * g_nSectorSize, and calls ReadFileEx. On failure (!= 1), calls GetLastError(); on success, increments g_nPendingAsyncReads.
 * 4. Closes the temporary file handle via CloseHandle if bCloseHandle == 1.
 * 
 * Compiler Notes:
 * MSVC 7.1 /O2 /EHsc reuses parameter slots for bCloseHandle and the map iterator, and schedules the 12-byte local CExoStringEx destructor with SEH state -1 before jumping to the ReadFileEx dispatch path.
 */

#include <windows.h>
#include <stdlib.h>
#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    ~CExoStringEx();
    const char* CStr() const;
};

struct CFileHandleNode {
    CFileHandleNode* m_pLeft;
    CFileHandleNode* m_pParent;
    CFileHandleNode* m_pRight;
    uint32_t m_nKey;
    HANDLE m_hFile;
};

struct CFileHandleIterator {
    CFileHandleNode* m_pNode;
};

struct CFileHandleMap {
    void* m_pAlloc;
    CFileHandleNode* m_pHead;
    uint32_t m_nSize;

    CFileHandleIterator find(const uint32_t& nFileId);
};

struct CAsyncReadRequest {
    unsigned char m_pad00[0x10];
    uint32_t m_nOffsetRem0;
    uint32_t m_nOffsetRem1;
    unsigned char m_pad18[0x8];
    uint32_t m_nBufferIndex;
};

extern uint32_t g_nSectorSize;
extern CFileHandleMap g_fileHandleMap;
extern int g_nPendingAsyncReads;

CExoStringEx GetFilePathForId(uint32_t nFileId);
VOID CALLBACK AsyncReadCompletionRoutine(DWORD dwErrorCode, DWORD dwNumberOfBytesTransfered, LPOVERLAPPED lpOverlapped);

void QueueAsyncFileRead(uint32_t nFileId, void** ppBuffer, uint32_t nReadSize, uint32_t nFileOffset, CAsyncReadRequest* pRequest) {
    uint32_t nAlignedSize = nReadSize;
    if (nReadSize < g_nSectorSize) {
        nAlignedSize = g_nSectorSize;
    } else if ((nReadSize % g_nSectorSize) != 0) {
        nAlignedSize = (nReadSize / g_nSectorSize) * g_nSectorSize;
    }

    uint32_t nOffsetRem = nFileOffset % g_nSectorSize;
    if (pRequest->m_nBufferIndex == 0) {
        pRequest->m_nOffsetRem0 = nOffsetRem;
    } else {
        pRequest->m_nOffsetRem1 = nOffsetRem;
    }

    *ppBuffer = malloc(nAlignedSize);

    int bCloseHandle = 0;
    HANDLE hFile;
    CFileHandleIterator it = g_fileHandleMap.find(nFileId);
    if (it.m_pNode == g_fileHandleMap.m_pHead) {
        CExoStringEx sFilePath = GetFilePathForId(nFileId);
        hFile = CreateFileA(
            sFilePath.CStr(),
            GENERIC_READ,
            FILE_SHARE_READ,
            NULL,
            OPEN_EXISTING,
            FILE_FLAG_NO_BUFFERING | FILE_FLAG_OVERLAPPED,
            NULL);
        if (hFile == INVALID_HANDLE_VALUE) {
            sFilePath.CStr();
        }
        bCloseHandle = 1;
    } else {
        hFile = it.m_pNode->m_hFile;
    }

    OVERLAPPED* pOverlapped = (OVERLAPPED*)malloc(sizeof(OVERLAPPED));
    pOverlapped->hEvent = (HANDLE)pRequest;
    pOverlapped->Offset = (nFileOffset / g_nSectorSize) * g_nSectorSize;
    pOverlapped->OffsetHigh = 0;
    pOverlapped->Internal = 0;
    pOverlapped->InternalHigh = 0;

    if (ReadFileEx(hFile, *ppBuffer, nAlignedSize, pOverlapped, AsyncReadCompletionRoutine) != 1) {
        GetLastError();
    } else {
        g_nPendingAsyncReads++;
    }

    if (bCloseHandle == 1) {
        CloseHandle(hFile);
    }
}
