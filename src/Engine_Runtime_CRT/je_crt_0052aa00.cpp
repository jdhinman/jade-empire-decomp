// Function: je_crt_0052aa00
// Address:  0x0052aa00 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:54:42.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052aa00
/*
 * Notes:
 * CGuiEventScheduler::ProcessScheduledEvents (0x0052aa00, 170 bytes, __thiscall, 2 stack args, ret 0x8) walks the scheduled GUI event list in `.\cguieventscheduler.cpp`, dispatches all events whose trigger timestamp has been reached, flushes the event/render queue, and invokes the post-pass completion handler.
 * 
 * Parameters & object layout:
 * - bEnabled (int, [esp+4]): guard flag; returns immediately when 0.
 * - fCurrentTime (float, [esp+8]): current scheduler timestamp compared against each event's trigger time.
 * - CGuiEventScheduler: CExoArrayList<CGuiScheduledEvent*> m_aEvents at +0x14 (m_nNum at +0x14, m_pElement at +0x1C), OnPassCompleted(int, float) at 0x0052a000.
 * - CGuiScheduledEvent: float m_fTriggerTime (+0x00), 12-byte CGuiEventKey m_EventKey (+0x04, GetKeyName at 0x00653f10), int m_nParam (+0x10).
 * - Global helpers: __cdecl DispatchGuiEvent(const char*, int, int) (0x0059ac00), __cdecl FlushGuiEvents() (0x005d4a60).
 * 
 * Algorithm & side effects:
 * 1. If bEnabled == 0, returns immediately.
 * 2. Snapshots nCount = m_aEvents.m_nNum and iterates i from 0 to nCount - 1 via bounds-checked operator[] (exobase.h:0x72B).
 * 3. Asserts via g_pExoBase->m_pDebug->Assert(0x3D7, ".\\cguieventscheduler.cpp", 0) if m_aEvents[i] is NULL.
 * 4. When pEvent->m_fTriggerTime <= fCurrentTime, calls DispatchGuiEvent(pEvent->m_EventKey.GetKeyName(), pEvent->m_nParam, 0).
 * 5. After the loop, calls FlushGuiEvents() and this->OnPassCompleted(2, fCurrentTime).
 * 
 * Compiler codegen:
 * - Caching nCount in EBP keeps the loop limit live without reloading m_nNum on the loop back-edge while operator[] still validates against `[ebx+0x14]`.
 * - `pEvent->m_fTriggerTime <= fCurrentTime` emits `fld [esi]; fcomp [esp+0x18]; fnstsw ax; test ah, 0x41; jp`.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    T* m_pElement;     // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CGuiEventKey {
    uint32_t m_nData[3]; // 12 bytes (+0x04..+0x0F)

    const char* GetKeyName();
};

struct CGuiScheduledEvent {
    float m_fTriggerTime;     // +0x00
    CGuiEventKey m_EventKey;  // +0x04
    int m_nParam;             // +0x10
};

extern void DispatchGuiEvent(const char* szEventName, int nParam, int nFlags);
extern void FlushGuiEvents();

struct CGuiEventScheduler {
    uint8_t m_pad00[0x14];
    CExoArrayList<CGuiScheduledEvent*> m_aEvents; // +0x14

    void OnPassCompleted(int nPassID, float fCurrentTime);
    void ProcessScheduledEvents(int bEnabled, float fCurrentTime);
};

void CGuiEventScheduler::ProcessScheduledEvents(int bEnabled, float fCurrentTime) {
    if (bEnabled != 0) {
        int nCount = m_aEvents.m_nNum;
        for (int i = 0; i < nCount; ++i) {
            CGuiScheduledEvent* pEvent = m_aEvents[i];
            if (pEvent == 0) {
                g_pExoBase->m_pDebug->Assert(0x3D7, ".\\cguieventscheduler.cpp", 0);
            }
            if (pEvent->m_fTriggerTime <= fCurrentTime) {
                DispatchGuiEvent(pEvent->m_EventKey.GetKeyName(), pEvent->m_nParam, 0);
            }
        }
        FlushGuiEvents();
        OnPassCompleted(2, fCurrentTime);
    }
}
