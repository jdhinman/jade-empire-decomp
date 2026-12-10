// Function: je_render_0055a700
// Address:  0x0055a700 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:35:56.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a700
/*
 * Notes:
 * MoviePlaybackThreadProc (`__stdcall`, `ret 0x4`) drives fullscreen movie playback and post-movie Direct3D 9 surface cleanup for a `CMoviePlaybackContext` (cancel flag `m_bCancelRequested` at `+0x10cc`, `CBinkMoviePlayer* m_pPlayer` at `+0x10dc`).
 * 
 * After an initial `PumpSystemMessages(1, 1)` call (0x004a34d0), it loops while a local `bRunning` flag remains true. Each iteration checks `m_pPlayer->IsPlaying()` (0x0067e710) and `!m_bCancelRequested`, pumps messages, ticks `g_pAppManager->m_pSoundManager` (`+0xc4` on `g_pAppManager` 0x0076c924) by `0.006f` seconds (0x00511160) if non-null, and advances playback via `AdvanceFrame()` (0x0067f160). If a frame is ready, it calls `PresentMovieSurface()` (0x005d9900) and `Sleep(6)` (IAT 0x006e10c0); otherwise it clears `bRunning`.
 * 
 * Once playback finishes or is cancelled, it closes the movie (`StopAndClose` at 0x006800f0), clears `g_pAppManager->m_bMovieActive` (`+0xebac`), saves the current BGRA clear color into a 16-byte stack struct (`GetClearColorBGRA` at 0x00559f10), sets the clear color to opaque black `(0, 0, 0, 1)` (0x00467800), invokes `g_pD3DDevice->Clear(0, 0, D3DCLEAR_TARGET, g_dwClearColor, 1.0f, g_dwClearStencil)` (vtable `+0xac`) checked via `VerifyD3DCall` (`aurrenderdx.cpp` line 89, 0x00596e00), restores `(savedColor.r, g, b, a)`, calls `EndMoviePresent()` (0x005ca1f0), and returns 0.
 * 
 * Under MSVC 7.1 `/O2`, using `bool bRunning = true; while (bRunning)` suppresses `while`-loop inversion, hoisting `push edi` (`Sleep`) to L2 and `pop edi` to epilogue L77 for an exact 81/81 match.
 */

#include "je_common.h"

struct CMovieColorBGRA {
    float b;
    float g;
    float r;
    float a;
};

class CBinkMoviePlayer {
public:
    int32_t IsPlaying();
    int32_t AdvanceFrame();
    void StopAndClose();
};

class CMoviePlaybackContext {
public:
    uint8_t m_pad00[0x10CC];
    int32_t m_bCancelRequested;
    uint8_t m_pad10D0[0x0C];
    CBinkMoviePlayer* m_pPlayer;
};

class CSoundTickManager {
public:
    void UpdateAudio(float fDeltaA, float fDeltaB);
};

struct CAppManager {
    uint8_t m_pad00[0xC4];
    CSoundTickManager* m_pSoundManager;
    uint8_t m_padC8[0xEAE4];
    int32_t m_bMovieActive;
};

class IDirect3DDevice9Stub {
public:
    virtual void __stdcall V00() = 0; virtual void __stdcall V01() = 0; virtual void __stdcall V02() = 0; virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0; virtual void __stdcall V05() = 0; virtual void __stdcall V06() = 0; virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0; virtual void __stdcall V09() = 0; virtual void __stdcall V0A() = 0; virtual void __stdcall V0B() = 0;
    virtual void __stdcall V0C() = 0; virtual void __stdcall V0D() = 0; virtual void __stdcall V0E() = 0; virtual void __stdcall V0F() = 0;
    virtual void __stdcall V10() = 0; virtual void __stdcall V11() = 0; virtual void __stdcall V12() = 0; virtual void __stdcall V13() = 0;
    virtual void __stdcall V14() = 0; virtual void __stdcall V15() = 0; virtual void __stdcall V16() = 0; virtual void __stdcall V17() = 0;
    virtual void __stdcall V18() = 0; virtual void __stdcall V19() = 0; virtual void __stdcall V1A() = 0; virtual void __stdcall V1B() = 0;
    virtual void __stdcall V1C() = 0; virtual void __stdcall V1D() = 0; virtual void __stdcall V1E() = 0; virtual void __stdcall V1F() = 0;
    virtual void __stdcall V20() = 0; virtual void __stdcall V21() = 0; virtual void __stdcall V22() = 0; virtual void __stdcall V23() = 0;
    virtual void __stdcall V24() = 0; virtual void __stdcall V25() = 0; virtual void __stdcall V26() = 0; virtual void __stdcall V27() = 0;
    virtual void __stdcall V28() = 0; virtual void __stdcall V29() = 0; virtual void __stdcall V2A() = 0;
    virtual int32_t __stdcall Clear(uint32_t nCount, const void* pRects, uint32_t dwFlags, uint32_t dwColor, float fZ, uint32_t dwStencil) = 0;
};

extern CAppManager* g_pAppManager;
extern IDirect3DDevice9Stub* g_pD3DDevice;
extern uint32_t g_dwClearColor;
extern uint32_t g_dwClearStencil;

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);
extern "C" void __cdecl PumpSystemMessages(int32_t bArg1, int32_t bArg2);
extern "C" void __cdecl PresentMovieSurface();
extern "C" void __cdecl GetClearColorBGRA(CMovieColorBGRA* pOutColor);
extern "C" void __cdecl SetClearColorRGBA(float fR, float fG, float fB, float fA);
extern "C" void __cdecl VerifyD3DCall(int32_t hr, const char* szFile, int32_t nLine);
extern "C" void __cdecl EndMoviePresent();

uint32_t __stdcall MoviePlaybackThreadProc(CMoviePlaybackContext* pContext) {
    PumpSystemMessages(1, 1);

    bool bRunning = true;
    while (bRunning) {
        if (pContext->m_pPlayer->IsPlaying() && !pContext->m_bCancelRequested) {
            PumpSystemMessages(1, 1);
            if (g_pAppManager->m_pSoundManager) {
                g_pAppManager->m_pSoundManager->UpdateAudio(0.006f, 0.006f);
            }
            if (pContext->m_pPlayer->AdvanceFrame()) {
                PresentMovieSurface();
                Sleep(6);
            } else {
                bRunning = false;
            }
        } else {
            bRunning = false;
        }
    }

    pContext->m_pPlayer->StopAndClose();
    g_pAppManager->m_bMovieActive = 0;

    CMovieColorBGRA savedColor;
    GetClearColorBGRA(&savedColor);
    SetClearColorRGBA(0.0f, 0.0f, 0.0f, 1.0f);

    int32_t hr = g_pD3DDevice->Clear(0, 0, 1, g_dwClearColor, 1.0f, g_dwClearStencil);
    VerifyD3DCall(hr, "c:\\backup\\bioware\\jadepc\\aurora\\aurrenderdx.cpp", 89);

    SetClearColorRGBA(savedColor.r, savedColor.g, savedColor.b, savedColor.a);
    EndMoviePresent();
    return 0;
}
