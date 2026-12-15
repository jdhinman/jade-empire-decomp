// Function: je_audio_00674bc0
// Address:  0x00674bc0 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:32:53.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00674bc0
/*
 * Notes:
 * SoundSetListenerPosition updates the 3D position of the DirectSound3D listener (IDirectSound3DListener) from SoundAPI.cpp.
 * 
 * Parameters and globals:
 * - x, y, z (float, __cdecl): new 3D listener coordinates in world space.
 * - g_bSoundDisabled (int): global audio-disable flag; when equal to 1, the function returns immediately.
 * - g_pDSListener (IDirectSound3DListener*): active DirectSound3D listener COM interface (uses __stdcall vtable slots +0x0c GetAllParameters and +0x28 SetAllParameters).
 * - g_dsListenerParams (DS3DListenerParams, 64 bytes / 0x40): global DS3DLISTENER buffer with dwSize at +0x00 and vPosition (x, y, z) at +0x04, +0x08, +0x0c.
 * 
 * Algorithm and side effects:
 * 1. Returns early if g_bSoundDisabled == 1 or g_pDSListener == NULL.
 * 2. Zero-initializes g_dsListenerParams via memset (64 bytes, 16 DWORDs via rep stosd) and sets dwSize = 0x40.
 * 3. Queries current listener state with g_pDSListener->GetAllParameters(&g_dsListenerParams); if the returned HRESULT is non-zero, logs it via ReportDirectSoundError(hr, ".\\SoundAPI.cpp", 6700).
 * 4. Overwrites g_dsListenerParams.vPosition with (x, y, z) and applies immediately via SetAllParameters(&g_dsListenerParams, DS3D_IMMEDIATE).
 * 5. If SetAllParameters fails, invokes ReportDirectSoundError(hr, ".\\SoundAPI.cpp", 6711) as a __cdecl sibling tail call, reusing the three incoming stack argument slots [esp+0x4..0xc].
 */

#include "je_common.h"
#include <string.h>

struct DS3DListenerParams {
    uint32_t dwSize;
    Vector3 vPosition;
    Vector3 vVelocity;
    Vector3 vOrientFront;
    Vector3 vOrientTop;
    float flDistanceFactor;
    float flRolloffFactor;
    float flDopplerFactor;
};

struct IDirectSound3DListenerVtbl;

struct IDirectSound3DListener {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetAllParameters(DS3DListenerParams* pListener) = 0;
    virtual long __stdcall GetDistanceFactor(float* pflDistanceFactor) = 0;
    virtual long __stdcall GetDopplerFactor(float* pflDopplerFactor) = 0;
    virtual long __stdcall GetOrientation(Vector3* pvOrientFront, Vector3* pvOrientTop) = 0;
    virtual long __stdcall GetPosition(Vector3* pvPosition) = 0;
    virtual long __stdcall GetRolloffFactor(float* pflRolloffFactor) = 0;
    virtual long __stdcall GetVelocity(Vector3* pvVelocity) = 0;
    virtual long __stdcall SetAllParameters(const DS3DListenerParams* pcListener, uint32_t dwApply) = 0;
};

extern int g_bSoundDisabled;
extern IDirectSound3DListener* g_pDSListener;
extern DS3DListenerParams g_dsListenerParams;

void __cdecl ReportDirectSoundError(long hr, const char* szFile, int nLine);

void __cdecl SoundSetListenerPosition(float x, float y, float z) {
    if (g_bSoundDisabled == 1) {
        return;
    }

    if (g_pDSListener != 0) {
        memset(&g_dsListenerParams, 0, sizeof(DS3DListenerParams));
        g_dsListenerParams.dwSize = sizeof(DS3DListenerParams);

        long hr = g_pDSListener->GetAllParameters(&g_dsListenerParams);
        if (hr != 0) {
            ReportDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1a2c);
        }

        g_dsListenerParams.vPosition.x = x;
        g_dsListenerParams.vPosition.y = y;
        g_dsListenerParams.vPosition.z = z;

        hr = g_pDSListener->SetAllParameters(&g_dsListenerParams, 0);
        if (hr != 0) {
            ReportDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1a37);
        }
    }
}
