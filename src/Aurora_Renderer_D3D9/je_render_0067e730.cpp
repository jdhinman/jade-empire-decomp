// Function: je_render_0067e730
// Address:  0x0067e730 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:28:27.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067e730
/*
 * Notes:
 * CBinkMoviePlayer::OnDeviceLost pauses active Bink video playback and releases the D3D9 COM resources used for video presentation when the Direct3D 9 device is lost (for example, during Alt-Tab or display mode reset).
 * 
 * Parameters & Struct Layout:
 * - `this` (`CBinkMoviePlayer*`, passed in `ECX`):
 *   - `+0x44` (`int m_bPlaying`): Non-zero flag indicating whether a Bink movie is currently active/playing.
 *   - `+0x48` (`HBINK m_hBink`): Opaque Bink decoder handle passed to `binkw32.dll!_BinkPause@8`.
 * - Global D3D9 COM interfaces:
 *   - `g_pBinkRenderTexture` (`IDirect3DResource9*`): Video frame texture/surface released via `IUnknown::Release` (vtable `+0x8`) and nulled.
 *   - `g_pBinkVertexBuffer` (`IDirect3DResource9*`): Secondary D3D9 presentation resource (vertex buffer / surface) released via `IUnknown::Release` (vtable `+0x8`) and nulled.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_bPlaying` (`[this+0x44]`) and `m_hBink` (`[this+0x48]`); if either is zero/null, returns immediately with no side effects.
 * 2. Calls `BinkPause(m_hBink, 1)` via the `binkw32.dll` IAT entry to pause decoding and audio playback.
 * 3. If `g_pBinkRenderTexture` is non-null, calls `Release()` and sets the global pointer to `NULL`.
 * 4. If `g_pBinkVertexBuffer` is non-null, calls `Release()` and sets the global pointer to `NULL`.
 * 
 * Edge Cases & Compiler Codegen:
 * - Safe to call when no movie is active or when either global D3D9 pointer is already null.
 * - Under MSVC .NET 2003 (`/O2 /Oy`), declaring `BinkPause` with `extern "C" __declspec(dllimport)` and `__stdcall` emits the exact indirect IAT call (`call DWORD PTR ds:<addr>`), while `IUnknown::Release()` (`__stdcall` virtual slot 2) emits `push eax; call DWORD PTR [reg+0x8]` with `ecx` for the first release and `edx` for the second.
 */

#include "je_common.h"

struct HBINK__;
typedef HBINK__* HBINK;

extern "C" __declspec(dllimport) int __stdcall BinkPause(HBINK hBink, int nPause);

class IDirect3DResource9 {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

extern IDirect3DResource9* g_pBinkRenderTexture;
extern IDirect3DResource9* g_pBinkVertexBuffer;

class CBinkMoviePlayer {
public:
    unsigned char m_pad00[0x44];
    int m_bPlaying;
    HBINK m_hBink;

    void OnDeviceLost();
};

void CBinkMoviePlayer::OnDeviceLost() {
    if (m_bPlaying && m_hBink) {
        BinkPause(m_hBink, 1);
        if (g_pBinkRenderTexture) {
            g_pBinkRenderTexture->Release();
            g_pBinkRenderTexture = 0;
        }
        if (g_pBinkVertexBuffer) {
            g_pBinkVertexBuffer->Release();
            g_pBinkVertexBuffer = 0;
        }
    }
}
