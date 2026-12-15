// Function: je_crt_00670660
// Address:  0x00670660 (591 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:26:36.591Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00670660
/*
 * Notes:
 * Loads and decodes an Ogg Vorbis audio file (either standalone or embedded within a packed archive sub-range) into a newly allocated 16-bit PCM buffer for Jade Empire's audio subsystem (Engine_Runtime_CRT.cpp). Called by the sound loader at 0x00670FB0.
 * 
 * Parameters & Key Structures:
 * - pszFileName (const char*, passed in EAX via internal linkage): path to the audio or container file.
 * - pWaveFormat (WAVEFORMATEX*, passed in ECX): output PCM format descriptor populated with wFormatTag=WAVE_FORMAT_PCM, nChannels, nSamplesPerSec, nAvgBytesPerSec, nBlockAlign (nChannels*2), wBitsPerSample=16, cbSize=0.
 * - pdwBufferSize, pdwDataSize (DWORD*, on stack): both receive the allocated PCM byte length.
 * - OggFileSource (20 B stack struct): holds HANDLE hFile (+0x00), dwStartOffset (+0x04), dwLength (+0x08), dwReserved (+0x0C), and dwCurrentPos (+0x10).
 * - OggVorbis_File (0x2D0 B stack struct): vorbis_info* vi sits at +0x48 (channels at +0x04, rate at +0x08).
 * 
 * Algorithm & Edge Cases:
 * Opens the file with CreateFileA(GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN). If global sub-file offset (0x00888384) is nonzero, configures packed sub-file ov_callbacks, seeks to the sub-file offset with SetFilePointer, and clears the three sub-file globals; otherwise uses raw file callbacks. Opens the stream via ov_test_callbacks and ov_test_open, computes PCM byte size as (ov_pcm_total * nAvgBytesPerSec) / nSamplesPerSec (falling back to 5 seconds of audio if non-positive or zero), allocates and zero-fills the buffer, and decodes via ov_read in a do-while loop unless null-sound mode (0x0088836C == 1) is active.
 * 
 * Compiler Notes:
 * MSVC 7.1 (/O2) assigns internal register linkage (EAX, ECX, plus two stack args) to this static __declspec(noinline) helper. Distinct close_func callbacks (merged by /OPT:ICF to 0x005A07E0) prevent hoisting mov ebx across the sub-file branch, and avoiding char arrays in OggVorbis_File omits a /GS stack cookie (exact 0x2F8 frame).
 */

#include <windows.h>
#include <stdlib.h>
#include <string.h>

struct ov_callbacks {
    size_t (*read_func)(void* ptr, size_t size, size_t nmemb, void* datasource);
    int    (*seek_func)(void* datasource, __int64 offset, int whence);
    int    (*close_func)(void* datasource);
    long   (*tell_func)(void* datasource);
};

struct vorbis_info {
    int  version;
    int  channels;
    long rate;
    long bitrate_upper;
    long bitrate_nominal;
    long bitrate_lower;
    long bitrate_window;
    void* codec_setup;
};

struct OggVorbis_File {
    DWORD pad00[0x48 / 4];
    vorbis_info* vi;
    DWORD pad4C[(0x2D0 - 0x4C) / 4];
};

struct OggFileSource {
    HANDLE hFile;
    DWORD  dwStartOffset;
    DWORD  dwLength;
    DWORD  dwReserved;
    DWORD  dwCurrentPos;
};

extern "C" {
    int     ov_test_callbacks(void* datasource, OggVorbis_File* vf, char* initial, long ibytes, ov_callbacks callbacks);
    int     ov_test_open(OggVorbis_File* vf);
    __int64 ov_pcm_total(OggVorbis_File* vf, int i);
    int     ov_clear(OggVorbis_File* vf);
    long    ov_read(OggVorbis_File* vf, char* buffer, int length, int bigendianp, int word, int sgned, int* bitstream);
}

extern size_t OggSubFileRead(void* ptr, size_t size, size_t nmemb, void* datasource);
extern int    OggSubFileSeek(void* datasource, __int64 offset, int whence);
extern int    OggSubFileClose(void* datasource);
extern long   OggSubFileTell(void* datasource);
extern size_t OggRawFileRead(void* ptr, size_t size, size_t nmemb, void* datasource);
extern int    OggRawFileSeek(void* datasource, __int64 offset, int whence);
extern int    OggRawFileClose(void* datasource);
extern long   OggRawFileTell(void* datasource);

