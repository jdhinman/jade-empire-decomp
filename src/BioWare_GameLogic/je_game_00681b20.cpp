// Function: je_game_00681b20
// Address:  0x00681b20 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:07:03.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681b20
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraEntity::SetPosition` (`BioWare_GameLogic.cpp`) updates an entity's stored 3D vector at offset `+0x428` and propagates the new position to an attached transform/scene interface at offset `+0x3FC` via virtual dispatch (`vtable[8]`, offset `+0x20`).
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CAuroraEntity`:
 *   - `+0x3FC`: `m_pTransformTarget` (`CAuroraTransformTarget*`), polymorphic interface whose vtable slot `8` (`+0x20`) accepts `(const Vector3*, Vector3)`.
 *   - `+0x428`: `m_vPosition` (`Vector3`: `float x, y, z`), entity world/local position vector.
 * - `vPos` (`[esp+0x4..0xC]`, `Vector3` passed by value, callee-cleaned `ret 0xc`): new 3D coordinates.
 * 
 * Algorithm & Side Effects:
 * Copies all three 32-bit components of `vPos` into `this->m_vPosition` at `+0x428`, then dispatches `m_pTransformTarget->SetPosition(&vPos, vPos)`, passing both the address of the incoming `Vector3` parameter and a by-value copy of `vPos` on the stack.
 * 
 * Edge Cases & Codegen Notes:
 * Assumes `m_pTransformTarget` is non-null. MSVC 7.1 `/O2 /Oy` loads `vPos` components into `EAX`/`EDX`/`ESI` and interleaves writing them to `this->m_vPosition` (`[EDI]`) and the 12-byte outgoing argument buffer (`[EBX]` allocated via `sub esp, 0xc`), then pushes `&vPos` (`[esp+0x1c]`) and calls `DWORD PTR [edi+0x20]`, matching all 25 instructions verbatim.
 */

#include "je_common.h"

struct CAuroraTransformTarget {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void Pad7() = 0;
    virtual void SetPosition(const Vector3* pRefPos, Vector3 vPos) = 0;
};

struct CAuroraEntity {
    uint8_t m_pad00[0x3FC];
    CAuroraTransformTarget* m_pTransformTarget;
    uint8_t m_pad400[0x28];
    Vector3 m_vPosition;

    void SetPosition(Vector3 vPos);
};

void CAuroraEntity::SetPosition(Vector3 vPos) {
    m_vPosition = vPos;
    m_pTransformTarget->SetPosition(&vPos, vPos);
}
