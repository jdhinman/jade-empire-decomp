// Function: je_game_006885c0
// Address:  0x006885c0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:14:11.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006885c0
/*
 * Notes:
 * Role & Subsystem:
 * CAiMovementController::StartMoveWithTarget initializes a target-directed movement state in BioWare's game logic AI/locomotion subsystem (BioWare_GameLogic). It resets the movement substate, stores the destination vector, delegates to the base movement startup routine, configures default move speed and mode from the animation context, and updates internal movement state.
 * 
 * Parameters & Key Struct Layout:
 * - this (CAiMovementController*, ecx): Controller with +0xf4 m_nStateF4, +0xf8 m_nModeF8, +0xfc m_fSpeedFC (float), and +0x10c SVector3 m_vTargetPos (12 bytes).
 * - pCtx (SAnimContext*): Animation/locomotion context storing m_nMode at +0x0c.
 * - pPos (const SVector3*): Target 3D position copied into m_vTargetPos.
 * - nArg3, nArg4 (int): Additional flags forwarded verbatim to StartMoveBase.
 * 
 * Algorithm & Side Effects:
 * 1. Resets m_nStateF4 = 0 and copies *pPos into m_vTargetPos.
 * 2. Calls StartMoveBase(pCtx, pPos, nArg3, nArg4) and preserves its integer return value.
 * 3. Sets m_fSpeedFC = 5.5f (0x40b00000) and copies pCtx->m_nMode into m_nModeF8.
 * 4. Calls UpdateMovementState() and returns the result from StartMoveBase.
 * 
 * Compiler Codegen Details:
 * Direct 12-byte POD assignment m_vTargetPos = *pPos emits the three 32-bit dword copies via edi/edx into lea ecx, [esi+0x10c], and storing the literal 5.5f directly as a 32-bit immediate mov DWORD PTR [esi+0xfc], 0x40b00000 matches all 34 instructions under MSVC 7.1 (/O2) with stack_delta == 0.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SAnimContext {
    int m_nPad0[3];
    int m_nMode;
};

class CAiMovementController {
public:
    int m_nPad0[61];
    int m_nStateF4;
    int m_nModeF8;
    float m_fSpeedFC;
    int m_nPad100[3];
    SVector3 m_vTargetPos;

    int StartMoveBase(SAnimContext* pCtx, const SVector3* pPos, int nArg3, int nArg4);
    void UpdateMovementState();
    int StartMoveWithTarget(SAnimContext* pCtx, const SVector3* pPos, int nArg3, int nArg4);
};

int CAiMovementController::StartMoveWithTarget(SAnimContext* pCtx, const SVector3* pPos, int nArg3, int nArg4) {
    m_nStateF4 = 0;
    m_vTargetPos = *pPos;
    int nResult = StartMoveBase(pCtx, pPos, nArg3, nArg4);
    m_fSpeedFC = 5.5f;
    m_nModeF8 = pCtx->m_nMode;
    UpdateMovementState();
    return nResult;
}
