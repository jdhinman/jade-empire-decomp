// Function: je_game_0046f270
// Address:  0x0046f270 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:05:15.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f270
/*
 * Notes:
 * CCombatTargetTracker::SetTargetObject toggles an AI-controlled creature's tracked combat target object ID and notifies its combat behavior controller when a new target is acquired.
 * 
 * Parameters: unsigned int nTargetId (object ID to lock onto, compared against g_nInvalidObjectId = 0xFFFFFFFF).
 * 
 * Key fields on CCombatTargetTracker: m_nTargetId (+0x00), m_nActiveFlag (16-bit at +0x04), m_bHasTarget (+0x10), and m_pOwner (+0x28, whose m_pAI pointer is at +0x620 and m_pBehavior is at +0x80 on CCreatureAI).
 * 
 * Algorithm: first verifies m_pOwner is non-null and m_pOwner->IsPlayer() (vtable offset +0x28) returns 0 (only non-player creatures use this tracker). If m_bHasTarget is 0 and nTargetId != g_nInvalidObjectId, it records m_nTargetId = nTargetId, sets m_bHasTarget = 1 and m_nActiveFlag = 1, and invokes m_pOwner->m_pAI->m_pBehavior->OnTargetAcquired(). Otherwise, if m_bHasTarget is non-zero, it clears m_bHasTarget = 0, resets m_nTargetId to g_nInvalidObjectId, and clears m_nActiveFlag = 0.
 * 
 * Under MSVC 7.1 /O2, loading m_bHasTarget into eax for both the primary condition and the else-if branch reproduces the exact test eax, eax / je pattern and constant-1 reuse in eax across all 33 instructions with zero stack delta.
 */

extern unsigned int g_nInvalidObjectId;

class CCombatBehavior {
public:
    void OnTargetAcquired();
};

class CCreatureAI {
public:
    int m_nPad0[32];
    CCombatBehavior* m_pBehavior;
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24();
    virtual int IsPlayer();

    int m_nPad4[391];
    CCreatureAI* m_pAI;
};

class CCombatTargetTracker {
public:
    unsigned int m_nTargetId;
    unsigned short m_nActiveFlag;
    unsigned short m_nPad6;
    int m_nPad8[2];
    int m_bHasTarget;
    int m_nPad14[5];
    CGameObject* m_pOwner;

    void SetTargetObject(unsigned int nTargetId);
};

void CCombatTargetTracker::SetTargetObject(unsigned int nTargetId) {
    if (m_pOwner != 0 && m_pOwner->IsPlayer() == 0) {
        if (m_bHasTarget == 0 && nTargetId != g_nInvalidObjectId) {
            m_nTargetId = nTargetId;
            m_bHasTarget = 1;
            m_nActiveFlag = 1;
            m_pOwner->m_pAI->m_pBehavior->OnTargetAcquired();
        } else if (m_bHasTarget != 0) {
            m_bHasTarget = 0;
            m_nTargetId = g_nInvalidObjectId;
            m_nActiveFlag = 0;
        }
    }
}
