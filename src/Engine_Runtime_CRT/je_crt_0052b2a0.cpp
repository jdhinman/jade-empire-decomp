// Function: je_crt_0052b2a0
// Address:  0x0052b2a0 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:11:32.947Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052b2a0
/*
 * Notes:
 * CTimelinePlayer::Update(CTimelineTarget* pTarget, float fDeltaTime) (0x0052b2a0, 232 bytes) advances a multi-track timeline controller by fDeltaTime, dispatches due timestamped events to pTarget, updates three auxiliary tracks, and prunes expired entries.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> edi): CTimelinePlayer instance.
 *   - +0x04 (float m_fElapsedTime): cumulative timeline clock; reset to 0.0f when all four arrays are empty.
 *   - +0x08 (CExoArrayList<CTimelineEvent*> m_aEvents): count at +0x08, element pointer at +0x10; each event stores float m_fTimestamp at +0x00 and event payload at +0x04.
 *   - +0x14, +0x20, +0x38: m_nCount fields of three additional timeline CExoArrayList tracks (m_aTrackA, m_aTrackB, m_aTrackC).
 * - pTarget (stack +0x4 -> ebx): target interface whose vtable slot +0x04 (OnTimelineEvent) receives &event->m_Data.
 * - fDeltaTime (stack +0x8, float): frame delta time.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pTarget is null.
 * 2. If all four track arrays are empty, resets m_fElapsedTime = 0.0f and returns.
 * 3. Advances m_fElapsedTime += fDeltaTime (caching fCurrentTime).
 * 4. Iterates i = 0..m_aEvents.m_nCount-1 using bounds-checked CExoArrayList::operator[] (asserting via 0x006531f0 at line 0x72b of ../commoninclude\exobase.h). While m_aEvents[i]->m_fTimestamp <= fCurrentTime, dispatches pTarget->OnTimelineEvent(&m_aEvents[i]->m_Data); otherwise breaks.
 * 5. Calls UpdateTrackA (0x0052aa00), UpdateTrackB (0x00529e40), UpdateTrackC (0x00529f00), and RemoveExpired(0xffff, fCurrentTime) (0x0052a000).
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7. Writing the loop test as if (m_aEvents[i]->m_fTimestamp <= fCurrentTime) { ... } else { break; } emits the exact test ah,0x41; jp branch sequence, and inlining CExoArrayList::operator[] reproduces both bounds checks cleanly.
 */

struct CDebugAssert {
    void Report(int32_t nLine, const char* szFile, int32_t nCode);
};

struct CDebugSystem {
    uint8_t m_pad00[0x8];
    CDebugAssert* m_pAssert;
};

extern CDebugSystem* g_pDebugSystem;

template <class T>
struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAllocated;
    T*      m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pDebugSystem->m_pAssert->Report(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CTimelineEventData {
    int32_t m_nData;
};

struct CTimelineEvent {
    float              m_fTimestamp;
    CTimelineEventData m_Data;
};

class CTimelineTarget {
public:
    virtual void Slot00();
    virtual void OnTimelineEvent(CTimelineEventData* pEventData);
};

class CTimelinePlayer {
public:
    uint8_t                        m_pad00[0x4];
    float                          m_fElapsedTime;
    CExoArrayList<CTimelineEvent*> m_aEvents;
    CExoArrayList<void*>           m_aTrackA;
    CExoArrayList<void*>           m_aTrackB;
    uint8_t                        m_pad2C[0xc];
    CExoArrayList<void*>           m_aTrackC;

    void UpdateTrackA(CTimelineTarget* pTarget, float fTime);
    void UpdateTrackB(CTimelineTarget* pTarget, float fTime);
    void UpdateTrackC(CTimelineTarget* pTarget, float fTime);
    void RemoveExpired(int32_t nMask, float fTime);

    void Update(CTimelineTarget* pTarget, float fDeltaTime);
};

void CTimelinePlayer::Update(CTimelineTarget* pTarget, float fDeltaTime) {
    if (pTarget == 0) {
        return;
    }

    int32_t nEventCount = m_aEvents.m_nCount;
    if (nEventCount == 0 &&
        m_aTrackA.m_nCount == 0 &&
        m_aTrackB.m_nCount == 0 &&
        m_aTrackC.m_nCount == 0) {
        m_fElapsedTime = 0.0f;
        return;
    }

    m_fElapsedTime += fDeltaTime;
    float fCurrentTime = m_fElapsedTime;

    for (int32_t i = 0; i < nEventCount; ++i) {
        if (m_aEvents[i]->m_fTimestamp <= fCurrentTime) {
            pTarget->OnTimelineEvent(&m_aEvents[i]->m_Data);
        } else {
            break;
        }
    }

    UpdateTrackA(pTarget, fCurrentTime);
    UpdateTrackB(pTarget, fCurrentTime);
    UpdateTrackC(pTarget, fCurrentTime);
    RemoveExpired(0xffff, fCurrentTime);
}
