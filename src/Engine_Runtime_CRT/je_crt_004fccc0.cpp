// Function: je_crt_004fccc0
// Address:  0x004fccc0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:05:54.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fccc0
/*
 * Notes:
 * Iterates over all active slots in an entity slot manager (`CEntitySlotManager::BroadcastStateToSlots`) and dispatches a state notification to each non-null slot's associated game entity via its secondary base sub-object at offset `+0x58`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CEntitySlotManager`, holding `int m_nSlotCount` at `+0x00`.
 * - `nStateParam` (`[esp+0x4]`): state identifier or payload value forwarded as the first argument to `CEventReceiverBase::NotifyState`.
 * - `nFilter` (`[esp+0x8]`): filter parameter passed alongside the loop index to `CEntitySlotManager::GetSlot(int nIndex, int nFilter)`.
 * - `CEntitySlot`: holds `CGameEntity* m_pEntity` at `+0x1b8`.
 * - `CGameEntity`: inherits from `CPrimaryBase` (size `0x58`) and `CEventReceiverBase` (secondary base at `+0x58`).
 * 
 * Algorithm & Edge Cases:
 * - Loops `i` from `0` while `i < m_nSlotCount`, reloading `m_nSlotCount` on each iteration in case `GetSlot` or `NotifyState` mutates the slot count.
 * - Calls `pSlot = GetSlot(i, nFilter)`; skips the slot if `pSlot == NULL`.
 * - Resolves `CEventReceiverBase* pReceiver` by adjusting `pSlot->m_pEntity` by `+0x58` when non-null (leaving `pReceiver = NULL` if `m_pEntity` is null), then invokes `pReceiver->NotifyState(nStateParam, 1, 0)`.
 * 
 * Compiler Codegen:
 * - Pre-initializing `pReceiver = 0` before checking `pSlot->m_pEntity != 0` causes MSVC 7.1 `/O2` to emit `xor ecx, ecx; test eax, eax; je +0; lea ecx, [eax+0x58]` without an extra unconditional jump.
 */

#include "je_common.h"

class CPrimaryBase {
public:
    unsigned char m_pad00[0x58];
};

class CEventReceiverBase {
public:
    void NotifyState(int nStateParam, int bActive, int bImmediate);
};

class CGameEntity : public CPrimaryBase, public CEventReceiverBase {
public:
};

class CEntitySlot {
public:
    unsigned char m_pad00[0x1b8];
    CGameEntity* m_pEntity; // +0x1b8
};

class CEntitySlotManager {
public:
    int m_nSlotCount; // +0x00

    CEntitySlot* GetSlot(int nIndex, int nFilter);
    void BroadcastStateToSlots(int nStateParam, int nFilter);
};

void CEntitySlotManager::BroadcastStateToSlots(int nStateParam, int nFilter) {
    for (int i = 0; i < m_nSlotCount; ++i) {
        CEntitySlot* pSlot = GetSlot(i, nFilter);
        if (pSlot != 0) {
            CEventReceiverBase* pReceiver = 0;
            if (pSlot->m_pEntity != 0) {
                pReceiver = pSlot->m_pEntity;
            }
            pReceiver->NotifyState(nStateParam, 1, 0);
        }
    }
}
