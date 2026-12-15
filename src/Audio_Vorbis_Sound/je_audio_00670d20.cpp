// Function: je_audio_00670d20
// Address:  0x00670d20 (496 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:39:49.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00670d20
/*
 * Notes:
 * Clears and releases all DirectSound buffer pools and Ogg Vorbis streaming slots in the Jade Empire audio backend (ResetAudioSoundPools, __cdecl, 0 arguments, void return).
 * 
 * Global structures and pools:
 * - g_nSoundInitMode (int): when equal to 1 (initial/stub mode), skips resource teardown and only zero-initializes all three pool arrays under g_SoundLock.
 * - g_bSoundInitialized (int): early-exit guard when audio has not been initialized.
 * - g_SoundLock (CRITICAL_SECTION): protects pool teardown and zeroing via EnterCriticalSection / LeaveCriticalSection.
 * - g_SoundPoolA[256] and g_SoundPoolB[256] (SSoundPoolSlot, stride 0x328 = 808 bytes, 0x32800 bytes each): static/3D sound pools containing m_ppBuffers (+0x00) and m_nBufferCount (+0x08).
 * - g_StreamPool[256] (SStreamPoolSlot, stride 0x340 = 832 bytes, 0x34000 bytes total): streaming Ogg Vorbis pool containing m_ppBuffers (+0x00), m_nBufferCount (+0x08), m_hThread (+0x2C), m_pDecodeBuffer (+0x40), m_hFile (+0x44), and embedded OggVorbis_File m_OggFile (+0x58).
 * 
 * Algorithm and side effects:
 * 1. Under g_SoundLock, iterates through all 256 slots of g_SoundPoolA and g_SoundPoolB: for each slot with non-null m_ppBuffers, invokes IUnknown::Release() (vtable +0x08, __stdcall) twice on each non-null buffer pointer, frees m_ppBuffers, nulls the pointer, and zeroes the entire pool array with memset.
 * 2. Iterates through all 256 slots of g_StreamPool: for each active slot, frees m_pDecodeBuffer, calls ov_clear(&m_OggFile) + CloseHandle(m_hFile) if m_hFile is non-null, calls TerminateThread(m_hThread, 0) if m_hThread is non-null, releases each DirectSound buffer twice, frees m_ppBuffers, and zeroes g_StreamPool with memset.
 * 3. Releases g_SoundLock via LeaveCriticalSection.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /G7):
 * Intrinsic memset expands each pool clear to `rep stosd` (0xCA00, 0xCA00, and 0xD000 dwords). Importing CloseHandle and TerminateThread via `__declspec(dllimport)` causes MSVC to hoist both IAT pointers into callee-saved EBX and EBP before the third loop, while biasing the SStreamPoolSlot loop pointer by +0x44 (`esi` pointing at m_hFile).
 */

#include <string.h>

struct IAudioBuffer {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct SSoundPoolSlot {
    IAudioBuffer** m_ppBuffers;
    int m_nReserved04;
    int m_nBufferCount;
    unsigned char m_pad0C[0x328 - 0x0C];
};

struct SOggVorbisFile {
    unsigned char m_data[0x2E8];
};

struct SStreamPoolSlot {
    IAudioBuffer** m_ppBuffers;
    int m_nReserved04;
    int m_nBufferCount;
    unsigned char m_pad0C[0x2C - 0x0C];
    void* m_hThread;
    unsigned char m_pad30[0x40 - 0x30];
    void* m_pDecodeBuffer;
    void* m_hFile;
    unsigned char m_pad48[0x58 - 0x48];
    SOggVorbisFile m_OggFile;
};

struct SCriticalSection {
    unsigned char m_data[24];
};

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(SCriticalSection* pCS);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(SCriticalSection* pCS);
    __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
    __declspec(dllimport) int __stdcall TerminateThread(void* hThread, unsigned long dwExitCode);
    void free(void* pMem);
    int ov_clear(SOggVorbisFile* pOggFile);
}

extern int g_nSoundInitMode;
extern int g_bSoundInitialized;
extern SCriticalSection g_SoundLock;
extern SSoundPoolSlot g_SoundPoolA[256];
extern SSoundPoolSlot g_SoundPoolB[256];
extern SStreamPoolSlot g_StreamPool[256];

void ResetAudioSoundPools() {
    if (g_nSoundInitMode == 1) {
        EnterCriticalSection(&g_SoundLock);
        memset(g_SoundPoolA, 0, sizeof(g_SoundPoolA));
        memset(g_SoundPoolB, 0, sizeof(g_SoundPoolB));
        memset(g_StreamPool, 0, sizeof(g_StreamPool));
        LeaveCriticalSection(&g_SoundLock);
        return;
    }

    if (g_bSoundInitialized == 0) {
        return;
    }

    EnterCriticalSection(&g_SoundLock);

    for (int i = 0; i < 256; ++i) {
        if (g_SoundPoolA[i].m_ppBuffers != 0) {
            for (int j = 0; j < g_SoundPoolA[i].m_nBufferCount; ++j) {
                if (g_SoundPoolA[i].m_ppBuffers[j] != 0) {
                    g_SoundPoolA[i].m_ppBuffers[j]->Release();
                    g_SoundPoolA[i].m_ppBuffers[j]->Release();
                }
            }
            free(g_SoundPoolA[i].m_ppBuffers);
            g_SoundPoolA[i].m_ppBuffers = 0;
        }
    }
    memset(g_SoundPoolA, 0, sizeof(g_SoundPoolA));

    for (int i = 0; i < 256; ++i) {
        if (g_SoundPoolB[i].m_ppBuffers != 0) {
            for (int j = 0; j < g_SoundPoolB[i].m_nBufferCount; ++j) {
                if (g_SoundPoolB[i].m_ppBuffers[j] != 0) {
                    g_SoundPoolB[i].m_ppBuffers[j]->Release();
                    g_SoundPoolB[i].m_ppBuffers[j]->Release();
                }
            }
            free(g_SoundPoolB[i].m_ppBuffers);
            g_SoundPoolB[i].m_ppBuffers = 0;
        }
    }
    memset(g_SoundPoolB, 0, sizeof(g_SoundPoolB));

    for (int i = 0; i < 256; ++i) {
        if (g_StreamPool[i].m_ppBuffers != 0) {
            free(g_StreamPool[i].m_pDecodeBuffer);
            if (g_StreamPool[i].m_hFile != 0) {
                ov_clear(&g_StreamPool[i].m_OggFile);
                CloseHandle(g_StreamPool[i].m_hFile);
                g_StreamPool[i].m_hFile = 0;
            }
            if (g_StreamPool[i].m_hThread != 0) {
                TerminateThread(g_StreamPool[i].m_hThread, 0);
            }
            for (int j = 0; j < g_StreamPool[i].m_nBufferCount; ++j) {
                if (g_StreamPool[i].m_ppBuffers[j] != 0) {
                    g_StreamPool[i].m_ppBuffers[j]->Release();
                    g_StreamPool[i].m_ppBuffers[j]->Release();
                }
            }
            free(g_StreamPool[i].m_ppBuffers);
            g_StreamPool[i].m_ppBuffers = 0;
        }
    }
    memset(g_StreamPool, 0, sizeof(g_StreamPool));

    LeaveCriticalSection(&g_SoundLock);
}
