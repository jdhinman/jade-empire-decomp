// Function: je_game_004b6730
// Address:  0x004b6730 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:34:52.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6730
/*
 * Notes:
 * Purpose: Member function of a Jade Empire game entity/creature class (BioWare_GameLogic.cpp) that updates the entity's spatial orientation/direction and synchronizes both its attached visual representation and two cached direction/facing vectors. It first calls the __cdecl render helper je_render_005c0b50(&localVec, input) to compute or convert a 12-byte Vector3 into a 0x0c-byte stack local, then applies that vector to the embedded SpatialTransform sub-object at offset +0x40 via the __thiscall method je_game_00418670. If the visual object pointer at +0x520 is non-null, it invokes virtual slot 13 (vtable offset +0x34), passing the local Vector3 by value (12 bytes pushed onto the stack via sub esp, 0xc and three 32-bit stores). Finally, it copies the 12-byte Vector3 stored at offset +0x50 (i.e. +0x10 inside the +0x40 sub-object) into two adjacent 12-byte Vector3 fields at +0x758 and +0x764.
 * 
 * Struct offsets:
 * - +0x40: SpatialTransform embedded sub-object (owns je_game_00418670)
 * - +0x50 (+0x10 inside SpatialTransform): Vector3 m_vFacing (updated by je_game_00418670)
 * - +0x520: VisualObject* m_pVisual (nullable; vtable +0x34 takes Vector3 by value)
 * - +0x758: Vector3 m_vSavedFacing1
 * - +0x764: Vector3 m_vSavedFacing2
 * 
 * ABI & codegen rationale: MSVC 7.1 (/O2 /Oy /Ob2) hoists the single stack argument load into eax before reserving the 0x0c-byte local frame, preserves esi/edi, uses __cdecl stack cleanup (add esp, 0x8) for je_render_005c0b50, passes Vector3 by value to the virtual call via 3 dword moves, and reuses lea eax, [esi+0x50] across both POD Vector3 assignments (duplicating eax to edx for the first copy and incrementing esi by 0x764 in place for the second) before returning with ret 0x4.
 * 
 * Edge cases: A null m_pVisual at +0x520 safely skips the virtual notification while still updating +0x40 and mirroring +0x50 to +0x758 and +0x764; the caller is responsible for passing a valid input argument for je_render_005c0b50.
 */

#include "je_common.h"

extern "C" void __cdecl je_render_005c0b50(Vector3* outVec, const void* input);

struct VisualObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void SetDirection(Vector3 dir) = 0;
};

struct SpatialTransform {
    uint8_t pad_00[0x10];
    Vector3 m_vFacing;

    void je_game_00418670(const Vector3* vec);
};

struct GameCreature {
    uint8_t pad_000[0x40];
    SpatialTransform m_transform;
    uint8_t pad_05C[0x520 - 0x5C];
    VisualObject* m_pVisual;
    uint8_t pad_524[0x758 - 0x524];
    Vector3 m_vSavedFacing1;
    Vector3 m_vSavedFacing2;

    void sub_004b6730(const void* input);
};

void GameCreature::sub_004b6730(const void* input) {
    Vector3 localVec;
    je_render_005c0b50(&localVec, input);
    m_transform.je_game_00418670(&localVec);
    if (m_pVisual != 0) {
        m_pVisual->SetDirection(localVec);
    }
    m_vSavedFacing1 = m_transform.m_vFacing;
    m_vSavedFacing2 = m_transform.m_vFacing;
}
