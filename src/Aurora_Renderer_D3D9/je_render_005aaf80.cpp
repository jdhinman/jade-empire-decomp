// Function: je_render_005aaf80
// Address:  0x005aaf80 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:49:05.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aaf80
/*
 * Notes:
 * CAuroraSceneController::GetActiveNodePosition (55 bytes, __thiscall, 1 stack parameter, ret 0x4) retrieves the 3D position vector of the controller's currently active scene node in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CAuroraSceneController*` containing `m_nActiveNodeId` (`int32_t`) at offset +0x6C.
 * - `pOutPosition` ([esp+0x4]): output `Vector3*` receiving the 12-byte `(x, y, z)` coordinates if lookup succeeds and the pointer is non-null.
 * - `SAuroraNodeTransform`: node record returned by `FindNodeTransform(int32_t)` with a `Vector3 m_vPosition` at offset +0x08.
 * 
 * Algorithm and side effects:
 * 1. Initializes `bool bFound = false` (`xor bl, bl`).
 * 2. Calls `FindNodeTransform(m_nActiveNodeId)` on `this` to locate the active node record.
 * 3. If both the returned `pNode` and caller-provided `pOutPosition` are non-null, copies the 12-byte `Vector3` from `pNode + 0x08` into `*pOutPosition` and sets `bFound = true`.
 * 4. Returns `bFound` in AL (`1` on success, `0` otherwise).
 * 
 * Edge cases and codegen notes:
 * - Safely handles null `pOutPosition` (still performs `FindNodeTransform`, then returns `false` without dereferencing).
 * - Under MSVC 7.1 `/O2`, initializing `bool bFound = false` before the member call keeps `bFound` live in callee-saved BL (`xor bl, bl`), emitting `mov al, 1; pop ebx; ret 4` on the success path and `mov al, bl; pop ebx; ret 4` on the failure path.
 */

#include "je_common.h"

struct SAuroraNodeTransform {
    uint8_t m_pad00[0x8];
    Vector3 m_vPosition;
};

class CAuroraSceneController {
public:
    uint8_t m_pad00[0x6C];
    int32_t m_nActiveNodeId;

    SAuroraNodeTransform* FindNodeTransform(int32_t nNodeId);
    bool GetActiveNodePosition(Vector3* pOutPosition);
};

bool CAuroraSceneController::GetActiveNodePosition(Vector3* pOutPosition) {
    bool bFound = false;
    SAuroraNodeTransform* pNode = FindNodeTransform(m_nActiveNodeId);
    if (pNode && pOutPosition) {
        *pOutPosition = pNode->m_vPosition;
        bFound = true;
    }
    return bFound;
}
