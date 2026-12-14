// Function: je_render_0067e780
// Address:  0x0067e780 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:44:45.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067e780
/*
 * Notes:
 * Role & Subsystem: Bink video player restore/resume method in Aurora_Renderer_D3D9.cpp (VA 0x0067E780, 46 bytes), invoked from D3D9 renderer device-recovery code at 0x00597A40. Reinitializes the D3D9 Bink playback surface and unpauses the active Bink movie stream after a pause or device reset.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, 0 stack args, void return). CBinkMoviePlayer stores an int32 active/paused state flag m_bPausedForReset at offset +0x44 and a BINK* handle pointer m_pBink at offset +0x48. The RAD Game Tools BINK struct begins with uint32 m_nWidth at +0x00 and uint32 m_nHeight at +0x04.
 * 
 * Algorithm, Side Effects & Edge Cases: Preserves ESI for `this`. Tests m_bPausedForReset (+0x44) and m_pBink (+0x48); if either is zero/null, returns immediately with no side effects. Otherwise passes m_pBink->m_nWidth and m_pBink->m_nHeight to cdecl InitBinkRenderSurface (0x0067E490) to recreate the D3D9 video surface, reloads m_pBink from [esi+0x48], and calls binkw32.dll!_BinkPause@8 (IAT 0x006E12B8) with pause=0 to resume video decoding.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 emits two guarded branches to the shared epilogue, pushes Height (ECX) then Width (EDX) for the cdecl call, interleaves `mov eax, [esi+0x48]` before `add esp, 8`, and emits an indirect IAT call `call DWORD PTR ds:[__imp__BinkPause@8]` via `__declspec(dllimport)` `__stdcall`.
 */

#include "je_common.h"

struct BINK {
    uint32_t m_nWidth;
    uint32_t m_nHeight;
};

extern "C" void InitBinkRenderSurface(uint32_t nWidth, uint32_t nHeight);
extern "C" __declspec(dllimport) int32_t __stdcall BinkPause(BINK* pBink, int32_t nPause);

class CBinkMoviePlayer {
public:
    uint8_t m_pad00[0x44];
    int32_t m_bPausedForReset;
    BINK* m_pBink;

    void ResumeAfterDeviceReset();
};

void CBinkMoviePlayer::ResumeAfterDeviceReset() {
    if (m_bPausedForReset != 0 && m_pBink != 0) {
        InitBinkRenderSurface(m_pBink->m_nWidth, m_pBink->m_nHeight);
        BinkPause(m_pBink, 0);
    }
}
