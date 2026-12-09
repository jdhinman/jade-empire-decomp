// Function: je_game_0067e670
// Address:  0x0067e670 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:10:30.094Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0067e670
/*
 * Notes:
 * Stops an active Bink full-motion video playback session (`CBinkMoviePlayer::StopMovie`, 0x0067e670), restoring engine audio volume and playback, closing the Bink decoder handle, releasing the two global Direct3D movie surfaces, and re-enabling normal renderer presentation. Called from movie playback completion and abort handlers (0x0067f060, 0x0067f320).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CBinkMoviePlayer`.
 *   - `+0x44`: `int m_bPlaying` (non-zero while a movie is playing).
 *   - `+0x48`: `void* m_pBinkHandle` (`HBINK` handle passed to `binkw32.dll!_BinkClose@4`).
 * - Globals: `g_pSoundSystem` (`0x0076c92c`), `g_pClientApp` (`0x0076c924`, `CInputSystem*` at `+0xc4`), `g_pMovieSurfaceA` (`0x008885a4`), and `g_pMovieSurfaceB` (`0x008885a8`).
 * 
 * Algorithm and side effects:
 * - Sets sound volume scale to `0.9f` (`0x3f666666`, 0x006695b0), calls `ResumeAudio()` (0x00669d70), and sleeps `100` ms via `KERNEL32.dll!Sleep`.
 * - If both `m_pBinkHandle` and `m_bPlaying` are non-zero: clears buffered input via `g_pClientApp->m_pInput->ClearInputState()` (0x00511370), calls `BinkClose(m_pBinkHandle)`, releases and nulls `g_pMovieSurfaceA` and `g_pMovieSurfaceB` via COM `Release()` (vtable `+0x08`), zeroes `m_pBinkHandle` and `m_bPlaying`, calls `SetRendererPresentEnabled(1)` (0x005d2ab0), and returns `1`.
 * - Otherwise calls `SetRendererPresentEnabled(1)` and returns `0`.
 * 
 * Compiler codegen notes:
 * - Zero is hoisted into `edi` (`xor edi, edi`) and shared across all null checks and field clears; `0.9f` is pushed directly as `0x3f666666` with zero local stack frame.
 */

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) void __stdcall BinkClose(void* pBink);

struct IUnknownSurface {
    virtual long __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

struct CSoundSystem {
    void SetVolumeScale(float fVolume);
    void ResumeAudio();
};

struct CInputSystem {
    void ClearInputState();
};

struct CClientApp {
    unsigned char m_pad00[0xc4];
    CInputSystem* m_pInput;
};

extern CSoundSystem* g_pSoundSystem;
extern CClientApp* g_pClientApp;
extern IUnknownSurface* g_pMovieSurfaceA;
extern IUnknownSurface* g_pMovieSurfaceB;
extern void SetRendererPresentEnabled(int bEnabled);

class CBinkMoviePlayer {
public:
    unsigned char m_pad00[0x44];
    int m_bPlaying;
    void* m_pBinkHandle;

    int StopMovie();
};

int CBinkMoviePlayer::StopMovie() {
    g_pSoundSystem->SetVolumeScale(0.9f);
    g_pSoundSystem->ResumeAudio();
    Sleep(100);

    if (m_pBinkHandle && m_bPlaying) {
        g_pClientApp->m_pInput->ClearInputState();
        BinkClose(m_pBinkHandle);
        if (g_pMovieSurfaceA) {
            g_pMovieSurfaceA->Release();
            g_pMovieSurfaceA = 0;
        }
        if (g_pMovieSurfaceB) {
            g_pMovieSurfaceB->Release();
            g_pMovieSurfaceB = 0;
        }
        m_pBinkHandle = 0;
        m_bPlaying = 0;
        SetRendererPresentEnabled(1);
        return 1;
    }

    SetRendererPresentEnabled(1);
    return 0;
}
