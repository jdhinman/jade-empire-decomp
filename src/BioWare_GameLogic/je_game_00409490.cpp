// Function: je_game_00409490
// Address:  0x00409490 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:58:28.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409490
/*
 * Notes:
 * Role & Subsystem: Const accessor method on a large game-world state object in BioWare_GameLogic.cpp, retrieving a stored 3D spatial vector and companion scalar parameter into caller-provided output variables.
 * 
 * Parameters & Struct Layout: Standard __thiscall (object pointer in ECX, two 32-bit output pointer/reference arguments on the stack, callee cleans 8 bytes via ret 0x8). Reads a 12-byte Vector3 (m_vTargetPosition) at offset +0xED34..+0xED3F and an immediately adjacent 4-byte 32-bit scalar (m_fTargetRadius) at offset +0xED40.
 * 
 * Algorithm & Side Effects: Performs a direct bitwise copy of the 12-byte Vector3 member into the first output parameter (vOutPosition), followed by a 32-bit copy of the adjacent scalar member into the second output parameter (fOutRadius). Has no side effects on the receiver object and performs no null checks or transformations.
 * 
 * Edge Cases & Invariants: Both output references must point to valid writable memory; null pointers will immediately fault. Because the 4-byte scalar is transferred via a general-purpose register rather than the x87 FPU, signaling NaNs or denormal bit patterns are preserved verbatim.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) computes the source vector address once via lea eax, [ecx+0xed34], saves ESI to perform an unrolled three-dword copy of the Vector3 (reusing EAX for the final dword), then copies [ecx+0xed40] via ECX into the second output address loaded from [esp+0xc] before popping ESI and returning with ret 0x8.
 */

#include "je_common.h"

class CGameWorldState {
public:
    unsigned char m_pad00[0xED34];
    Vector3 m_vTargetPosition;  // +0xED34
    float m_fTargetRadius;      // +0xED40

    void GetTargetVolume(Vector3& vOutPosition, float& fOutRadius) const;
};

void CGameWorldState::GetTargetVolume(Vector3& vOutPosition, float& fOutRadius) const {
    vOutPosition = m_vTargetPosition;
    fOutRadius = m_fTargetRadius;
}
