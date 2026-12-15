// Function: je_game_00447940
// Address:  0x00447940 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:09:28.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00447940
/*
 * Notes:
 * Role & Subsystem:
 * CActorMovementState::Reset (VA 0x00447940, 78 bytes, BioWare_GameLogic.cpp) reinitializes an actor/game-object state record back to its default idle values, zeroing counters, flags, and the 3D target vector while setting action IDs to -1 and the category field to 6.
 * 
 * Parameters & Struct Layout (__thiscall, 0 stack args):
 * - this (ECX): CActorMovementState instance (at least 0x60 bytes)
 *   - +0x00 (int m_nActiveFlags): cleared to 0.
 *   - +0x04..+0x10 (4 ints: m_nMoveMode, m_nSubState, m_nPathIndex, m_nPathCount): cleared to 0.
 *   - +0x2C..+0x37 (CVector m_vTargetPosition): 3-float vector assigned `CVector(0.0f, 0.0f, 0.0f)`.
 *   - +0x40 (int m_nTargetObjectId): cleared to 0.
 *   - +0x44 (int m_nPendingActionId): set to -1 (`0xFFFFFFFF`).
 *   - +0x48 (int m_nMovementCategory): set to 6.
 *   - +0x4C (int m_nQueuedActionId): set to -1 (`0xFFFFFFFF`).
 *   - +0x50 (int m_nStatusFlags): cleared to 0.
 *   - +0x58..+0x5C (2 ints: m_nElapsedTicks, m_nCooldownTicks): cleared to 0.
 *   - Note: bytes at +0x14..+0x2B, +0x38..+0x3F, and +0x54 are preserved untouched.
 * 
 * Algorithm & Side Effects:
 * Pure in-place field reset with no heap allocations or external calls. Leaves non-reset fields (such as persistent pointers or cached geometry data in the untouched ranges) intact.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 `/O2`: materializes 0 in EAX (`xor eax, eax`) and -1 in EDX (`or edx, -1`). Because `m_vTargetPosition = CVector(0.0f, 0.0f, 0.0f)` constructs a 12-byte temporary on the stack (`sub esp, 0xc`), MSVC's optimizer forwards `0` via `esi` into `[ecx+0x2c..+0x34]` hoisted near the top of the function, while leaving the three dead stack-temporary stores (`mov [esp+4..+0xc], eax`) at the assignment's original program point between `m_nActiveFlags = 0` and `m_nElapsedTicks = 0`.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;

    CVector(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

class CActorMovementState {
public:
    int m_nActiveFlags;          // +0x00
    int m_nMoveMode;             // +0x04
    int m_nSubState;             // +0x08
    int m_nPathIndex;            // +0x0C
    int m_nPathCount;            // +0x10
    unsigned char m_pad14[0x18]; // +0x14..+0x2B
    CVector m_vTargetPosition;   // +0x2C..+0x37
    unsigned char m_pad38[0x08]; // +0x38..+0x3F
    int m_nTargetObjectId;       // +0x40
    int m_nPendingActionId;      // +0x44
    int m_nMovementCategory;     // +0x48
    int m_nQueuedActionId;       // +0x4C
    int m_nStatusFlags;          // +0x50
    int m_nReserved;             // +0x54
    int m_nElapsedTicks;         // +0x58
    int m_nCooldownTicks;        // +0x5C

    void Reset();
};

void CActorMovementState::Reset() {
    m_nMoveMode = 0;
    m_nSubState = 0;
    m_nPathIndex = 0;
    m_nPathCount = 0;
    m_nTargetObjectId = 0;
    m_nStatusFlags = 0;
    m_nPendingActionId = -1;
    m_nQueuedActionId = -1;
    m_nMovementCategory = 6;
    m_nActiveFlags = 0;
    m_vTargetPosition = CVector(0.0f, 0.0f, 0.0f);
    m_nElapsedTicks = 0;
    m_nCooldownTicks = 0;
}
