// Function: je_render_00402b20
// Address:  0x00402b20 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:55:19.629Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402b20
/*
 * Notes:
 * CServerAIMaster::AddEventDeltaTime (BioWare Aurora Engine AI event scheduler relative-time wrapper, Aurora_Renderer_D3D9.cpp).
 * 
 * Role & Parameters:
 * Schedules an AI/script event at a delta offset from the current world time (__thiscall, 0x1c bytes of stack arguments: nDeltaDay, nDeltaTime, oidCaller, oidObject, nEventId, and 8-byte CScriptEventData eventData passed by value).
 * 
 * Algorithm & Side Effects:
 * 1. Queries the current world clock via g_pApp->GetWorldTimer()->GetWorldTime(&nCurrentDay, &nCurrentTime) (CServerExoApp::m_pWorldTimer at +0xd0).
 * 2. Computes the target timestamp via g_pApp->GetWorldTimer()->AddTime(nCurrentDay, nCurrentTime, nDeltaDay, nDeltaTime, &nEventDay, &nEventTime).
 * 3. On success (return value 0), forwards the computed absolute timestamp and eventData by value to CServerAIMaster::AddEventAbsoluteTime and returns its result.
 * 4. On failure (non-zero AddTime result), releases eventData's payload via CScriptEventData::Clear() and returns 0.
 * 
 * Codegen:
 * CScriptEventData's inline destructor (m_nType = 6; m_nValue = 0xabacadab;) triggers SEH frame setup for the by-value parameter while MSVC 7.1 dead-store-eliminates its writes on normal return; using the inline CServerExoApp::GetWorldTimer() accessor forces ECX evaluation before AddTime's 6 argument pushes.
 */

class CScriptEventData {
public:
    int m_nType;
    int m_nValue;

    ~CScriptEventData() {
        m_nType = 6;
        m_nValue = 0xabacadab;
    }

    void Clear();
};

class CWorldTimer {
public:
    void GetWorldTime(unsigned int* pDay, unsigned int* pTime);
    int AddTime(unsigned int nDay, unsigned int nTime, unsigned int nDeltaDay, unsigned int nDeltaTime, unsigned int* pOutDay, unsigned int* pOutTime);
};

class CServerExoApp {
public:
    unsigned char m_pad00[0xd0];
    CWorldTimer* m_pWorldTimer;

    CWorldTimer* GetWorldTimer() {
        return m_pWorldTimer;
    }
};

extern CServerExoApp* g_pApp;

class CServerAIMaster {
public:
    int AddEventAbsoluteTime(unsigned int nDay, unsigned int nTime, unsigned int oidCaller, unsigned int oidObject, unsigned int nEventId, CScriptEventData eventData);
    int AddEventDeltaTime(unsigned int nDeltaDay, unsigned int nDeltaTime, unsigned int oidCaller, unsigned int oidObject, unsigned int nEventId, CScriptEventData eventData);
};

int CServerAIMaster::AddEventDeltaTime(unsigned int nDeltaDay, unsigned int nDeltaTime, unsigned int oidCaller, unsigned int oidObject, unsigned int nEventId, CScriptEventData eventData) {
    unsigned int nCurrentTime;
    unsigned int nCurrentDay;
    unsigned int nEventTime;
    unsigned int nEventDay;

    g_pApp->GetWorldTimer()->GetWorldTime(&nCurrentDay, &nCurrentTime);
    if (g_pApp->GetWorldTimer()->AddTime(nCurrentDay, nCurrentTime, nDeltaDay, nDeltaTime, &nEventDay, &nEventTime) == 0) {
        return AddEventAbsoluteTime(nEventDay, nEventTime, oidCaller, oidObject, nEventId, eventData);
    }

    eventData.Clear();
    return 0;
}
