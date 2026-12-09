// Function: je_game_00448e40
// Address:  0x00448e40 (247 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T13:57:36.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448e40
/*
 * Notes:
 * Checks engine subsystem state (m_pSubA0->m_nState1A0 <= 1) and tracks elapsed time via m_pTimerD0->GetTime() against g_nLastTime using a 5,000,000-microsecond (5-second) window. Resets g_nRetryCount to 1 when the window elapses; otherwise increments g_nRetryCount and dispatches CEventObj(0xd000000, 0x1a446) while clearing m_nField31C once 3 retries occur within 5 seconds.
 */

typedef int int32_t;
typedef unsigned __int64 uint64_t;

struct CTimer {
    uint64_t GetTime();
};

struct CSubA0 {
    char m_pad0[0x1a0];
    int32_t m_nState1A0;
    char m_pad1[0x31c - 0x1a4];
    int32_t m_nField31C;

    int32_t GetState() { return m_nState1A0; }
};

struct CEngine {
    char m_pad0[0xa0];
    CSubA0* m_pSubA0;
    char m_pad1[0xd0 - 0xa4];
    CTimer* m_pTimerD0;

    CSubA0* GetSubA0() { return m_pSubA0; }
};

struct CEventObj {
    int32_t m_data[23];
    CEventObj();
    ~CEventObj();
    void Dispatch(int32_t nId, int32_t nParam);
};

extern CEngine* g_pEngine;
extern uint64_t g_nLastTime;
extern int32_t g_nRetryCount;

void CheckTimedEvent() {
    int32_t nState = g_pEngine->GetSubA0()->GetState();
    if (nState <= 1) {
        if (g_pEngine->m_pTimerD0->GetTime() - g_nLastTime > 5000000ULL) {
            g_nLastTime = g_pEngine->m_pTimerD0->GetTime();
            g_nRetryCount = 1;
            return;
        }
        g_nRetryCount += 1;
        if (g_nRetryCount >= 3) {
            CEventObj evt;
            evt.Dispatch(0xd000000, 0x1a446);
            g_pEngine->GetSubA0()->m_nField31C = 0;
        }
    }
}
