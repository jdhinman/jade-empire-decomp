// Function: je_crt_004f9780
// Address:  0x004f9780 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:47:53.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9780
/*
 * Notes:
 * Role & Subsystem:
 * Transform target forwarding method in Engine_Runtime_CRT.cpp (VA 0x004F9780, 47 bytes; called from gameplay logic at VA 0x004970A0). Updates the entity's embedded transform component and optionally mirrors the same update to an attached child controller when synchronization is enabled.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` (`CGameEntityController*`) in `ECX` and one 4-byte stack parameter `const Vector3& vPosition` (`[esp+0x4]`, `ret 0x4`). Returns `void`. Key fields on `CGameEntityController`:
 * - `+0x40`: embedded `CTransformComponent m_transform`.
 * - `+0x238`: `int m_bSyncChild` flag controlling child propagation.
 * - `+0x23C`: `CChildAttachController* m_pChildController` pointer to an optional attached child.
 * 
 * Algorithm & Side Effects:
 * Unconditionally calls `m_transform.SetTargetPosition(vPosition)` (VA `0x004E2780`). Then tests whether `m_bSyncChild` (`[this+0x238]`) is non-zero and `m_pChildController` (`[this+0x23C]`) is non-null; if both conditions hold, forwards the same argument to `m_pChildController->SetTargetPosition(vPosition)` (VA `0x004AC120`).
 * 
 * Edge Cases & Invariants:
 * Safely skips child forwarding when `m_bSyncChild == 0` or `m_pChildController == NULL`.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) saves `this` in `ESI` and the parameter in `EDI`, computes `lea ecx, [esi+0x40]` for the embedded subobject call, and short-circuits both guard checks directly to the epilogue (`stack_delta = 0`).
 */

#include "je_common.h"

class CTransformComponent {
public:
    void SetTargetPosition(const Vector3& vPosition);
};

class CChildAttachController {
public:
    void SetTargetPosition(const Vector3& vPosition);
};

class CGameEntityController {
public:
    unsigned char m_pad00[0x40];
    CTransformComponent m_transform;
    unsigned char m_pad41[0x1F7];
    int m_bSyncChild;
    CChildAttachController* m_pChildController;

    void UpdateTargetPosition(const Vector3& vPosition);
};

void CGameEntityController::UpdateTargetPosition(const Vector3& vPosition)
{
    m_transform.SetTargetPosition(vPosition);
    if (m_bSyncChild != 0 && m_pChildController != 0)
    {
        m_pChildController->SetTargetPosition(vPosition);
    }
}
