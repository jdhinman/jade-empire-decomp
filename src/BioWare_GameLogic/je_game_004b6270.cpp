// Function: je_game_004b6270
// Address:  0x004b6270 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:19:49.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6270
/*
 * Notes:
 * Role & Subsystem:
 * HandleObjectSoundCallback (VA 0x004b6270, 128 bytes, BioWare_GameLogic.cpp) is a 4-argument `__cdecl` animation/render event callback that dispatches sound playback on a `CGameObject` according to an integer event code (0..3).
 * 
 * Parameters & Struct Layout (__cdecl, 4 stack args):
 * - pUnused1 ([esp+4]), pUnused2 ([esp+8]): standard callback header arguments (e.g., dispatcher object and callback type), unused here.
 * - pObject ([esp+0xC]): `CGameObject*` user-data pointer.
 *   - vtable `+0x88` (slot 34): `CSoundSource* CGameObject::GetSoundSource()`
 *   - `CGameObject::SoundSource_PlaySoundSet(int)` (inlined from `cgameobject.h` line `0x12e` / 302)
 *   - `CGameObject::TriggerSoundEvent(int)` (`0x00408a40`, `__thiscall`, 1 arg)
 * - nEventType ([esp+0x10]): integer sound event selector (0..3).
 * - Global `0x0076c588`: `CEngineGlobals*` whose `+0x08` member points to the engine debug logger (`LogAssertFailure` at `0x006531f0`).
 * 
 * Algorithm & Side Effects:
 * - `nEventType == 0`: executes inlined `CGameObject::SoundSource_PlaySoundSet(2)` — calls `GetSoundSource()`, logs an assertion message at `cgameobject.h:302` if NULL, and calls `GetSoundSource()->PlaySoundSet(2)` (`0x004e35b0`).
 * - `nEventType == 1`: calls `pObject->TriggerSoundEvent(0x11)`.
 * - `nEventType == 2`: calls `pObject->TriggerSoundEvent(0x15)`.
 * - `nEventType == 3`: calls `pObject->TriggerSoundEvent(0x0E)`.
 * - Any other value is a no-op.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 `/O2`: shrink-wraps `push esi` / `pop esi` strictly inside the `nEventType == 0` branch (leaving branches 1..3 completely register-save-free), pre-pushes argument `2` before the second virtual `GetSoundSource()` call (`push 0x2; mov ecx, esi; call [edx+0x88]; mov ecx, eax; call 0x4e35b0`), and emits inline `ret` epilogues for each branch.
 */

#include "je_common.h"

class CDebugLogger {
public:
    void LogAssertFailure(int nLine, const char* sFile, const char* sMessage);
};

struct CEngineGlobals {
    unsigned char m_pad00[0x8];
    CDebugLogger* m_pDebugLog;
};

extern CEngineGlobals* g_pEngineGlobals;

class CSoundSource {
public:
    void PlaySoundSet(int nSoundSetEntry);
};

class CGameObject {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual CSoundSource* GetSoundSource() = 0;

    void TriggerSoundEvent(int nEventId);

    inline void SoundSource_PlaySoundSet(int nSoundSetEntry) {
        if (!GetSoundSource()) {
            g_pEngineGlobals->m_pDebugLog->LogAssertFailure(
                0x12e,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::SoundSource_PlaySoundSet() Object does not have a SoundSource");
        }
        GetSoundSource()->PlaySoundSet(nSoundSetEntry);
    }
};

void __cdecl HandleObjectSoundCallback(void* pUnused1, void* pUnused2, CGameObject* pObject, int nEventType) {
    if (nEventType == 0) {
        pObject->SoundSource_PlaySoundSet(2);
    } else if (nEventType == 1) {
        pObject->TriggerSoundEvent(0x11);
    } else if (nEventType == 2) {
        pObject->TriggerSoundEvent(0x15);
    } else if (nEventType == 3) {
        pObject->TriggerSoundEvent(0xe);
    }
}
