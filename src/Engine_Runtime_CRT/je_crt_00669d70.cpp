// Function: je_crt_00669d70
// Address:  0x00669d70 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:04:18.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00669d70
/*
 * Notes:
 * CMovieAudioController::UpdateCountdown advances per-frame fade and cooldown tick counters for the active audio stream controller, flushing and stopping playback when the fade countdown reaches zero.
 * 
 * Key fields on CMovieAudioController: m_bActive (+0x260), m_nFadeCountdown (+0x2FC), m_nCooldownTicks (+0x304), and m_bPaused (+0x340).
 * 
 * Algorithm: executes only when m_bActive is non-zero and m_bPaused is zero. First decrements m_nFadeCountdown and clamps negative values back to 0. When m_nFadeCountdown equals zero, it invokes FlushAudioTick() twice and calls StopStreamState(0) via cdecl. Finally, if m_nCooldownTicks is positive, it decrements m_nCooldownTicks by one.
 * 
 * Under MSVC 7.1 /O2, checking m_nFadeCountdown < 0 directly after --m_nFadeCountdown emits add [esi+0x2fc], -1 / jns without reloading, and loading m_nCooldownTicks into eax for test/jle/add -1 matches all 23 instructions with zero stack delta.
 */

extern "C" void FlushAudioTick();
extern "C" void StopStreamState(int nMode);

class CMovieAudioController {
public:
    int m_nPad0[152];
    int m_bActive;
    int m_nPad264[38];
    int m_nFadeCountdown;
    int m_nPad300;
    int m_nCooldownTicks;
    int m_nPad308[14];
    int m_bPaused;

    void UpdateCountdown();
};

void CMovieAudioController::UpdateCountdown() {
    if (m_bActive != 0 && m_bPaused == 0) {
        --m_nFadeCountdown;
        if (m_nFadeCountdown < 0) {
            m_nFadeCountdown = 0;
        }
        if (m_nFadeCountdown == 0) {
            FlushAudioTick();
            FlushAudioTick();
            StopStreamState(0);
        }
        if (m_nCooldownTicks > 0) {
            --m_nCooldownTicks;
        }
    }
}
