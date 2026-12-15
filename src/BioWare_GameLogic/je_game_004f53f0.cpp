// Function: je_game_004f53f0
// Address:  0x004f53f0 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:03:31.229Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f53f0
/*
 * Notes:
 * Role & Subsystem:
 * CGameWorldObject::UpdatePosition (VA 0x004f53f0, 66 bytes) is a __thiscall spatial update method in BioWare_GameLogic.cpp that delegates a position/transform update to an embedded spatial component at offset +0x40 and, if a visual representation is attached at +0x300, synchronizes the visual object's 3D position via virtual call. Callers include 0x004f7300 and 0x004f8aa0.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): pointer to CGameWorldObject:
 *   - `+0x040`: `CObjectSpatialTransform m_Transform` (embedded spatial transform; `m_vPosition` resides at +0x10 inside `m_Transform`, i.e., object offset +0x50)
 *   - `+0x300`: `IVisualObject* m_pVisualObject` (optional visual proxy whose virtual `SetPosition(Vector3)` resides at vtable offset +0x38, slot 14)
 * - `nParam` ([esp+0x4], callee-cleaned via `ret 0x4`): 32-bit parameter forwarded to `CObjectSpatialTransform::SetPositionParam` (VA 0x00418670).
 * 
 * Algorithm & Side Effects:
 * - Calls `m_Transform.SetPositionParam(nParam)` with `ecx = this + 0x40`.
 * - Tests `m_pVisualObject != NULL`; if non-null, copies the 12-byte `Vector3` at `[this+0x50..+0x58]` onto the stack (`sub esp, 0xC`) and invokes `m_pVisualObject->SetPosition(vPosition)` via vtable slot +0x38.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` saves `esi`/`edi`, keeps `this` in `esi` across the transform call, reloads `m_pVisualObject` after the call (due to aliasing), and clobbers `esi` (`add esi, 0x50`) while staging the 12-byte by-value `Vector3` argument.
 */

#include "je_common.h"

class CObjectSpatialTransform
{
public:
    unsigned char m_pad00[0x10];
    Vector3 m_vPosition;

    void SetPositionParam(int nParam);
};

class IVisualObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void SetPosition(Vector3 vPosition);
};

class CGameWorldObject
{
public:
    unsigned char m_pad00[0x40];
    CObjectSpatialTransform m_Transform;
    unsigned char m_pad5C[0x2a4];
    IVisualObject* m_pVisualObject;

    void UpdatePosition(int nParam);
};

void CGameWorldObject::UpdatePosition(int nParam)
{
    m_Transform.SetPositionParam(nParam);

    if (m_pVisualObject != 0)
    {
        m_pVisualObject->SetPosition(m_Transform.m_vPosition);
    }
}
