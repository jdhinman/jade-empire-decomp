// Function: je_crt_004be8a0
// Address:  0x004be8a0 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:09:32.878Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004be8a0
/*
 * Notes:
 * CCreatureObject::ResetActionMode sets the creature's action mode, stops any active visual/status effect, zeroes two cooldown counters, and clears whichever of state property 0x17 or 0x16 is currently active.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CCreatureObject*` with layout:
 *   - `+0x008`: `CObjectID m_ObjectID` (4-byte handle with `if (this != &rhs)` copy constructor)
 *   - `+0x4B4`: `int m_nActionMode`
 *   - `+0x51C`: `int m_bEffectActive`
 *   - `+0x614`: `int m_nCooldownA`
 *   - `+0x618`: `int m_nCooldownB`
 *   - `+0x678`: embedded `CStateFlags m_StateFlags` (`HasFlag(int)`)
 * - `nNewMode` (stack arg 1, `ret 0x4`): new action mode integer.
 * 
 * Algorithm and Side Effects:
 * 1. Assigns `m_nActionMode = nNewMode`.
 * 2. If `m_bEffectActive != 0`, calls `StopActiveEffect(m_ObjectID, GetActiveEffectID(), 0)` (`__cdecl`, `add esp, 0xc`) and clears `m_bEffectActive = 0`.
 * 3. Resets `m_nCooldownA = 0` and `m_nCooldownB = 0`.
 * 4. If `m_StateFlags.HasFlag(0x17)` is set, calls `SetProperty(0x17, 0.0f, -1, 2.0f)` (`0x40000000` float bits) and returns.
 * 5. Otherwise, if `m_StateFlags.HasFlag(0x16)` is set, calls `SetProperty(0x16, 0.0f, -1, 2.0f)`.
 * 
 * Compiler Notes:
 * Passing `m_ObjectID` by value to `StopActiveEffect` inlines the `CObjectID` copy constructor (`lea eax, [esi+0x8]; mov ecx, esp; cmp ecx, eax; je`) directly onto the call stack, while MSVC 7.1 `/O2` caches `&m_StateFlags` in `edi` and duplicates the `pop edi; pop esi; ret 0x4` epilogue.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID() {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
};

extern void StopActiveEffect(CObjectID objectID, int nEffectID, int nFlags);

struct CStateFlags {
    int HasFlag(int nFlag);
};

struct CCreatureObject {
    uint8_t m_pad00[0x08];
    CObjectID m_ObjectID;       // +0x08
    uint8_t m_pad0C[0x4A8];
    int m_nActionMode;          // +0x4B4
    uint8_t m_pad4B8[0x64];
    int m_bEffectActive;        // +0x51C
    uint8_t m_pad520[0xF4];
    int m_nCooldownA;           // +0x614
    int m_nCooldownB;           // +0x618
    uint8_t m_pad61C[0x5C];
    CStateFlags m_StateFlags;   // +0x678

    int GetActiveEffectID();
    void SetProperty(int nPropertyID, float fValue, int nFlags, float fDuration);
    void ResetActionMode(int nNewMode);
};

void CCreatureObject::ResetActionMode(int nNewMode) {
    m_nActionMode = nNewMode;

    if (m_bEffectActive != 0) {
        StopActiveEffect(m_ObjectID, GetActiveEffectID(), 0);
        m_bEffectActive = 0;
    }

    m_nCooldownA = 0;
    m_nCooldownB = 0;

    if (m_StateFlags.HasFlag(0x17)) {
        SetProperty(0x17, 0.0f, -1, 2.0f);
    } else if (m_StateFlags.HasFlag(0x16)) {
        SetProperty(0x16, 0.0f, -1, 2.0f);
    }
}
