// Function: je_anim_004ff670
// Address:  0x004ff670 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:33:54.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff670
/*
 * Notes:
 * CAuroraSceneObject::SetPosition updates the 3D position vector of an underlying Aurora render object via virtual dispatch, returning 1 on success or 0 if no render object is currently attached.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CAuroraSceneObject*`, passed in `ECX`):
 *   - `+0x40` (`IAuroraRenderObject* m_pRenderObject`, 4 bytes): Pointer to the attached renderable/model interface; null-checked before dispatching.
 * - `vPosition` (`const Vector3&`, `[esp+0x4]` on entry, callee-cleaned via `ret 4`): Reference to a 12-byte three-component floating-point vector specifying the target position.
 * 
 * Algorithm & Side Effects:
 * 1. Reserves 12 bytes of local stack space (`sub esp, 0xc`) to serve as the hidden return-value storage buffer for the callee's by-value `Vector3` return.
 * 2. Tests `m_pRenderObject` (`[this+0x40]`) against null; if null, cleans up the frame and returns `0`.
 * 3. Dereferences `vPosition`, copies its 12 bytes (`x`, `y`, `z`) onto the stack (`sub esp, 0xc`) as a by-value `Vector3` argument, pushes the address of the hidden return buffer (`lea edx, [esp+0x14]; push edx`), and dispatches virtual slot 41 (`[vtable+0xa4]`) on `m_pRenderObject`.
 * 4. Discards the returned `Vector3` temporary, restores `edi`/`esi` and the 12-byte local frame, and returns `1`.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), calling a `__thiscall` virtual function that returns a 12-byte struct (`Vector3`, exceeding 8 bytes) by value passes the hidden return-storage pointer as the final stack push before `call`, and copies the 12-byte `Vector3` argument inline using three 32-bit `mov` instructions rather than `rep movsd`.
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
    virtual Vector3 SetPosition(Vector3 vPosition) = 0;
};

class CAuroraSceneObject {
public:
    unsigned char m_pad00[0x40];
    IAuroraRenderObject* m_pRenderObject;

    int SetPosition(const Vector3& vPosition);
};

int CAuroraSceneObject::SetPosition(const Vector3& vPosition) {
    if (!m_pRenderObject) {
        return 0;
    }
    m_pRenderObject->SetPosition(vPosition);
    return 1;
}
