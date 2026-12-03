// Function: je_anim_004ec500
// Address:  0x004ec500 (280 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:51:46.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ec500
/*
 * Notes:
 * ### Overview
 * `sub_004ec500` (`CSkeletonCtrl::SetSlotState`) updates the active byte state of one of 13 slots (`0..12`) in an array of `0x8C`-byte slot descriptors located at offset `0xA40`, updates the associated actor, and broadcasts a `0x58`-byte UI/game notification event (`0x181D`).
 * 
 * ### Behavior
 * 1. **Validation:** Returns immediately if `nSlot < 0 || nSlot >= 13`, or if `m_slots[nSlot].m_bState` already equals `(uint8_t)bState`.
 * 2. **Actor Update:** Writes the new state byte and resolves `CActor* pActor = GetActor(nSlot)` (`sub_004e8220`). If `pActor` is null, returns. If `pActor->m_n588 == 0`, calls `sub_004ebfd0(nSlot, pActor, nArg3)` and `sub_0043f7d0(nSlot, 0)`; otherwise calls `sub_0043f7d0(nSlot, 1)`.
 * 3. **Event Dispatch:** Constructs a `0x58`-byte `CEvent58` (`sub_00518800`), sets `m_p18 = pActor`, `m_f04 = 2.0f`, `m_f08 = 0.0f`, `m_f0C = 1.5f`, calls `SetType(0x181d)` (`sub_005186d0`), sets `m_n14 = 1`, and sends it through a stack-allocated polymorphic `CSender` (`sub_005198f0`).
 * 
 * ### Modding Notes
 * - Event type `0x181D` carries timing/blend parameters `2.0f`, `0.0f`, and `1.5f` alongside the target actor pointer at `+0x18`.
 */

#include "je_common.h"

struct CActor {
    uint8_t m_pad00[0x588];
    int32_t m_n588;
    int32_t GetState588() const { return m_n588; }
};

struct CSlot8C {
    uint8_t m_bState;
    uint8_t m_pad01[0x8b];
};

struct CEvent58 {
    int32_t m_n00;
    float m_f04;
    float m_f08;
    float m_f0C;
    int32_t m_n10;
    int32_t m_n14;
    CActor* m_p18;
    int32_t m_pad1C[15];

    CEvent58();
    ~CEvent58();
    void SetType(int32_t nType);
};

class CSender {
public:
    CSender() {}
    virtual ~CSender() {}
    void Send(CEvent58* pEvent);
};

class CSkeletonCtrl {
public:
    uint8_t m_pad00[0xa40];
    CSlot8C m_slots[13];

    CActor* GetActor(int32_t nSlot);
    void Func38(int32_t nSlot, CActor* pActor, int32_t nArg3);
    void Func44(int32_t nSlot, int32_t nFlag);
    void SetSlotState(int32_t nSlot, int32_t bState, int32_t nArg3);
};

void CSkeletonCtrl::SetSlotState(int32_t nSlot, int32_t bState, int32_t nArg3) {
    if (nSlot < 0 || nSlot >= 13) {
        return;
    }
    if (m_slots[nSlot].m_bState == (uint8_t)bState) {
        return;
    }
    m_slots[nSlot].m_bState = (uint8_t)bState;
    CActor* pActor = GetActor(nSlot);
    if (!pActor) {
        return;
    }
    if (pActor->GetState588() == 0) {
        Func38(nSlot, pActor, nArg3);
        Func44(nSlot, 0);
    } else {
        Func44(nSlot, 1);
    }
    CEvent58 event;
    event.m_p18 = pActor;
    event.m_f04 = 2.0f;
    event.m_f08 = 0.0f;
    event.m_f0C = 1.5f;
    event.SetType(0x181d);
    event.m_n14 = 1;
    CSender sender;
    sender.Send(&event);
}
