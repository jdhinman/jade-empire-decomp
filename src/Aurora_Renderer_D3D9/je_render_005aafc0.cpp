// Function: je_render_005aafc0
// Address:  0x005aafc0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:17:59.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aafc0
/*
 * Notes:
 * Active scene node position setter `CAuroraSceneNodeController::SetActiveNodePosition(const Vector3& vPosition)` in the Aurora D3D9 renderer subsystem (`Aurora_Renderer_D3D9.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to the scene node controller (`__thiscall`, 1 stack argument cleaned via `ret 0x4`).
 *   - Offset `+0x6C`: `int m_nActiveNodeId` — identifier of the currently active node entry passed to `FindNodeEntry` (VA `0x005A3370`).
 * - `vPosition` (`[esp+0x4]` on entry): `const Vector3&` supplying the new 3D position.
 * - Returned entry (`CAuroraSceneNodeEntry*` in `EAX`): offset `+0x08` stores `Vector3 m_vPosition` (12 bytes: `x, y, z`).
 * 
 * Algorithm and return value:
 * 1. Initializes `bool bResult = false`.
 * 2. Calls `FindNodeEntry(m_nActiveNodeId)` on `this`.
 * 3. If the returned entry pointer is non-null, copies all three 32-bit float components from `vPosition` into `pEntry->m_vPosition` (`+0x08..+0x13`) and sets `bResult = true`.
 * 4. Returns `bResult` in `AL` (`1` on success, `0` if the active node entry could not be found).
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oy`), initializing `bool bResult = false` before the call causes `BL` to be zeroed (`xor bl, bl`) across the `FindNodeEntry` call. On the non-null path, MSVC copies the 12-byte `Vector3` as three scalar `DWORD` moves after `add eax, 8` and emits an inline `mov al, 1; pop ebx; ret 4` epilogue; on the null path, it falls back to `mov al, bl; pop ebx; ret 4`.
 */

#include "je_common.h"

struct CAuroraSceneNodeEntry {
    unsigned char m_pad00[0x08];
    Vector3 m_vPosition;
};

class CAuroraSceneNodeController {
public:
    unsigned char m_pad00[0x6C];
    int m_nActiveNodeId;

    CAuroraSceneNodeEntry* FindNodeEntry(int nNodeId);
    bool SetActiveNodePosition(const Vector3& vPosition);
};

bool CAuroraSceneNodeController::SetActiveNodePosition(const Vector3& vPosition) {
    bool bResult = false;
    CAuroraSceneNodeEntry* pEntry = FindNodeEntry(m_nActiveNodeId);
    if (pEntry != 0) {
        pEntry->m_vPosition = vPosition;
        bResult = true;
    }
    return bResult;
}
