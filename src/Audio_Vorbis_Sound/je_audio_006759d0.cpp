// Function: je_audio_006759d0
// Address:  0x006759d0 (633 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:09.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006759d0
/*
 * Notes:
 * Purpose: Initializes the DirectSound8 audio backend, critical section, sound-buffer pools, primary 3D sound buffer, and IDirectSound3DListener state in Audio_Vorbis_Sound.cpp. Calling convention and ABI: __cdecl free function taking (void *hwnd, bool bExclusive), allocating a 0x24-byte local frame for DSBUFFERDESC (36 bytes) and preserving EDI across inline rep stosd zero-initializations. Struct layouts and COM vtable offsets: DSCAPS is 0x60 bytes (dwSize=0x60); DSBUFFERDESC is 0x24 bytes (dwSize=0x24, dwFlags=0x91 = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D | DSBCAPS_CTRLVOLUME); DS3DLISTENER is 0x40 bytes (dwSize=0x40, vPosition at +0x04, flDistanceFactor at +0x34 set to 1.0f). COM calls use IDirectSound8::CreateSoundBuffer (vtable+0x0c), GetCaps (+0x10), SetCooperativeLevel (+0x18, level 3 DSSCL_EXCLUSIVE if bExclusive else 1 DSSCL_NORMAL), GetSpeakerConfig (+0x20); IDirectSoundBuffer::QueryInterface (+0x00) and Play (+0x30 with DSBPLAY_LOOPING=1); IDirectSound3DListener::GetAllParameters (+0x0c) and SetAllParameters (+0x28 with DS3D_IMMEDIATE=0). Codegen rationale: Under MSVC .NET 2003 with /GS, storing GUID::Data4 as uint8_t[8] inside the stack-allocated DSBUFFERDESC triggers buffer-security cookie instrumentation (+4 bytes frame size) and causes MSVC to tail-merge the final error-reporting branches into the __security_check_cookie epilogue. Representing the 8-byte Data4 tail as two uint32_t fields avoids the /GS char-array heuristic, reproducing the exact 0x24 frame, parameter stack offsets ([esp+0x30]), and unmerged epilogues. Edge cases: When g_nAudioDisabled == 1, DirectSound creation and primary buffer setup are skipped while InitializeCriticalSection and the three global pools (0xca00, 0xca00, and 0xd000 dwords) are still initialized. Non-zero HRESULTs are logged via je_crt_0067def0 with source line numbers 0x3e1..0x458; CreateSoundBuffer checks hr >= 0 (SUCCEEDED) and skips Play/Listener setup on negative HRESULT.
 */

#include "je_common.h"
#include <string.h>

struct GUID_t {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint32_t Data4_lo;
    uint32_t Data4_hi;
};

struct DSCAPS_t {
    uint32_t dwSize;
    uint32_t dwFields[23];
};

struct DSBUFFERDESC_t {
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwBufferBytes;
    uint32_t dwReserved;
    void *lpwfxFormat;
    GUID_t guid3DAlgorithm;
};

struct DS3DLISTENER_t {
    uint32_t dwSize;
    Vector3 vPosition;
    Vector3 vVelocity;
    Vector3 vOrientFront;
    Vector3 vOrientTop;
    float flDistanceFactor;
    float flRolloffFactor;
    float flDopplerFactor;
};

struct IDirectSoundBuffer_t {
    virtual int32_t __stdcall QueryInterface(const GUID_t *riid, void **ppvObj) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int32_t __stdcall GetCaps(void *pDSBufferCaps) = 0;
    virtual int32_t __stdcall GetCurrentPosition(uint32_t *pdwCurrentPlayCursor, uint32_t *pdwCurrentWriteCursor) = 0;
    virtual int32_t __stdcall GetFormat(void *pwfxFormat, uint32_t dwSizeAllocated, uint32_t *pdwSizeWritten) = 0;
    virtual int32_t __stdcall GetVolume(int32_t *plVolume) = 0;
    virtual int32_t __stdcall GetPan(int32_t *plPan) = 0;
    virtual int32_t __stdcall GetFrequency(uint32_t *pdwFrequency) = 0;
    virtual int32_t __stdcall GetStatus(uint32_t *pdwStatus) = 0;
    virtual int32_t __stdcall Initialize(void *pDirectSound, const DSBUFFERDESC_t *pcDSBufferDesc) = 0;
    virtual int32_t __stdcall Lock(uint32_t dwOffset, uint32_t dwBytes, void **ppvAudioPtr1, uint32_t *pdwAudioBytes1, void **ppvAudioPtr2, uint32_t *pdwAudioBytes2, uint32_t dwFlags) = 0;
    virtual int32_t __stdcall Play(uint32_t dwReserved1, uint32_t dwPriority, uint32_t dwFlags) = 0;
};

