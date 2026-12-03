// Function: je_game_0067e1c0
// Address:  0x0067e1c0 (594 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:09:16.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0067e1c0
/*
 * Notes:
 * Purpose: Loads a PCM RIFF/WAVE audio file from disk into a newly allocated, 4-byte-aligned memory buffer and populates the caller-provided WAVEFORMATEX header and buffer size. Signature: void* __cdecl sub_0067e1c0(char* szFileName, WAVEFORMATEX* pWaveFormat, DWORD* pOutSize). Caller je_audio_00670fb0 uses this during audio asset loading. Parameters and struct layouts: arg1 ([esp+0x04]) is the file path passed to CreateFileA (GENERIC_READ, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN) and mmioOpenA; arg2 ([esp+0x08]) is a WAVEFORMATEX* (18 bytes read via mmioRead, checked at offset +0x00 wFormatTag == WAVE_FORMAT_PCM / 1); arg3 ([esp+0x0c]) receives the 4-byte-aligned allocation size ((ckData.cksize + 3) & ~3). Internally, the 0x94-byte stack frame holds lpMsgBuf/pFileBuf spill (+0x00), pWaveData (+0x04), dwFileSizeHigh/dwAllocSize (+0x08), dwBytesRead (+0x0c), MMCKINFO ckRiff (+0x10), ckFmt (+0x24), ckData (+0x38), and MMIOINFO (+0x4c, 0x48 bytes zeroed with fccIOProc=FOURCC_MEM, cchBuffer=dwFileSize, pchBuffer=pFileBuf, adwInfo[0]=0). ABI/codegen rationale: Despite the initial ABI hint, plain ret with three stack arguments and no prior ECX read confirms __cdecl. Declaring dwAllocSize uninitialized and distinct from address-taken dwFileSizeHigh allows MSVC 7.1 to keep dwAllocSize in EBX on the allocation path while reusing the dead dwFileSizeHigh slot on failure paths via the tail trampoline. Edge cases: If CreateFileA fails, FormatMessageA/OutputDebugStringA/LocalFree log the Win32 error and return NULL without touching *pOutSize; short ReadFile reads distinguish EOF (bRead && dwBytesRead == 0) from I/O error, free the temporary buffer, close the handle, and return NULL; non-PCM WAVs (wFormatTag != 1), missing RIFF/WAVE headers, or zero-length data chunks return NULL after closing MMIO and freeing the file buffer, writing uninitialized/previous dwAllocSize to *pOutSize; when the global skip flag equals 1 (or allocation returns NULL), mmioRead of sample bytes is skipped, leaving the zero-filled buffer.
 */

#include "je_common.h"
#include <windows.h>
#include <mmsystem.h>
#include <string.h>

extern "C" void* __cdecl AllocFileBuf(unsigned int size);
extern "C" void __cdecl FreeFileBuf(void* ptr);
extern "C" void* __cdecl AllocWaveBuf(unsigned int size);
extern int g_bSkipWaveRead;

void* __cdecl sub_0067e1c0(char* szFileName, WAVEFORMATEX* pWaveFormat, DWORD* pOutSize)
{
    void* pWaveData = NULL;
    DWORD dwAllocSize;
    DWORD dwFileSizeHigh;
    DWORD dwBytesRead;
    MMCKINFO ckRiff;
    MMCKINFO ckFmt;
    MMCKINFO ckData;
    MMIOINFO mmioInfo;

    HANDLE hFile = CreateFileA(
        szFileName,
        GENERIC_READ,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_FLAG_SEQUENTIAL_SCAN,
        NULL);

    if (hFile == INVALID_HANDLE_VALUE)
    {
        LPVOID lpMsgBuf;
        FormatMessageA(
            FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            NULL,
            GetLastError(),
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (LPSTR)&lpMsgBuf,
            0,
            NULL);
        OutputDebugStringA((LPCSTR)lpMsgBuf);
        LocalFree(lpMsgBuf);
        return NULL;
    }

    DWORD dwFileSize = GetFileSize(hFile, &dwFileSizeHigh);
    void* pFileBuf = AllocFileBuf(dwFileSize);

    BOOL bRead = ReadFile(hFile, pFileBuf, dwFileSize, &dwBytesRead, NULL);
    if (dwFileSize != dwBytesRead)
    {
        if (bRead && dwBytesRead == 0)
        {
            OutputDebugStringA("Reached EOF");
        }
        else
        {
            OutputDebugStringA("ReadFile failed");
        }
        FreeFileBuf(pFileBuf);
        CloseHandle(hFile);
        return NULL;
    }

    CloseHandle(hFile);

    memset(&mmioInfo, 0, sizeof(MMIOINFO));
    mmioInfo.pchBuffer = (HPSTR)pFileBuf;
    mmioInfo.fccIOProc = FOURCC_MEM;
    mmioInfo.cchBuffer = dwFileSize;
    mmioInfo.adwInfo[0] = 0;

    HMMIO hMmio = mmioOpenA(szFileName, &mmioInfo, MMIO_READ);
    ckRiff.fccType = mmioStringToFOURCCA("WAVE", 0);

    if (hMmio == NULL)
    {
        FreeFileBuf(pFileBuf);
        return NULL;
    }

    if (mmioDescend(hMmio, &ckRiff, NULL, MMIO_FINDRIFF) == 0)
    {
        ckFmt.ckid = mmioStringToFOURCCA("fmt ", 0);
        mmioDescend(hMmio, &ckFmt, &ckRiff, MMIO_FINDCHUNK);
        mmioRead(hMmio, (HPSTR)pWaveFormat, sizeof(WAVEFORMATEX));
        mmioAscend(hMmio, &ckFmt, 0);

        if (pWaveFormat->wFormatTag == WAVE_FORMAT_PCM)
        {
            ckData.ckid = mmioStringToFOURCCA("data", 0);
            mmioDescend(hMmio, &ckData, &ckRiff, MMIO_FINDCHUNK);

            DWORD dwDataSize = ckData.cksize;
            if (dwDataSize != 0)
            {
                dwAllocSize = (dwDataSize + 3) & ~3;
                pWaveData = AllocWaveBuf(dwAllocSize);
                memset(pWaveData, 0, dwAllocSize);
                if (g_bSkipWaveRead != 1 && pWaveData != NULL)
                {
                    mmioRead(hMmio, (HPSTR)pWaveData, dwDataSize);
                }
            }
        }
    }

    mmioClose(hMmio, 0);
    *pOutSize = dwAllocSize;
    FreeFileBuf(pFileBuf);
    return pWaveData;
}
