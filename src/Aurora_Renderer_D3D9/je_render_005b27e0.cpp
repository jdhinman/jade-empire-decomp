// Function: je_render_005b27e0
// Address:  0x005b27e0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:05:21.822Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b27e0
/*
 * Notes:
 * CAurEffectFactory::CreateEffect (VA 0x005B27E0, 57 bytes, Aurora_Renderer_D3D9.cpp) is a factory method in the Aurora D3D9 renderer that heap-allocates a 0x54-byte `CAurEffect` render object, constructs it with `this` as its parent/factory pointer, initializes it via virtual dispatch, and returns the new instance.
 * 
 * Parameters & Types:
 * - `this` (`CAurEffectFactory*`, ECX): Factory/owner object passed to `CAurEffect::CAurEffect(CAurEffectFactory*)` (VA 0x005AC9B0).
 * - Return value (`CAurEffect*`, EAX): Newly allocated and initialized 84-byte (`0x54`) `CAurEffect` instance.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates 84 (`0x54`) bytes via global `operator new` (VA 0x006B27AA).
 * 2. If allocation succeeds (non-null), invokes `CAurEffect::CAurEffect(this)` (VA 0x005AC9B0) to construct the object; otherwise yields `NULL`.
 * 3. Invokes `pEffect->Initialize()` through virtual table slot 47 (`vtable+0xBC`) and returns `pEffect`. Note that the caller assumes allocation succeeds and does not null-guard `pEffect->Initialize()`.
 * 
 * Codegen Notes:
 * Marking `CAurEffect`'s constructor `throw()` prevents MSVC 7.1 `/EHsc` from emitting an `fs:0x0` SEH unwinding frame around `operator new`, and `/O2` tail-duplicates the `pEffect->Initialize(); return pEffect;` epilogue into both the non-null and null-allocation (`xor esi, esi`) branches.
 */

#include "je_common.h"

class CAurEffectFactory;

class CAurEffect {
public:
    CAurEffect(CAurEffectFactory* pFactory) throw();
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46();
    virtual void Initialize();

    uint8_t m_pad04[0x50];
};

class CAurEffectFactory {
public:
    CAurEffect* CreateEffect();
};

CAurEffect* CAurEffectFactory::CreateEffect() {
    CAurEffect* pEffect = new CAurEffect(this);
    pEffect->Initialize();
    return pEffect;
}
