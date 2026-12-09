// Function: je_crt_00426200
// Address:  0x00426200 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:25:11.045Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00426200
/*
 * Notes:
 * Enables or disables a 2-second high-resolution combat/focus lock timer on a game session state object (Engine_Runtime_CRT.cpp / AI/combat state tracking), adjusting an unsigned lock reference counter on the tracked creature's combat state when the creature is its own leader.
 * 
 * Parameters and Struct Layout (CGameSessionState::SetCombatLockTimer, __thiscall, ret 0x4):
 * - bEnable (int, [esp+0x4]): non-zero activates the timer and increments the lock count; zero deactivates the timer and saturating-decrements the lock count.
 * - CGameSessionState: +0x1e4 CNWSCreature* m_pTrackedCreature, +0x344 int m_bLockTimerActive, +0x348 uint64_t m_nLockExpireTime.
 * - CNWSCreature: vtable +0x7c GetCombatState() (returns CCreatureCombatState*), +0x8 uint32_t m_nObjectId.
 * - CCreatureCombatState: +0x78 uint32_t m_nLeaderId, +0x90 uint32_t m_nActiveLockCount.
 * - Global g_pExoBase (0x0076c588) -> +0x4 CExoTimers* -> GetHighResolutionTimer() (0x00653190, returns 64-bit tick count in EDX:EAX).
 * 
 * Algorithm and Side Effects:
 * - If bEnable != 0: sets m_bLockTimerActive = 1 and m_nLockExpireTime = GetHighResolutionTimer() + 2000 (0x7d0). If m_pTrackedCreature is non-null and its leader ID (combat state +0x78, or -1 if combat state is null) equals m_pTrackedCreature->m_nObjectId, increments m_nActiveLockCount by 1 when already > 0 or initializes it to 1 otherwise.
 * - If bEnable == 0 and m_bLockTimerActive != 0 and m_pTrackedCreature != 0: clears m_bLockTimerActive = 0 and decrements m_nActiveLockCount by min(m_nActiveLockCount, 1), preventing unsigned underflow.
 * 
 * Compiler Codegen Notes:
 * - Routing the +1 update through an inline member method AddLockCount(1) (or local pState pointer) keeps MSVC 7.1 (/O2) emitting a single add DWORD PTR [eax+0x90], 1 instead of add eax, 0x90; add DWORD PTR [eax], 1, while the saturating decrement lowers to cmp ecx, 1; mov edx, ecx; jb; mov edx, 1; sub ecx, edx.
 */

struct CExoTimers {
    uint64_t GetHighResolutionTimer();
};

struct CExoBase {
    unsigned char m_pad00[0x4];
    CExoTimers* m_pTimers; // +0x4
};

extern CExoBase* g_pExoBase;

struct CCreatureCombatState {
    unsigned char m_pad00[0x78];
    uint32_t m_nLeaderId;       // +0x78
    unsigned char m_pad7C[0x14];
    uint32_t m_nActiveLockCount; // +0x90

    void AddLockCount(uint32_t nDelta) { m_nActiveLockCount += nDelta; }
};

struct CNWSCreature {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual CCreatureCombatState* GetCombatState();

    unsigned char m_pad04[0x4];
    uint32_t m_nObjectId; // +0x8

    uint32_t GetLeaderId()
    {
        if (GetCombatState() != 0) {
            return GetCombatState()->m_nLeaderId;
        }
        return (uint32_t)-1;
    }
};

struct CGameSessionState {
    unsigned char m_pad00[0x1e4];
    CNWSCreature* m_pTrackedCreature; // +0x1e4
    unsigned char m_pad1E8[0x15c];
    int m_bLockTimerActive;           // +0x344
    uint64_t m_nLockExpireTime;       // +0x348

    void SetCombatLockTimer(int bEnable);
};

void CGameSessionState::SetCombatLockTimer(int bEnable)
{
    if (bEnable != 0) {
        m_bLockTimerActive = 1;
        m_nLockExpireTime = g_pExoBase->m_pTimers->GetHighResolutionTimer() + 2000;
        if (m_pTrackedCreature != 0 && m_pTrackedCreature->GetLeaderId() == m_pTrackedCreature->m_nObjectId) {
            if (m_pTrackedCreature->GetCombatState()->m_nActiveLockCount > 0) {
                m_pTrackedCreature->GetCombatState()->AddLockCount(1);
            } else {
                m_pTrackedCreature->GetCombatState()->m_nActiveLockCount = 1;
            }
        }
    } else if (m_bLockTimerActive != 0 && m_pTrackedCreature != 0) {
        m_bLockTimerActive = 0;
        CCreatureCombatState* pState = m_pTrackedCreature->GetCombatState();
        uint32_t nCount = pState->m_nActiveLockCount;
        pState->m_nActiveLockCount = nCount - (nCount < 1 ? nCount : 1);
    }
}
