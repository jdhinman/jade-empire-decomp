// Function: je_crt_004ffa20
// Address:  0x004ffa20 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:26:05.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffa20
/*
 * Notes:
 * CAuroraSceneLight::SetIntensity updates the stored intensity/scalar parameter on a scene light wrapper object and immediately forwards the cached RGB color vector and new scalar value to the underlying render object via virtual dispatch.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CAuroraSceneLight*`, passed in `ECX`):
 *   - `+0x34` (`Vector3 m_vColor`, 12 bytes): Cached three-component floating-point vector copied by value onto the stack for the render-object call.
 *   - `+0x40` (`IAuroraRenderObject* m_pRenderObject`, 4 bytes): Pointer to the underlying renderable/light interface; null-checked before mutating state.
 *   - `+0x44` (`float m_fIntensity`, 4 bytes): Cached scalar intensity parameter updated from `fIntensity`.
 * - `fIntensity` (`float`, `[esp+0x4]` on entry, callee-cleaned via `ret 4`): New scalar intensity value applied to both the wrapper object and the render backend.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pRenderObject` (`[this+0x40]`) and tests for null. If null, returns `0` without modifying `m_fIntensity`.
 * 2. Stores `fIntensity` into `m_fIntensity` (`[this+0x44]`).
 * 3. Dispatches virtual slot 68 (`[vtable+0x110]`) on `m_pRenderObject`, passing `m_vColor` by value (12-byte stack copy via `sub esp, 0xc`), `fIntensity`, and literal `1` (`bImmediate`).
 * 4. Returns `1` indicating the update was propagated to the render object.
 * 
 * Edge Cases & Compiler Codegen:
 * - Safe no-op returning `0` when detached from a render object (`m_pRenderObject == nullptr`).
 * - Under MSVC .NET 2003 (`/O2 /Oy`), passing `fIntensity` as a `float` causes the compiler to load `[esp+0xc]` twice (into `esi` for the stack `push` and into `edx` for the `m_fIntensity` store) and inline the 12-byte `Vector3` by-value copy using three 32-bit `mov` instructions rather than `rep movsd`.
 */

#include "je_common.h"

class IAuroraRenderObject {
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
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void SetColorAndIntensity(Vector3 vColor, float fIntensity, int bImmediate) = 0;
};

class CAuroraSceneLight {
public:
    unsigned char m_pad00[0x34];
    Vector3 m_vColor;
    IAuroraRenderObject* m_pRenderObject;
    float m_fIntensity;

    int SetIntensity(float fIntensity);
};

int CAuroraSceneLight::SetIntensity(float fIntensity) {
    if (!m_pRenderObject) {
        return 0;
    }
    m_fIntensity = fIntensity;
    m_pRenderObject->SetColorAndIntensity(m_vColor, fIntensity, 1);
    return 1;
}