struct IDirectSound3DListener_t {
    virtual int32_t __stdcall QueryInterface(const GUID_t *riid, void **ppvObj) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int32_t __stdcall GetAllParameters(DS3DLISTENER_t *pListener) = 0;
    virtual int32_t __stdcall GetDistanceFactor(float *pflDistanceFactor) = 0;
    virtual int32_t __stdcall GetDopplerFactor(float *pflDopplerFactor) = 0;
    virtual int32_t __stdcall GetOrientation(Vector3 *pvOrientFront, Vector3 *pvOrientTop) = 0;
    virtual int32_t __stdcall GetPosition(Vector3 *pvPosition) = 0;
    virtual int32_t __stdcall GetRolloffFactor(float *pflRolloffFactor) = 0;
    virtual int32_t __stdcall GetVelocity(Vector3 *pvVelocity) = 0;
    virtual int32_t __stdcall SetAllParameters(const DS3DLISTENER_t *pcListener, uint32_t dwApply) = 0;
};

struct IDirectSound8_t {
    virtual int32_t __stdcall QueryInterface(const GUID_t *riid, void **ppvObj) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int32_t __stdcall CreateSoundBuffer(const DSBUFFERDESC_t *pcDSBufferDesc, IDirectSoundBuffer_t **ppDSBuffer, void *pUnkOuter) = 0;
    virtual int32_t __stdcall GetCaps(DSCAPS_t *pDSCaps) = 0;
    virtual int32_t __stdcall DuplicateSoundBuffer(IDirectSoundBuffer_t *pDSBufferOriginal, IDirectSoundBuffer_t **ppDSBufferDuplicate) = 0;
    virtual int32_t __stdcall SetCooperativeLevel(void *hwnd, uint32_t dwLevel) = 0;
    virtual int32_t __stdcall Compact() = 0;
    virtual int32_t __stdcall GetSpeakerConfig(uint32_t *pdwSpeakerConfig) = 0;
};

extern "C" int32_t __stdcall DirectSoundCreate8(const GUID_t *pcGuidDevice, IDirectSound8_t **ppDS8, void *pUnkOuter);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void *lpCriticalSection);
extern "C" void __cdecl je_crt_0067def0(int32_t hr, const char *file, int32_t line);

extern int32_t g_nAudioDisabled;
extern IDirectSound8_t *g_pDirectSound;
extern IDirectSoundBuffer_t *g_pPrimaryBuffer;
extern IDirectSound3DListener_t *g_pListener;
extern GUID_t g_guidDefaultPlayback;
extern GUID_t g_iidDirectSound3DListener;
extern DSCAPS_t g_dsCaps;
extern uint32_t g_dwSpeakerConfig;
extern uint8_t g_audioCriticalSection[24];
extern uint32_t g_soundPoolA[0xca00];
extern uint32_t g_soundPoolB[0xca00];
extern uint32_t g_soundPoolC[0xd000];
extern DS3DLISTENER_t g_listenerParams;

void __cdecl sub_006759d0(void *hwnd, bool bExclusive) {
    g_pDirectSound = 0;
    g_pPrimaryBuffer = 0;
    if (g_nAudioDisabled != 1) {
        int32_t hr = DirectSoundCreate8(&g_guidDefaultPlayback, &g_pDirectSound, 0);
        if (hr != 0) {
            je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x3e1);
        }
        memset(&g_dsCaps, 0, sizeof(g_dsCaps));
        g_dsCaps.dwSize = sizeof(g_dsCaps);
        hr = g_pDirectSound->GetCaps(&g_dsCaps);
        if (hr != 0) {
            je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x3e7);
        }
        hr = g_pDirectSound->GetSpeakerConfig(&g_dwSpeakerConfig);
        if (hr != 0) {
            je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x3ea);
        }
        hr = g_pDirectSound->SetCooperativeLevel(hwnd, bExclusive ? 3 : 1);
        if (hr != 0) {
            je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x3ed);
        }
    }
    InitializeCriticalSection(g_audioCriticalSection);
    memset(g_soundPoolA, 0, sizeof(g_soundPoolA));
    memset(g_soundPoolB, 0, sizeof(g_soundPoolB));
    memset(g_soundPoolC, 0, sizeof(g_soundPoolC));
    if (g_nAudioDisabled != 1) {
        DSBUFFERDESC_t dsbd;
        memset(&dsbd, 0, sizeof(dsbd));
        dsbd.dwSize = sizeof(dsbd);
        dsbd.dwFlags = 0x91;
        int32_t hr = g_pDirectSound->CreateSoundBuffer(&dsbd, &g_pPrimaryBuffer, 0);
        if (hr >= 0) {
            hr = g_pPrimaryBuffer->Play(0, 0, 1);
            if (hr != 0) {
                je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x409);
            }
            hr = g_pPrimaryBuffer->QueryInterface(&g_iidDirectSound3DListener, (void **)&g_pListener);
            if (hr != 0) {
                je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x40e);
            }
            memset(&g_listenerParams, 0, sizeof(g_listenerParams));
            g_listenerParams.dwSize = sizeof(g_listenerParams);
            hr = g_pListener->GetAllParameters(&g_listenerParams);
            if (hr != 0) {
                je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x414);
            }
            g_listenerParams.flDistanceFactor = 1.0f;
            g_listenerParams.vPosition.x = 0.0f;
            g_listenerParams.vPosition.y = 0.0f;
            g_listenerParams.vPosition.z = 0.0f;
            hr = g_pListener->SetAllParameters(&g_listenerParams, 0);
            if (hr != 0) {
                je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x421);
            }
        } else {
            je_crt_0067def0(hr, "Audio_Vorbis_Sound.cpp", 0x458);
        }
    }
}
