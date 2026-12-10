// Function: je_anim_004d9e50
// Address:  0x004d9e50 (243 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:54:49.470Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004d9e50
/*
 * Notes:
 * Subsystem & Role:
 * `CAnimTimedEvent::IsExpired` (0x004d9e50, 243 bytes) is a `__thiscall` method in `Animation_Skeleton.cpp` (called by AI/animation update routines at 0x004d9fc0, 0x004da090, and 0x004df120). It checks whether a timed animation or action event has completed or expired, either by polling the owner object's animation state (when no explicit deadline is set) or by comparing the current world clock against the event's scheduled end timestamp.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX` -> `ESI`): `CAnimTimedEvent*`:
 *   - `+0x7c` (`m_nEndDay`, `uint32_t`): Scheduled expiration calendar day (`0xffffffff` sentinel for animation-driven completion).
 *   - `+0x80` (`m_nEndTime`, `uint32_t`): Scheduled expiration millisecond/tick timestamp (`0xffffffff` sentinel).
 *   - `+0x84` (`m_oidOwner`, `uint32_t`): Object ID of the owning `CGameObject`.
 * - `g_pClientExoApp` (0x0076c924): `+0xa0` `m_pClientState` (`+0x204` `m_bPaused`, `GetGameObject` at 0x00461950, `NotifyEvent` at 0x00425cd0), `+0xd0` `m_pWorldTimer` (`GetWorldTime` at 0x004a5b40, `CompareWorldTime` at 0x004a5940).
 * - `CGameObject`: `+0x04` `m_nFlags` (bit 3 / `0x08` suppresses expiration), vtable `+0x7c` (slot 31) `GetAnimState()` returning `CAnimState*` (`+0xc4` `m_bFinished`).
 * 
 * Algorithm & Side Effects:
 * 1. Copies `m_oidOwner` into a stack local and resolves `pObject` via `g_pClientExoApp->GetClientState()->GetGameObject(&oidOwner)`.
 * 2. Returns `0` immediately if `m_pClientState->m_bPaused != 0` or if `pObject != 0 && (pObject->m_nFlags & 8) != 0`.
 * 3. If both `m_nEndDay` and `m_nEndTime` equal `0xffffffff`, checks that `pObject != 0` and `pObject->GetAnimState() != 0`, reads `bFinished = pObject->GetAnimState()->m_bFinished`, calls `NotifyEvent(0x14b)` if `bFinished == 0`, and returns `bFinished`.
 * 4. Otherwise queries `(nCurrentDay, nCurrentTime)` via `m_pWorldTimer->GetWorldTime` and returns `CompareWorldTime(nCurrentDay, nCurrentTime, m_nEndDay, m_nEndTime) < 0`.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - When `pObject` is NULL in timestamp mode (`m_nEndDay != -1 || m_nEndTime != -1`), the world-time comparison still executes; in animation-driven mode (`-1, -1`), a NULL `pObject` or NULL `GetAnimState()` safely returns `0`.
 * - Using trivial inline getters `GetClientState()` and `GetWorldTimer()` with nested `if`/`else` and a single trailing `return 0;` reproduces MSVC 7.1 `/O2` register assignment (`this` in `esi`, `pObject` in `edi`), early `m_pWorldTimer` load, and bottom `xor eax, eax` exit block verbatim.
 */

class CAnimState {
public:
    uint8_t m_pad00[0xc4];
    int32_t m_bFinished;
};

class CGameObject {
public:
    uint8_t m_nFlags;

    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30();
    virtual CAnimState* GetAnimState();
};

class CClientState {
public:
    uint8_t m_pad00[0x204];
    int32_t m_bPaused;

    CGameObject* GetGameObject(uint32_t* pObjectId);
    void NotifyEvent(int32_t nEventId);
};

class CWorldTimer {
public:
    void GetWorldTime(uint32_t* pDay, uint32_t* pTime);
    int32_t CompareWorldTime(uint32_t nDayA, uint32_t nTimeA, uint32_t nDayB, uint32_t nTimeB);
};

class CClientExoApp {
public:
    uint8_t       m_pad00[0xa0];
    CClientState* m_pClientState;
    uint8_t       m_padA4[0x2c];
    CWorldTimer*  m_pWorldTimer;

    CClientState* GetClientState() { return m_pClientState; }
    CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
};

extern CClientExoApp* g_pClientExoApp;

class CAnimTimedEvent {
public:
    uint8_t  m_pad00[0x7c];
    uint32_t m_nEndDay;
    uint32_t m_nEndTime;
    uint32_t m_oidOwner;

    int32_t IsExpired();
};

int32_t CAnimTimedEvent::IsExpired() {
    uint32_t oidOwner = m_oidOwner;
    CGameObject* pObject = g_pClientExoApp->GetClientState()->GetGameObject(&oidOwner);

    if (g_pClientExoApp->GetClientState()->m_bPaused == 0) {
        if (pObject == 0 || (pObject->m_nFlags & 8) == 0) {
            if (m_nEndDay == 0xffffffff && m_nEndTime == 0xffffffff) {
                if (pObject != 0 && pObject->GetAnimState() != 0) {
                    int32_t bFinished = pObject->GetAnimState()->m_bFinished;
                    if (bFinished == 0) {
                        g_pClientExoApp->GetClientState()->NotifyEvent(0x14b);
                    }
                    return bFinished;
                }
            } else {
                uint32_t nCurrentTime;
                uint32_t nCurrentDay;
                g_pClientExoApp->GetWorldTimer()->GetWorldTime(&nCurrentDay, &nCurrentTime);
                return g_pClientExoApp->GetWorldTimer()->CompareWorldTime(nCurrentDay, nCurrentTime, m_nEndDay, m_nEndTime) < 0;
            }
        }
    }
    return 0;
}
