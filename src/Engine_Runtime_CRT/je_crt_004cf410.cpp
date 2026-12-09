// Function: je_crt_004cf410
// Address:  0x004cf410 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:34:59.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cf410
/*
 * Notes:
 * Role / Subsystem:
 * `CSWSCreature::BindCombatAnimEvents` registers a creature's combat animation-event hooks on its active model animation controller after calling its base object event binder (`0x004B67C0`). It is invoked during creature initialization and model-swap paths (`0x0042BA90`, `0x004D0430`, `0x004D07B0`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CSWSCreature` (0 stack arguments, `__thiscall`).
 * - Virtual method `GetModel()` at vtable offset `+0xCC` returns the creature's `CModelInstance*`, whose virtual method at `+0x0C` takes channel mask `0xFF` and returns `CAnimEventController*`.
 * - `CAnimEventController::RegisterEventCallback` at vtable offset `+0x64` accepts `(AnimEventCallback, const char* szEventName, void* pUserData, float fPriority, int32_t bEnabled)` and returns an integer registration handle.
 * - Stored callback handles on `CSWSCreature`:
 *   - `+0x35C`: wildcard `"*"` callback (`0x004B6C40`)
 *   - `+0x360`: `"Cast"` callback (`0x004CF250`)
 *   - `+0x364`: `"HitOn"` callback (`0x004BBD90`)
 *   - `+0x368`: `"HitOff"` callback (`0x004BBE30`)
 *   - `+0x36C`: `"slam"` callback (`0x004C9430`)
 *   - `+0x370`: `"slamfx"` callback (`0x004BBF70`)
 * - `+0x640`: `m_bAnimEventsBound` set to `1` immediately after registering the wildcard callback.
 * 
 * Algorithm & Compiler Codegen:
 * All six callbacks register with `this` as user data, priority `10.0f` (`0x41200000`), and enabled flag `1`. MSVC 7.1 `/O2` saves `this` in `esi` and the controller pointer in `edi`, alternates vtable loads between `eax` and `edx`, and schedules the `m_nWildcardEventId` and `m_bAnimEventsBound` stores between the stack pushes of the `"Cast"` registration call, matching all 70 instructions with zero stack delta.
 */

#include "je_common.h"

struct CAnimEventData;
typedef void (*AnimEventCallback)(void* pUserData, CAnimEventData* pEvent);

struct CAnimEventController {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5C();
    virtual void Pad60();
    virtual uint32_t RegisterEventCallback(
        AnimEventCallback pCallback,
        const char* szEventName,
        void* pUserData,
        float fPriority,
        int32_t bEnabled);
};

struct CModelInstance {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual CAnimEventController* GetAnimEventController(uint32_t nChannelMask);
};

struct CGameObjectBase {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5C();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6C();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7C();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8C();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9C();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAC();
    virtual void PadB0();
    virtual void PadB4();
    virtual void PadB8();
    virtual void PadBC();
    virtual void PadC0();
    virtual void PadC4();
    virtual void PadC8();
    virtual CModelInstance* GetModel();

    void BindBaseAnimEvents();
};

extern void OnWildcardAnimEvent(void* pUserData, CAnimEventData* pEvent);
extern void OnCastAnimEvent(void* pUserData, CAnimEventData* pEvent);
extern void OnHitOnAnimEvent(void* pUserData, CAnimEventData* pEvent);
extern void OnHitOffAnimEvent(void* pUserData, CAnimEventData* pEvent);
extern void OnSlamAnimEvent(void* pUserData, CAnimEventData* pEvent);
extern void OnSlamFxAnimEvent(void* pUserData, CAnimEventData* pEvent);

struct CSWSCreature : public CGameObjectBase {
    uint8_t m_pad04[0x358];
    uint32_t m_nWildcardEventId;
    uint32_t m_nCastEventId;
    uint32_t m_nHitOnEventId;
    uint32_t m_nHitOffEventId;
    uint32_t m_nSlamEventId;
    uint32_t m_nSlamFxEventId;
    uint8_t m_pad374[0x2CC];
    uint32_t m_bAnimEventsBound;

    void BindCombatAnimEvents();
};

void CSWSCreature::BindCombatAnimEvents() {
    BindBaseAnimEvents();
    CAnimEventController* pController = GetModel()->GetAnimEventController(0xFF);
    m_nWildcardEventId = pController->RegisterEventCallback(OnWildcardAnimEvent, "*", this, 10.0f, 1);
    m_bAnimEventsBound = 1;
    m_nCastEventId = pController->RegisterEventCallback(OnCastAnimEvent, "Cast", this, 10.0f, 1);
    m_nHitOnEventId = pController->RegisterEventCallback(OnHitOnAnimEvent, "HitOn", this, 10.0f, 1);
    m_nHitOffEventId = pController->RegisterEventCallback(OnHitOffAnimEvent, "HitOff", this, 10.0f, 1);
    m_nSlamEventId = pController->RegisterEventCallback(OnSlamAnimEvent, "slam", this, 10.0f, 1);
    m_nSlamFxEventId = pController->RegisterEventCallback(OnSlamFxAnimEvent, "slamfx", this, 10.0f, 1);
}