extern DWORD g_dwOggSubFileOffset;
extern DWORD g_dwOggSubFileLength;
extern DWORD g_dwOggSubFileReserved;
extern DWORD g_dwNullSoundDriver;

static __declspec(noinline) unsigned char* LoadOggVorbisAudio(
    const char* pszFileName,
    WAVEFORMATEX* pWaveFormat,
    DWORD* pdwBufferSize,
    DWORD* pdwDataSize)
{
    HANDLE hFile = CreateFileA(
        pszFileName,
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_FLAG_SEQUENTIAL_SCAN,
        NULL);

    OggFileSource source;
    source.hFile = hFile;
    if (hFile == INVALID_HANDLE_VALUE || hFile == NULL)
    {
        return NULL;
    }

    source.dwCurrentPos = 0;

    ov_callbacks callbacks;
    if (g_dwOggSubFileOffset != 0)
    {
        source.dwStartOffset = g_dwOggSubFileOffset;
        source.dwLength = g_dwOggSubFileLength;
        source.dwReserved = g_dwOggSubFileReserved;

        callbacks.read_func = OggSubFileRead;
        callbacks.close_func = OggSubFileClose;
        callbacks.seek_func = OggSubFileSeek;
        callbacks.tell_func = OggSubFileTell;

        source.dwCurrentPos = SetFilePointer(hFile, g_dwOggSubFileOffset, NULL, FILE_BEGIN);

        g_dwOggSubFileOffset = 0;
        g_dwOggSubFileLength = 0;
        g_dwOggSubFileReserved = 0;
    }
    else
    {
        source.dwStartOffset = 0;
        source.dwLength = 0;
        source.dwReserved = 0;

        callbacks.read_func = OggRawFileRead;
        callbacks.close_func = OggRawFileClose;
        callbacks.seek_func = OggRawFileSeek;
        callbacks.tell_func = OggRawFileTell;
    }

    OggVorbis_File vf;
    if (ov_test_callbacks(&source, &vf, NULL, 0, callbacks) != 0)
    {
        CloseHandle(source.hFile);
        return NULL;
    }

    if (ov_test_open(&vf) != 0)
    {
        CloseHandle(source.hFile);
        return NULL;
    }

    vorbis_info* pInfo = vf.vi;
    pWaveFormat->wFormatTag = WAVE_FORMAT_PCM;
    pWaveFormat->nChannels = (WORD)pInfo->channels;
    pWaveFormat->wBitsPerSample = 16;
    pWaveFormat->nSamplesPerSec = pInfo->rate;
    pWaveFormat->nAvgBytesPerSec = pWaveFormat->nSamplesPerSec * pWaveFormat->nChannels * 2;
    pWaveFormat->nBlockAlign = pWaveFormat->nChannels * 2;
    pWaveFormat->cbSize = 0;

    __int64 nPcmTotal = ov_pcm_total(&vf, -1);
    DWORD dwSize;
    if (nPcmTotal > 0)
    {
        dwSize = (DWORD)((nPcmTotal * pWaveFormat->nAvgBytesPerSec) / pWaveFormat->nSamplesPerSec);
        if (dwSize == 0)
        {
            dwSize = pWaveFormat->nAvgBytesPerSec * 5;
        }
    }
    else
    {
        dwSize = pWaveFormat->nAvgBytesPerSec * 5;
    }

    *pdwBufferSize = dwSize;
    *pdwDataSize = dwSize;

    unsigned char* pBuffer = (unsigned char*)malloc(dwSize);
    if (pBuffer == NULL)
    {
        ov_clear(&vf);
        CloseHandle(source.hFile);
        return NULL;
    }

    memset(pBuffer, 0, dwSize);

    if (g_dwNullSoundDriver != 1)
    {
        DWORD dwBytesRead = 0;
        int nCurrentSection = 0;
        long nRead;
        do
        {
            if (dwBytesRead >= dwSize)
            {
                break;
            }
            nRead = ov_read(
                &vf,
                (char*)(pBuffer + dwBytesRead),
                dwSize - dwBytesRead,
                0,
                2,
                1,
                &nCurrentSection);
            dwBytesRead += nRead;
        } while (nRead != 0);
    }

    ov_clear(&vf);
    CloseHandle(source.hFile);
    return pBuffer;
}

unsigned char* __cdecl LoadSoundBufferFromOgg(
    const char* pszFileName,
    WAVEFORMATEX* pWaveFormat,
    DWORD* pdwBufferSize,
    DWORD* pdwDataSize)
{
    return LoadOggVorbisAudio(pszFileName, pWaveFormat, pdwBufferSize, pdwDataSize);
}
