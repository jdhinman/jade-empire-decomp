// Function: je_crt_0043cd50
// Address:  0x0043cd50 (357 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:09:49.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043cd50
/*
 * Notes:
 * CCombatAI::UpdateStyleSelection selects the next combat style and randomized duration for an AI combatant and enqueues a style-switch action onto its combat action queue.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CCombatAI*`, in `ecx`/`esi`): holds `m_pOwner` (`CGameCreature*`) at `+0x04`, `m_bActive` at `+0x10`, `m_fElapsed` at `+0x14`, `CExoArrayList<int> m_aStyleIds` at `+0x24`, `CCombatActionQueue* m_pQueue` at `+0x80`, `m_fMaxDuration` at `+0x9c`, and `m_nCombatMode` at `+0xdc`.
 * - `SQueuedCombatAction` (24 bytes): `{ int m_nStyleId, int m_nActionType, float m_fDuration, CVector m_vPos }` constructed with default `CVector(0, 0, 0)`.
 * 
 * Algorithm & Side Effects:
 * Proceeds only when `!m_bActive || !(m_fElapsed < 1.0f)`. Chooses `nStyleId` as `116` (`0x74`) if the creature has combat state `50` (`0x32`), else if it lacks state `1` and `(float)rand() / 32767.0f > 0.5f` selects a random entry from `m_aStyleIds` via `GetElement(rand() % m_nNum)`, else falls back to `m_aStyleIds[0]` (with bounds assert at `exobase.h:1835`). Picks a random delay of `5..34` seconds when active and `m_nCombatMode != 6`, or `20..79` seconds otherwise, enqueues `SQueuedCombatAction(nStyleId, 2, (float)nDelay)` onto `m_pQueue`, and if `!m_bActive && (m_fMaxDuration - 1.0f) > m_fElapsed` calls `AdjustTimer(m_fMaxDuration - m_fElapsed)`. Always returns `0`.
 * 
 * Codegen Notes:
 * Using `!(m_fElapsed < 1.0f)` (`test ah, 0x5; jnp`), `!(fRand <= 0.5f)` (`test ah, 0x41; jnp`), inline `RandMod(m_aStyleIds.m_nNum)`, and a default-constructed `CVector` argument in `SQueuedCombatAction` reproduces the exact 40-byte stack frame and all 105 instructions.
 */

extern "C" int rand();
inline int RandMod(int nMax) { return rand() % nMax; }

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& GetElement(int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CVector {
    float x;
    float y;
    float z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct SQueuedCombatAction {
    int m_nStyleId;
    int m_nActionType;
    float m_fDuration;
    CVector m_vPos;

    SQueuedCombatAction(int nStyle, int nType, float fDur, CVector vPos = CVector())
        : m_nStyleId(nStyle), m_nActionType(nType), m_fDuration(fDur), m_vPos(vPos) {}
};

class CCombatActionQueue {
public:
    void EnqueueAction(const SQueuedCombatAction& action);
};

class CGameCreature {
public:
    int HasCombatState(int nState);
};

class CCombatAI {
public:
    int m_nPad0;
    CGameCreature* m_pOwner;
    int m_nPad8[2];
    int m_bActive;
    float m_fElapsed;
    int m_nPad18[3];
    CExoArrayList<int> m_aStyleIds;
    int m_nPad30[20];
    CCombatActionQueue* m_pQueue;
    int m_nPad84[6];
    float m_fMaxDuration;
    int m_nPadA0[15];
    int m_nCombatMode;

    void AdjustTimer(float fRemaining);
    int UpdateStyleSelection();
};

int CCombatAI::UpdateStyleSelection() {
    if (!m_bActive || !(m_fElapsed < 1.0f)) {
        int nStyleId;
        if (m_pOwner->HasCombatState(50)) {
            nStyleId = 116;
        } else if (!m_pOwner->HasCombatState(1) && !(((float)rand() * (1.0f / 32767.0f)) <= 0.5f)) {
            nStyleId = m_aStyleIds.GetElement(RandMod(m_aStyleIds.m_nNum));
        } else {
            nStyleId = m_aStyleIds[0];
        }

        int nDelay;
        if (m_bActive && m_nCombatMode != 6) {
            nDelay = (rand() % 30) + 5;
        } else {
            nDelay = (rand() % 60) + 20;
        }

        SQueuedCombatAction action(nStyleId, 2, (float)nDelay);
        m_pQueue->EnqueueAction(action);

        if (!m_bActive && (m_fMaxDuration - 1.0f) > m_fElapsed) {
            AdjustTimer(m_fMaxDuration - m_fElapsed);
        }
    }
    return 0;
}
