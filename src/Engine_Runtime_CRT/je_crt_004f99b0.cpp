// Function: je_crt_004f99b0
// Address:  0x004f99b0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:58:29.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f99b0
/*
 * Notes:
 * Subsystem: Game Object Audio / Sound Cue Playback (Engine_Runtime_CRT.cpp / cgameobject.h).
 * Role: CGameObject::StartSoundCue starts (or restarts) a game object's attached ambient/positional sound cue when audio playback is not disabled on the object.
 * 
 * Parameters & Struct Layout (__thiscall, 0 stack args):
 * - this (ECX -> ESI): CGameObject (or sound-emitting CGameObject subclass)
 *   +0x1C8: m_bPlaying (int) — set to 1 once the cue has been triggered
 *   +0x1CC: m_nSoundFlags (int) — playback flag/priority parameter forwarded to SoundSource_PlayCue
 *   +0x1D0: m_vSoundPosition (Vector3, 12 bytes) — 3D sound source cue data passed by address
 *   +0x1DC: m_SoundHandle (CSoundCueHandle, 24 bytes) — active audio cue handle
 *   +0x1F4: m_bDisabled (int) — guard flag; when non-zero, StartSoundCue returns immediately without modifying audio state.
 * 
 * Algorithm & Codegen:
 * Checks m_bDisabled (+0x1F4) against 0; if non-zero, exits immediately. Otherwise caches &m_SoundHandle (+0x1DC) in EDI, calls CSoundCueHandle::Stop(1) (0x00676460) to cleanly stop any prior instance, invokes CGameObject::SoundSource_PlayCue(&m_SoundHandle, &m_vSoundPosition, -1, m_nSoundFlags) (0x004F50D0), and sets m_bPlaying (+0x1C8) to 1. Under MSVC 7.1 (/O2), EDI is lazily pushed inside the taken branch so the early-exit path only saves ESI.
 */

#include "je_common.h"

class CSoundCueHandle {
public:
    uint8_t m_aData[0x18];

    void Stop(int bImmediate);
};

class CGameObject {
public:
    uint8_t m_aBaseData[0x1C8];
    int m_bPlaying;
    int m_nSoundFlags;
    Vector3 m_vSoundPosition;
    CSoundCueHandle m_SoundHandle;
    int m_bDisabled;

    void SoundSource_PlayCue(CSoundCueHandle* pHandle, Vector3* pPosition, int nChannel, int nFlags);
    void StartSoundCue();
};

void CGameObject::StartSoundCue() {
    if (m_bDisabled == 0) {
        m_SoundHandle.Stop(1);
        SoundSource_PlayCue(&m_SoundHandle, &m_vSoundPosition, -1, m_nSoundFlags);
        m_bPlaying = 1;
    }
}
