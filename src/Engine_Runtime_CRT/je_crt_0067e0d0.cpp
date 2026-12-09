// Function: je_crt_0067e0d0
// Address:  0x0067e0d0 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:34:11.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0067e0d0
/*
 * Notes:
 * Opens a RIFF WAVE audio file using the Win32 Multimedia I/O (WinMM) API (Engine_Runtime_CRT.cpp / audio loader), parses its 'fmt ' chunk into a caller-provided WAVEFORMATEX struct, validates PCM format, locates the 'data' chunk, and outputs the 4-byte-aligned payload length.
 * 
 * Parameters (__cdecl):
 * - szFileName (LPSTR, [esp+0x44]): path to the .wav file.
 * - pWaveFmt (WAVEFORMATEX*, [esp+0x48]): output buffer receiving the 18-byte (0x12) WAVEFORMATEX header.
 * - pOutDataSize (DWORD*, [esp+0x4c]): receives the aligned data chunk size.
 * - Returns: open HMMIO handle positioned at the start of the 'data' chunk, or NULL on failure.
 * 
 * Algorithm and Side Effects:
 * - Calls mmioOpenA(szFileName, NULL, MMIO_ALLOCBUF) and converts "WAVE" via mmioStringToFOURCCA before testing hmmio == NULL.
 * - Descends into the RIFF/WAVE container via mmioDescend(..., MMIO_FINDRIFF). If successful, descends into the "fmt " chunk (MMIO_FINDCHUNK), reads sizeof(WAVEFORMATEX) (18 bytes) via mmioRead, and ascends via mmioAscend.
 * - Checks pWaveFmt->wFormatTag == WAVE_FORMAT_PCM (1). If PCM, descends into the "data" chunk.
 * - If ckData.cksize != 0, rounds it up to a 4-byte boundary via (ckData.cksize + 3) & ~3 into a local DWORD nDataSize; otherwise leaves nDataSize uninitialized (original behavior), stores *pOutDataSize = nDataSize, and returns hmmio.
 * 
 * Compiler Codegen Notes:
 * - Declaring DWORD nDataSize followed by three 20-byte MMCKINFO structs (ckRiff, ckFmt, ckData) produces the exact 0x40-byte frame, while nesting mmioDescend == 0 and wFormatTag == WAVE_FORMAT_PCM lets both failure paths share the tail return 0 and reuses EAX == 0 for push eax on mmioStringToFOURCCA("fmt ", 0).
 */

#include <windows.h>
#include <mmsystem.h>

HMMIO OpenWaveFile(LPSTR szFileName, WAVEFORMATEX* pWaveFmt, DWORD* pOutDataSize)
{
    DWORD nDataSize;
    MMCKINFO ckRiff;
    MMCKINFO ckFmt;
    MMCKINFO ckData;

    HMMIO hmmio = mmioOpenA(szFileName, 0, MMIO_ALLOCBUF);
    ckRiff.fccType = mmioStringToFOURCCA("WAVE", 0);
    if (hmmio == 0) {
        return 0;
    }

    if (mmioDescend(hmmio, &ckRiff, 0, MMIO_FINDRIFF) == 0) {
        ckFmt.ckid = mmioStringToFOURCCA("fmt ", 0);
        mmioDescend(hmmio, &ckFmt, &ckRiff, MMIO_FINDCHUNK);
        mmioRead(hmmio, (HPSTR)pWaveFmt, sizeof(WAVEFORMATEX));
        mmioAscend(hmmio, &ckFmt, 0);

        if (pWaveFmt->wFormatTag == WAVE_FORMAT_PCM) {
            ckData.ckid = mmioStringToFOURCCA("data", 0);
            mmioDescend(hmmio, &ckData, &ckRiff, MMIO_FINDCHUNK);

            if (ckData.cksize != 0) {
                nDataSize = (ckData.cksize + 3) & ~3;
            }
            *pOutDataSize = nDataSize;
            return hmmio;
        }
    }

    return 0;
}
