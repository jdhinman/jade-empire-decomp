// Function: je_crt_0043ac10
// Address:  0x0043ac10 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:03:50.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043ac10
/*
 * Notes:
 * CCombatAI::QueueEvadeAction(int32_t nActionType) (0x0043ac10, 235 bytes) selects an evasive/defensive combat action when none is explicitly provided and pushes a CCombatCommand packet onto the actor's combat action queue.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CCombatAI controller instance.
 *   - +0x04 (void* m_pOwner): owning creature/actor; returns early if null.
 *   - +0x14 (float m_fTargetDistance): current distance to the combat target.
 *   - +0x80 (CActionQueue* m_pActionQueue): queue receiving the command via CActionQueue::Enqueue (0x00438490).
 *   - +0x160 (int32_t m_nCombatMode): must equal 2 to permit close-range evade/leap selection.
 * - nActionType (stack +0x4, int32_t): explicit command code; 0 triggers randomized evade selection.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pOwner is null.
 * 2. When nActionType == 0:
 *    - If m_fTargetDistance < 2.0f, rand() / 32767.0f <= 0.4f, and m_nCombatMode == 2, queries CanPerformEvade(0.9f) (0x00437620) and chooses -2 (true) or -1 (false).
 *    - Otherwise rolls rand() / 32767.0f <= 0.5f and chooses -3 (true) or -4 (false).
 * 3. Populates a 24-byte stack CCombatCommand { m_nCommandType = nActionType, m_nPriority = 1, m_nFlags = 0, m_vDirection = CVector3(0.0f, 0.0f, 0.0f) } and enqueues it on m_pActionQueue.
 * 
 * Codegen Notes:
 * The ternary CanPerformEvade(0.9f) ? -2 : -1 compiles directly to MSVC 7.1's branchless neg eax / sbb eax,eax / add eax,-1 idiom, and initializing m_nPriority and m_nFlags before assigning CVector3(0,0,0) reproduces the exact 0x24-byte stack frame and store schedule before Enqueue.
 */

extern "C" int32_t rand();

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CCombatCommand {
    int32_t  m_nCommandType;
    int32_t  m_nPriority;
    int32_t  m_nFlags;
    CVector3 m_vDirection;
};

class CActionQueue {
public:
    void Enqueue(const CCombatCommand* pCommand);
};

class CCombatAI {
public:
    uint8_t m_pad00[0x4];
    void* m_pOwner;
    uint8_t m_pad08[0xc];
    float m_fTargetDistance;
    uint8_t m_pad18[0x68];
    CActionQueue* m_pActionQueue;
    uint8_t m_pad84[0xdc];
    int32_t m_nCombatMode;

    int32_t CanPerformEvade(float fThreshold);
    void QueueEvadeAction(int32_t nActionType);
};

static inline float RandomUnitFloat() {
    return (float)rand() * (1.0f / 32767.0f);
}

void CCombatAI::QueueEvadeAction(int32_t nActionType) {
    if (m_pOwner == 0) {
        return;
    }

    if (nActionType == 0) {
        if (m_fTargetDistance < 2.0f && RandomUnitFloat() <= 0.4f && m_nCombatMode == 2) {
            nActionType = CanPerformEvade(0.9f) ? -2 : -1;
        } else {
            nActionType = (RandomUnitFloat() <= 0.5f) ? -3 : -4;
        }
    }

    CCombatCommand cmd;
    cmd.m_nCommandType = nActionType;
    cmd.m_nPriority = 1;
    cmd.m_nFlags = 0;
    cmd.m_vDirection = CVector3(0.0f, 0.0f, 0.0f);
    m_pActionQueue->Enqueue(&cmd);
}
