// Function: je_game_004b60b0
// Address:  0x004b60b0 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:10:24.632Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b60b0
/*
 * Notes:
 * Function Role & Subsystem:
 * CGameObject::GetPositionOffset (BioWare_GameLogic.cpp) is a thin forwarding wrapper on a game object that delegates a 3D position query to its embedded animation controller component at offset +0x198.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX, a 12-byte `Vector3 vInputPos` by value (`[esp+0x4..0xC]`), and a `Vector3* pOutPos` output pointer (`[esp+0x10]`), returning `int` in EAX and cleaning 16 bytes of stack arguments (`ret 0x10`).
 * Key object offset:
 * - +0x198 (CAnimationController m_animController): embedded animation subobject whose GetPositionOffset method copies the three float components from its internal position pointer (`[ecx+0x4]`) into `*pOutPos` and returns `1`.
 * 
 * Algorithm, Side Effects & Invariants:
 * Forwards `vInputPos` by value and `pOutPos` unmodified to `m_animController.GetPositionOffset(vInputPos, pOutPos)` and returns its status result directly. No object state is mutated by the wrapper itself; `pOutPos` must be non-null as the callee dereferences it unconditionally.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) pushes `pOutPos`, allocates 12 bytes on the stack (`sub esp, 0xC`) for the by-value `Vector3` copy, copies the three floats via EAX/EDX, adjusts `this` with `add ecx, 0x198`, invokes the callee directly, and returns with `ret 0x10` (preserving the callee's EAX return value).
 */

#include "je_common.h"

class CAnimationController {
public:
    int GetPositionOffset(Vector3 vInputPos, Vector3* pOutPos);
};

class CGameObject {
public:
    uint8_t m_pad00[0x198];
    CAnimationController m_animController;

    int GetPositionOffset(Vector3 vInputPos, Vector3* pOutPos);
};

int CGameObject::GetPositionOffset(Vector3 vInputPos, Vector3* pOutPos) {
    return m_animController.GetPositionOffset(vInputPos, pOutPos);
}
