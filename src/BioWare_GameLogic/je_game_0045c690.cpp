// Function: je_game_0045c690
// Address:  0x0045c690 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:57:28.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c690
/*
 * Notes:
 * CGameEventRelay::ForwardGameEvent relays a three-argument game event to the currently active game object retrieved from an attached context host.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CGameEventRelay*`, passed in ECX): game logic controller/relay holding a context-host pointer at offset `0x90`.
 * - `this + 0x90` (`CGameContextHost* m_pContextHost`): polymorphic provider whose vtable slot 10 (`+0x28`, `GetActiveObject()`) returns the target `CGameObject*`.
 * - `nEventType`, `nParam1`, `nParam2` (`uint32_t`, `[esp + 0x04]..[esp + 0x0C]`): three 32-bit arguments forwarded unchanged to `CGameObject::DispatchGameEvent` (vtable slot 91, offset `+0x16C`).
 * 
 * Algorithm and side effects:
 * 1. Checks whether `m_pContextHost` (`[ecx + 0x90]`) is null; if null, returns immediately and cleans the 12 bytes of stack arguments (`ret 0xC`).
 * 2. Loads `m_pContextHost` into `ecx` and invokes virtual slot `+0x28` (`GetActiveObject()`).
 * 3. Tests the returned `CGameObject*` pointer in `eax`; if null, returns (`ret 0xC`).
 * 4. Otherwise loads the object's vtable pointer into `edx`, sets `ecx = eax`, and tail-jumps directly to virtual slot `+0x16C` (`jmp DWORD PTR [edx + 0x16C]`), letting the callee consume the three stack arguments in place.
 * 
 * Edge cases and invariants:
 * - Both `m_pContextHost == nullptr` and `GetActiveObject() == nullptr` are safely guarded and result in a no-op return.
 * - Because the final dispatch is a tail jump, `DispatchGameEvent` must share the exact 12-byte `__thiscall` stack cleanup (`ret 0xC`).
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` emits `cmp DWORD PTR [ecx+0x90], 0` followed by a reload `mov ecx, [ecx+0x90]` on the non-null path, allocates no stack frame or callee-saved registers, and tail-call-optimizes the second virtual dispatch into `jmp DWORD PTR [edx+0x16C]` (37 bytes, 11 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CGameObject {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49();
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54();
    virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64();
    virtual void Slot65(); virtual void Slot66(); virtual void Slot67(); virtual void Slot68(); virtual void Slot69();
    virtual void Slot70(); virtual void Slot71(); virtual void Slot72(); virtual void Slot73(); virtual void Slot74();
    virtual void Slot75(); virtual void Slot76(); virtual void Slot77(); virtual void Slot78(); virtual void Slot79();
    virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83(); virtual void Slot84();
    virtual void Slot85(); virtual void Slot86(); virtual void Slot87(); virtual void Slot88(); virtual void Slot89();
    virtual void Slot90();
    virtual void DispatchGameEvent(uint32_t nEventType, uint32_t nParam1, uint32_t nParam2);
};

class CGameContextHost {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual CGameObject* GetActiveObject();
};

class CGameEventRelay {
public:
    uint8_t m_pad000[0x90];
    CGameContextHost* m_pContextHost;

    void ForwardGameEvent(uint32_t nEventType, uint32_t nParam1, uint32_t nParam2);
};

void CGameEventRelay::ForwardGameEvent(uint32_t nEventType, uint32_t nParam1, uint32_t nParam2) {
    if (m_pContextHost != 0) {
        CGameObject* pObject = m_pContextHost->GetActiveObject();
        if (pObject != 0) {
            pObject->DispatchGameEvent(nEventType, nParam1, nParam2);
        }
    }
}
