// Function: je_audio_00676d00
// Address:  0x00676d00 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:09:32.948Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676d00
/*
 * Notes:
 * CAudioVoice::GetChannelId (0x00676d00, 14 B) safely retrieves the channel identifier from an audio voice's optional channel-data subobject.
 * 
 * Subsystem & Role:
 * Part of the Aurora audio subsystem. Provides a null-safe getter that inspects the inner `CSoundChannelData` pointer on a `CAudioVoice` instance and returns its 32-bit channel/stream identifier, or `0` when no channel is attached.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): pointer to the `CAudioVoice` instance.
 * - `this + 0x20` (`m_pChannelData`): nullable pointer to `CSoundChannelData`.
 * - `m_pChannelData + 0x14` (`m_nChannelId`): 32-bit integer field returned when `m_pChannelData` is non-null.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pChannelData` from `[ecx + 0x20]` into `eax` and tests for null (`test eax, eax`).
 * 2. If non-null, loads `[eax + 0x14]` into `eax` and returns immediately.
 * 3. If null, clears `eax` (`xor eax, eax`) and returns `0`. Pure read-only accessor with no side effects.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a 7-instruction leaf `__thiscall` getter with an inline early `ret` on the non-null fast path and a separate `xor eax, eax; ret` null path.
 */

struct CSoundChannelData {
    unsigned char m_pad00[0x14];
    int m_nChannelId;
};

class CAudioVoice {
public:
    unsigned char m_pad00[0x20];
    CSoundChannelData* m_pChannelData;

    int GetChannelId();
};

int CAudioVoice::GetChannelId() {
    if (m_pChannelData != 0) {
        return m_pChannelData->m_nChannelId;
    }
    return 0;
}
