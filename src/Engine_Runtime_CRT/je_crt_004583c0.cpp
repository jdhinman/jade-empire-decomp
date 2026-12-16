// Function: je_crt_004583c0
// Address:  0x004583c0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:16:01.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004583c0
/*
 * Notes:
 * Subsystem & Purpose: CPlaceableObject::SetPosition(const Vector3& vPos) in Jade Empire BioWare_GameLogic / Engine_Runtime_CRT (VA 0x004583c0, 85 bytes, 28 instructions). Updates a world object's logical position within the currently active area via its embedded CGameObjectPositional component (+0x0c) and, if a visual Aurora model instance (`m_pModel` at +0x48) is attached, synchronizes the model's render transform with the resulting clamped/ground-adjusted position. Called by object placement and movement helpers at `0x00458e50` and `0x0045cf10`.
 * 
 * Calling Convention & Registers: __thiscall member function (this = CPlaceableObject* in ECX, preserved in ESI; 1 stack argument `const Vector3& vPos` at [esp+0x4] / [esp+0x14] after `sub esp, 0xc; push esi`, cleaned via `ret 0x4`; void return). Allocates a 12-byte (0xc) local stack frame for the temporary `Vector3` returned by value from `m_positional.GetPosition()`.
 * 
 * Struct Layouts, Offsets & Relationships:
 * - `CAppManager` (`g_pAppManager`): `CObjectStorage* m_pObjectStorage` at +0xa0; `GetActiveArea()` callee at VA `0x004246d0` returns the active `CArea*` in EAX.
 * - `CPlaceableObject`: embedded `CGameObjectPositional m_positional` at +0x0c (`Vector3 m_vPosition` at +0x04 inside `CGameObjectPositional`, i.e. +0x10 inside `CPlaceableObject`), and `CAuroraModel* m_pModel` at +0x48.
 * - `CGameObjectPositional::SetPosition(const Vector3&, CArea*)` callee at VA `0x004e27d0`.
 * - `CAuroraModel`: virtual `SetPosition(const Vector3&)` at vtable offset +0x40 (slot 16).
 * 
 * Edge Cases & Invariants: Always updates `m_positional` first using the currently active area so ground-height clamping or area-mismatch rejection inside `0x004e27d0` takes effect before forwarding `m_positional.GetPosition()` to `m_pModel`. If `m_pModel == NULL` (headless/unloaded model), skips the virtual call cleanly.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Passing the return value of `GetActiveArea()` directly as the second argument to `m_positional.SetPosition(vPos, ...)` emits the exact `mov ecx, [eax+0xa0]; call 0x004246d0; mov ecx, [esp+0x14]; push eax; push ecx; lea ecx, [esi+0xc]; call 0x004e27d0` sequence. Returning `Vector3` by value from inline `m_positional.GetPosition()` materializes the 12-byte temporary in the entry `sub esp, 0xc` frame and copies `[esi+0x10..+0x18]` via `lea edx, [esi+0x10]` and three integer movs into `[esp+0x4..0xc]` before `push edx; call [eax+0x40]`, achieving a 100% 28/28 match.
 */

#include "je_common.h"

class CArea;

class CObjectStorage {
public:
    CArea* GetActiveArea();
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CObjectStorage* m_pObjectStorage; // +0xa0
};

extern CAppManager* g_pAppManager;

class CAuroraModel {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void SetPosition(const Vector3& vPos); // +0x40 (slot 16)
};

class CGameObjectPositional {
public:
    unsigned char m_pad00[0x04];
    Vector3 m_vPosition; // +0x04 (offset +0x10 in owner)

    void SetPosition(const Vector3& vPos, CArea* pArea);
    Vector3 GetPosition() const { return m_vPosition; }
};

class CPlaceableObject {
public:
    unsigned char m_pad00[0x0c];
    CGameObjectPositional m_positional; // +0x0c
    unsigned char m_pad1C[0x2c];
    CAuroraModel* m_pModel;             // +0x48

    void SetPosition(const Vector3& vPos);
};

void CPlaceableObject::SetPosition(const Vector3& vPos) {
    m_positional.SetPosition(vPos, g_pAppManager->m_pObjectStorage->GetActiveArea());
    if (m_pModel != 0) {
        m_pModel->SetPosition(m_positional.GetPosition());
    }
}
