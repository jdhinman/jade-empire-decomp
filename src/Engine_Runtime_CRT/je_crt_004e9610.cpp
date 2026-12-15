// Function: je_crt_004e9610
// Address:  0x004e9610 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:46:01.635Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9610
/*
 * Notes:
 * Subsystem & Role:
 * `CGameAudioEmitter::StopAudio` is a `__thiscall` audio-lifecycle cleanup method in `Engine_Runtime_CRT.cpp` that stops an object's embedded sound player and releases its active global audio channel handle if one is currently assigned.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CGameAudioEmitter`, containing an embedded `CSoundObject m_soundObject` at offset `+0x127C` and a signed 32-bit channel handle `int32_t m_nChannelId` at offset `+0x12D8`.
 * - `g_pClientExoApp`: global `CClientExoApp*` singleton holding `CAudioChannelManager* m_pAudioChannelManager` at offset `+0xC4`.
 * 
 * Algorithm & Side Effects:
 * The method first calls `m_soundObject.Stop(1)` to halt active playback on the embedded sound object. It then tests `m_nChannelId >= 0`; if a valid channel handle is held, it calls `g_pClientExoApp->m_pAudioChannelManager->ReleaseChannel(m_nChannelId)` and resets `m_nChannelId` to `-1` (`0xFFFFFFFF`) to prevent double release.
 * 
 * Edge Cases & Codegen:
 * If `m_nChannelId < 0`, the global channel manager is not accessed and `m_nChannelId` is left unchanged. When `m_nChannelId >= 0`, `g_pClientExoApp` and its `m_pAudioChannelManager` pointer are assumed non-null. Under MSVC 7.1 `/O2`, `this` is preserved in `ESI`, the embedded member address is computed via `lea ecx, [esi+0x127C]`, and `m_nChannelId` is tested via `test eax, eax; jl` before the release call and `-1` store.
 */

#include "je_common.h"

class CSoundObject {
public:
    uint8_t m_aData[0x5C];

    void Stop(int32_t bImmediate);
};

class CAudioChannelManager {
public:
    void ReleaseChannel(int32_t nChannelId);
};

class CClientExoApp {
public:
    uint8_t m_aHeader[0xC4];
    CAudioChannelManager* m_pAudioChannelManager;
};

extern CClientExoApp* g_pClientExoApp;

class CGameAudioEmitter {
public:
    uint8_t m_aHeader[0x127C];
    CSoundObject m_soundObject;
    int32_t m_nChannelId;

    void StopAudio();
};

void CGameAudioEmitter::StopAudio() {
    m_soundObject.Stop(1);
    if (m_nChannelId >= 0) {
        g_pClientExoApp->m_pAudioChannelManager->ReleaseChannel(m_nChannelId);
        m_nChannelId = -1;
    }
}
