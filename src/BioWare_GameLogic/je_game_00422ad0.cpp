// Function: je_game_00422ad0
// Address:  0x00422ad0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:12:33.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00422ad0
/*
 * Notes:
 * CCameraController::UpdatePositionNow (VA 0x00422ad0, 8 bytes, BioWare_GameLogic.cpp) is a zero-argument virtual/wrapper entry point on Jade Empire's camera controller class that invokes CCameraController::UpdatePosition(float fDeltaTime) at 0x00421cb0 with fDeltaTime = 0.0f (or equivalently a 0 flag dword) to immediately clamp and synchronize the controlled entity's world position.
 * 
 * Calling Convention & Registers: Standard x86 __thiscall member method (this in ECX, 0 stack arguments, 0-byte local stack frame, void return). Passes ECX untouched directly to the callee, which consumes one 4-byte stack argument and cleans it via ret 0x4.
 * 
 * Callee & Subsystem Context:
 * - Callee: je_game_00421cb0 (CCameraController::UpdatePosition(float fDeltaTime), 128 bytes): checks that both m_pTarget (+0x38) and m_pOwner (+0x3C) are non-null, reads the owner's 3D world position via virtual GetPosition() (vtable +0xAC), clamps it via ClampPosition(vPos, 1), applies the result via virtual SetPosition() (vtable +0x9C), and notifies dependent state via OnPositionUpdated(0).
 * - Adjacent symbol: je_game_00422ae0 immediately follows as the class's virtual destructor.
 * - No direct static callers appear in the binary, indicating vtable-slot dispatch.
 * 
 * Edge Cases & Invariants: Assumes ECX holds a valid CCameraController*; null m_pTarget (+0x38) or m_pOwner (+0x3C) is safely handled as a no-op inside je_game_00421cb0. Passing 0.0f is safe because the callee accepts fDeltaTime solely for callback signature compatibility.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * Because IEEE-754 single-precision 0.0f has bit pattern 0x00000000 and the target UpdatePosition(float) uses __thiscall (callee-cleans via ret 0x4), MSVC 7.1 pushes the zero immediate directly without loading x87 ST(0) or emitting add esp, 4: push 0x0; call <rel>; ret — matching all 3/3 instructions and 8/8 bytes at 100%.
 */

#include "je_common.h"

class CCameraController {
public:
    void UpdatePosition(float fDeltaTime);
    void UpdatePositionNow();
};

void CCameraController::UpdatePositionNow() {
    UpdatePosition(0.0f);
}
