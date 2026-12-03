// Function: je_game_004e27d0
// Address:  0x004e27d0 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:51:29.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e27d0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall entity ground-height position setter (VA 0x004E27D0, 136 bytes, 2 stack args, ret 0x8, 12-byte local Vector3 frame). Given a target world position pointer (arg1) and target Area pointer (arg2), the method copies the 12-byte position vector and queries the global application manager singleton (`g_pAppManager`, offset `+0xA0` -> world/module manager, calling `je_game_004246d0` to fetch the currently active Area). If the active area does not match `pArea`, the method exits immediately without moving the entity, preventing stale cross-area teleports during area transitions. When the area matches and `pArea` is non-null, it calls `Area::ComputeHeight` (`je_crt_00410080`, __thiscall taking a 12-byte position by value plus flags `1` and `0`) to resolve the walkmesh elevation into `vNewPos.z` via x87 `ST(0)`. Edge cases: if `pArea` is null (active area also null), height lookup is skipped and the incoming Z is checked directly; if `vNewPos.z` equals BioWare's invalid-walkmesh sentinel `-9.0f` (`fucompp` + `fnstsw ax` + `test ah, 0x44; jp`), Z falls back to the entity's current Z coordinate at `this+0x0C` (`m_vPosition.z`, assuming 4-byte vtable/header at `+0x00` and `Vector3 m_vPosition` at `+0x04..+0x0C`). Finally, it commits the adjusted position via `SetPosition(&vNewPos)` (`je_game_004e2780`). ABI/codegen note: copying the three 32-bit coordinate words through a non-address-taken 3-dword struct before `pWorld = g_pAppManager->m_pWorld` preserves the exact single-load `esi`/`edi`/`ebx` enregistration, `mov ecx, ds:<addr>; mov ecx, [ecx+0xa0]` scheduling, and zero-spill 12-byte stack frame under MSVC .NET 2003 `/O2`.
 */

#include "je_common.h"

struct Vec3Words {
    uint32_t x, y, z;
};

struct Area {
    float ComputeHeight(Vec3Words pos, int32_t bWalkable, void* pContext);
};

struct WorldManager {
    Area* GetCurrentArea();
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    WorldManager* m_pWorld;
};

extern AppManager* g_pAppManager;

struct GameEntity {
    uint32_t m_nField00;
    Vector3 m_vPosition;

    void SetPosition(const Vector3* pPos);
    void sub_004e27d0(const Vector3* pPos, Area* pArea);
};

void GameEntity::sub_004e27d0(const Vector3* pPos, Area* pArea) {
    Vec3Words vOrig = *reinterpret_cast<const Vec3Words*>(pPos);
    WorldManager* pWorld = g_pAppManager->m_pWorld;
    union { Vector3 f; Vec3Words u; } vNewPos;
    vNewPos.u.x = vOrig.x;
    vNewPos.u.y = vOrig.y;
    vNewPos.u.z = vOrig.z;
    if (pWorld->GetCurrentArea() == pArea) {
        if (pArea != 0) {
            vNewPos.f.z = pArea->ComputeHeight(vOrig, 1, 0);
        }
        if (vNewPos.f.z == -9.0f) {
            vNewPos.f.z = m_vPosition.z;
        }
        SetPosition(&vNewPos.f);
    }
}
