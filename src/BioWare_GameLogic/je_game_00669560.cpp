// Function: je_game_00669560
// Address:  0x00669560 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:41:28.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00669560
/*
 * Notes:
 * CSoundManager::SetListenerPosition (BioWare_GameLogic.cpp) updates the cached 3D audio listener position and forwards the new coordinates to the low-level audio subsystem when the manager is initialized and the position has changed.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CSoundManager` instance.
 *   - `0x260` (`uint32_t m_bInitialized`): Non-zero when the audio subsystem is active; zero causes an immediate early return.
 *   - `0x268` (`Vector3 m_vListenerPosition`): Cached 12-byte 3D listener position (`x`, `y`, `z`).
 * - `vPosition` (`Vector3`, 12 bytes passed by value on stack, `ret 0xc`): New listener world position.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_bInitialized != 0`.
 * 2. Compares `m_vListenerPosition` against `vPosition` using `operator==(const Vector3&, const Vector3&)` (`0x005c2930`).
 * 3. If the vectors differ, updates `m_vListenerPosition = vPosition` and invokes `SoundAPI_SetListenerPosition(vPosition.x, vPosition.y, vPosition.z)` (`0x00674bc0`, cdecl taking three `float` parameters).
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy` `__thiscall` (`ret 0xc`), shrink-wrapping `push esi / pop esi` inside the `m_bInitialized` check and interleaving the three dword stores to `m_vListenerPosition` with the three `push` instructions for `SoundAPI_SetListenerPosition`.
 */

#include "je_common.h"

extern int32_t operator==(const Vector3& lhs, const Vector3& rhs);
extern void SoundAPI_SetListenerPosition(float x, float y, float z);

class CSoundManager {
public:
    uint8_t m_pad00[0x260];
    uint32_t m_bInitialized;
    uint32_t m_pad264;
    Vector3 m_vListenerPosition;

    void SetListenerPosition(Vector3 vPosition);
};

void CSoundManager::SetListenerPosition(Vector3 vPosition) {
    if (m_bInitialized != 0) {
        if (!(m_vListenerPosition == vPosition)) {
            m_vListenerPosition = vPosition;
            SoundAPI_SetListenerPosition(vPosition.x, vPosition.y, vPosition.z);
        }
    }
}
