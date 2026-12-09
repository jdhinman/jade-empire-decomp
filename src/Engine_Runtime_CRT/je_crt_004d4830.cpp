// Function: je_crt_004d4830
// Address:  0x004d4830 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:00:27.882Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d4830
/*
 * Notes:
 * CPlaceableMover::SnapToGround sets the object's planar `(x, y)` coordinates, queries the current area's walkmesh height to compute `z`, and synchronizes the attached visual model's position and orientation if present.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CPlaceableMover*` with layout:
 *   - `+0x00`: `Vector3 m_vPosition` (12 bytes)
 *   - `+0x3C`: `Vector3 m_vOrientation` (12 bytes)
 *   - `+0x64`: `CVisualModel* m_pModel` (virtual `SetOrientation(Vector3)` at `+0x38` / slot 14, `SetPosition(Vector3, int)` at `+0x3C` / slot 15)
 * - `vPos` (stack args 1..3, 12 bytes by value, `ret 0xc`): desired world coordinates (`z` is ignored and recomputed).
 * - `g_pGameApp`: global application singleton holding `CObjectManager* m_pObjectManager` (`+0xA0`) with `GetCurrentArea()`.
 * 
 * Algorithm and Side Effects:
 * 1. Copies `m_vPosition.x = vPos.x`, `m_vPosition.y = vPos.y`, and resets `m_vPosition.z = 0.0f`.
 * 2. Retrieves `pArea = g_pGameApp->m_pObjectManager->GetCurrentArea()`. If non-null, calls `pArea->ComputeWalkmeshHeight(m_vPosition, 0, 0)` and stores the returned x87 `float` into `m_vPosition.z` (`fstp DWORD PTR [esi+0x8]`).
 * 3. If `m_pModel != 0`, invokes `m_pModel->SetPosition(m_vPosition, 1)` followed by `m_pModel->SetOrientation(m_vOrientation)`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` copies each 12-byte `Vector3` by value onto the stack via `sub esp, 0xc` and three 32-bit `mov` instructions, and updates `esi` in-place via `add esi, 0x3c` for the final `m_vOrientation` copy since `this` is no longer needed afterward.
 */

#include "je_common.h"

struct CAreaObject {
    float ComputeWalkmeshHeight(Vector3 vPos, int nFlags, int nUnused);
};

struct CObjectManager {
    CAreaObject* GetCurrentArea();
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager;
};

extern CGameApp* g_pGameApp;

struct CVisualModel {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13();
    virtual void SetOrientation(Vector3 vOrient);               // +0x38 (slot 14)
    virtual void SetPosition(Vector3 vPos, int bImmediate);     // +0x3C (slot 15)
};

struct CPlaceableMover {
    Vector3 m_vPosition;       // +0x00
    uint8_t m_pad0C[0x30];
    Vector3 m_vOrientation;    // +0x3C
    uint8_t m_pad48[0x1C];
    CVisualModel* m_pModel;    // +0x64

    void SnapToGround(Vector3 vPos);
};

void CPlaceableMover::SnapToGround(Vector3 vPos) {
    m_vPosition.x = vPos.x;
    m_vPosition.y = vPos.y;
    m_vPosition.z = 0.0f;

    CAreaObject* pArea = g_pGameApp->m_pObjectManager->GetCurrentArea();
    if (pArea != 0) {
        m_vPosition.z = pArea->ComputeWalkmeshHeight(m_vPosition, 0, 0);
    }

    if (m_pModel != 0) {
        m_pModel->SetPosition(m_vPosition, 1);
        m_pModel->SetOrientation(m_vOrientation);
    }
}
