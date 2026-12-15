// Function: je_game_00682490
// Address:  0x00682490 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:20:00.782Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682490
/*
 * Notes:
 * CMinigameController::NotifyTargetState (BioWare_GameLogic.cpp, 59 bytes, __thiscall) forwards the controller's object identifier, active byte flag, and target 3D position coordinates to the global application subsystem's position-event dispatcher.
 * 
 * Parameters & Key Struct Layout (`CMinigameController` in ECX):
 * - `this+0x444`: `m_pTarget` (`CCameraTarget*`), whose `Vector3 m_vPosition` resides at offsets `+0x27c`, `+0x280`, `+0x284`.
 * - `this+0x2aae0`: `m_bActiveFlag` (`unsigned char`), passed as the second stack argument.
 * - `this+0x2ac28`: `m_nObjectId` (`unsigned int`), passed as the first stack argument.
 * - `g_pGameApp` (global VA `0x0076c924`): pointer to `CGameApp`, whose `m_pSubsystem` (`CGameSubsystem*`) sits at offset `+0xa0`.
 * 
 * Algorithm & Side Effects:
 * - Calls `g_pGameApp->m_pSubsystem->DispatchPositionEvent(m_nObjectId, m_bActiveFlag, m_pTarget->m_vPosition.x, m_pTarget->m_vPosition.y, m_pTarget->m_vPosition.z)` (VA `0x00429ba0`, `__thiscall` with 5 stack arguments).
 * 
 * Compiler Codegen Notes:
 * - Passing the three `Vector3` components as separate `float` arguments (rather than a `Vector3` by value) causes MSVC 7.1 `/O2` to push `z`, `y`, `x` directly via `eax`/`edx` without `sub esp, 0xc`, interleave the `mov dl, BYTE PTR [ecx+0x2aae0]` load and `g_pGameApp->m_pSubsystem` dereference into `ecx`, and invoke `call 0x429ba0; ret`, matching all 15 instructions and 59 bytes with stack_delta 0.
 */

#include "je_common.h"

struct CCameraTarget {
    unsigned char m_padBeforePosition[0x27c];
    Vector3 m_vPosition;
};

class CGameSubsystem {
public:
    void DispatchPositionEvent(unsigned int nObjectId, unsigned char bFlag, float fX, float fY, float fZ);
};

struct CGameApp {
    unsigned char m_padBeforeSubsystem[0xa0];
    CGameSubsystem* m_pSubsystem;
};

extern CGameApp* g_pGameApp;

class CMinigameController {
public:
    void NotifyTargetState();

    unsigned char m_padBeforeTarget[0x444];
    CCameraTarget* m_pTarget;
    unsigned char m_padBeforeFlag[0x2a698];
    unsigned char m_bActiveFlag;
    unsigned char m_padBeforeObjectId[0x147];
    unsigned int m_nObjectId;
};

void CMinigameController::NotifyTargetState() {
    g_pGameApp->m_pSubsystem->DispatchPositionEvent(
        m_nObjectId,
        m_bActiveFlag,
        m_pTarget->m_vPosition.x,
        m_pTarget->m_vPosition.y,
        m_pTarget->m_vPosition.z);
}
