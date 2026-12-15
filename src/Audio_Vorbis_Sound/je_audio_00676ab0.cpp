// Function: je_audio_00676ab0
// Address:  0x00676ab0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:41:09.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676ab0
/*
 * Notes:
 * Subsystem & Role:
 * Audio_Vorbis_Sound.cpp — `CSoundObject::DetachFromManager()`, which unregisters a sound object from the global sound manager, stops playback if the audio system is initialized, and clears any back-pointer handle referencing this sound.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args): `CSoundObject` instance.
 * - `+0x00`: vtable pointer; virtual slot 4 (`+0x10`) is `Stop(int bFade)`.
 * - `+0x08`: `void** m_ppOwnerHandle` — optional indirect owner pointer (back-reference to a caller's `CSoundObject*` slot) cleared on teardown to prevent dangling pointers.
 * - `g_pSoundManager` (`CSoundManager*`, global `0x76c92c`): Global audio manager holding `int m_bInitialized` at `+0x260`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `g_pSoundManager->UnregisterSound(this)` to remove the sound from the manager's active list.
 * 2. Checks `g_pSoundManager != nullptr && g_pSoundManager->m_bInitialized != 0`.
 * 3. If active, invokes virtual `Stop(0)` (slot 4, `+0x10`) to halt playback immediately without fading.
 * 4. If `m_ppOwnerHandle != nullptr`, clears `*m_ppOwnerHandle = nullptr` (when non-null) and then resets `m_ppOwnerHandle = nullptr`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 reloads `g_pSoundManager` into EAX after `UnregisterSound(this)` because the out-of-line call may mutate globals, and short-circuits both null guards directly to `pop esi / ret`.
 */

class CSoundObject;

struct CSoundManager {
    unsigned char m_pad00[0x260];
    int m_bInitialized;

    void UnregisterSound(CSoundObject* pSound);
};

extern CSoundManager* g_pSoundManager;

class CSoundObject {
public:
    unsigned char m_pad04[0x4];
    void** m_ppOwnerHandle;

    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void Stop(int bFade);

    void DetachFromManager();
};

void CSoundObject::DetachFromManager()
{
    g_pSoundManager->UnregisterSound(this);
    if (g_pSoundManager && g_pSoundManager->m_bInitialized) {
        Stop(0);
        if (m_ppOwnerHandle) {
            if (*m_ppOwnerHandle) {
                *m_ppOwnerHandle = 0;
            }
            m_ppOwnerHandle = 0;
        }
    }
}
