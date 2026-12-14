// Function: je_audio_006765a0
// Address:  0x006765a0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:38.921Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006765a0
/*
 * Notes:
 * Subsystem & Role:
 * Audio stream controller pause helper CAudioStreamController::PauseStream in Audio_Vorbis_Sound.cpp. Marks the stream as paused (+0x14 = 1) when currently playing (+0x10 != 0) and deactivates the underlying channel via SetChannelActive(0) (0x00676460) if active (+0x18 != 0).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CAudioStreamController* containing:
 *   - +0x10: int m_bPlaying.
 *   - +0x14: int m_bPaused (set to 1 if m_bPlaying != 0).
 *   - +0x18: int m_bChannelActive (triggers SetChannelActive(0) if non-zero).
 * 
 * Algorithm & Side Effects:
 * 1. If m_bPlaying != 0, sets m_bPaused = 1.
 * 2. If m_bChannelActive != 0, calls SetChannelActive(0) on this and returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 8 instructions of the MSVC 7.1 /O2 zero-frame __thiscall method cleanly with zero stack delta.
 */

class CAudioStreamController {
public:
    unsigned char m_pad00[0x10];
    int m_bPlaying;
    int m_bPaused;
    int m_bChannelActive;

    void SetChannelActive(int bActive);
    void PauseStream();
};

void CAudioStreamController::PauseStream() {
    if (m_bPlaying != 0) {
        m_bPaused = 1;
    }
    if (m_bChannelActive != 0) {
        SetChannelActive(0);
    }
}
