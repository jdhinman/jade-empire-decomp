// Function: je_audio_006776a0
// Address:  0x006776a0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:53:36.715Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006776a0
/*
 * Notes:
 * Role & Subsystem:
 * CAudioVorbisSound::UpdatePitch() (Audio_Vorbis_Sound.cpp, VA 0x006776a0, 55 bytes) updates the playback pitch parameter on an Ogg Vorbis sound instance by forwarding the global audio pitch scalar from the engine audio manager to the voice parameter setter.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CAudioVorbisSound*`): Vorbis sound instance. `+0x20` (`m_pVoiceHandle`) holds the active voice/channel handle passed to `SetVoiceParameter`.
 * - `g_pAudioManager` (global pointer at `0x0076c92c`): Audio manager singleton. `+0x2e4` (`m_fGlobalPitch`) is a 32-bit float holding the global pitch multiplier (e.g., Focus/slow-motion scaling).
 * - `CAudioString` (12 bytes: `m_sString`, `m_nLength`, `m_nPoolId`): Non-trivial string constructed from `"Pitch"` (`0x006f2424`) via `0x006534b0` and passed by value to `SetVoiceParameter` (`0x00676b00`).
 * 
 * Algorithm & Edge Cases:
 * Loads `g_pAudioManager->m_fGlobalPitch` into a local float, implicitly constructs a 12-byte `CAudioString("Pitch")` in the stack argument slot, and calls `this->SetVoiceParameter(m_pVoiceHandle, "Pitch", fPitch)`. Null checks on `m_pVoiceHandle` and audio state, as well as destruction of the by-value `CAudioString` under SEH, occur inside `SetVoiceParameter`.
 * 
 * Compiler Codegen:
 * Implicit conversion from `"Pitch"` to by-value `CAudioString` with a non-trivial destructor makes MSVC 7.1 construct the object in place (`sub esp, 0xc`), store `esp` into the hidden compiler temporary `[esp+0x14]`, and reuse the same 4-byte stack slot spilled for `fPitch` without a caller EH frame.
 */

#include "je_common.h"

struct CAudioString {
    char* m_sString;
    uint32_t m_nLength;
    int32_t m_nPoolId;

    CAudioString(const char* szText);
    ~CAudioString();
};

struct CAudioManager {
    unsigned char m_pad00[0x2e4];
    float m_fGlobalPitch;
};

extern CAudioManager* g_pAudioManager;

class CAudioVorbisSound {
public:
    unsigned char m_pad00[0x20];
    void* m_pVoiceHandle;

    void SetVoiceParameter(void* pVoice, CAudioString sParamName, float fValue);
    void UpdatePitch();
};

void CAudioVorbisSound::UpdatePitch() {
    float fPitch = g_pAudioManager->m_fGlobalPitch;
    SetVoiceParameter(m_pVoiceHandle, "Pitch", fPitch);
}
