// Function: je_crt_004f9a00
// Address:  0x004f9a00 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:02:29.202Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9a00
/*
 * Notes:
 * Role & Subsystem:
 * CAudioVoiceController::StopVoicePlayback() (Engine_Runtime_CRT.cpp, VA 0x004f9a00, 57 bytes) stops an active voice/dialogue sound handle, clears the controller's playing flag, and conditionally constructs the resource reference `"VCO_ATO2RED"` when the transition-cue flag is set.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CAudioVoiceController*`): Voice/audio controller object.
 *   - `+0x1c8` (`m_bIsPlaying`): 32-bit playback state flag, cleared to `0`.
 *   - `+0x1dc` (`m_Sound`): Embedded `CAudioSoundHandle` member whose `Stop(int32_t)` method (`0x00676460`) is invoked with argument `1`.
 *   - `+0x238` (`m_bPlayTransitionCue`): 32-bit flag controlling whether the `"VCO_ATO2RED"` `CResRef` is constructed.
 * 
 * Algorithm & Side Effects:
 * Calls `m_Sound.Stop(1)`, tests `m_bPlayTransitionCue` while clearing `m_bIsPlaying = 0`, and if `m_bPlayTransitionCue != 0`, constructs a 16-byte stack `CExoResRef("VCO_ATO2RED")` via `0x00656c00` (string literal at `0x006f37c8`; any downstream debug/cue consumer was stripped or inlined to a no-op in the retail build).
 * 
 * Compiler Codegen:
 * MSVC 7.1 reserves a 16-byte stack frame (`sub esp, 0x10`) for the `CExoResRef` temporary, schedules `mov [esi+0x1c8], 0` and `pop esi` between `cmp [esi+0x238], 0` and `je` (preserving ZF), and omits `/GS` cookies since no raw local `char[]` buffer exists.
 */

#include "je_common.h"

struct CExoResRef {
    uint32_t m_aData[4];
    CExoResRef(const char* szName);
};

struct CAudioSoundHandle {
    void Stop(int32_t bFadeOut);
};

class CAudioVoiceController {
public:
    unsigned char m_pad00[0x1c8];
    int32_t m_bIsPlaying;
    unsigned char m_pad1cc[0x10];
    CAudioSoundHandle m_Sound;
    unsigned char m_pad1dd[0x5b];
    int32_t m_bPlayTransitionCue;

    void StopVoicePlayback();
};

void CAudioVoiceController::StopVoicePlayback() {
    m_Sound.Stop(1);
    int32_t bPlayCue = m_bPlayTransitionCue;
    m_bIsPlaying = 0;
    if (bPlayCue != 0) {
        CExoResRef resCue("VCO_ATO2RED");
    }
}
