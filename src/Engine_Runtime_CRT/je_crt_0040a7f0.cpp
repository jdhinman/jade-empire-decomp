// Function: je_crt_0040a7f0
// Address:  0x0040a7f0 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:23:20.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a7f0
/*
 * Notes:
 * ScheduleScaledTimer schedules a game timer offset by a 64-bit delta time scaled by the active focus/target actor's time-scale factor (e.g., Focus Mode slow-motion), then converts the target timestamp into calendar day/time components and registers the timer.
 * 
 * Parameters & Key Layouts:
 * - `__int64 nDelta` (`[esp+0x1c]` lo, `[esp+0x20]` hi, `__cdecl`): base duration in engine time ticks.
 * - `int nParam` (`[esp+0x24]`): timer identifier or callback payload forwarded to `CTimerManager::SetTimer`.
 * - `CClientExoApp` (`g_pApp`): holds `CWorldManager* m_pWorldMgr` (`+0xa0`), `CTimerManager* m_pTimerMgr` (`+0xcc`), and `CObjectId m_targetObjectId` (`+0xeb88`).
 * - `CGameObject`: virtual `AsActor()` at vtable `+0x18`, returning `CActor*` with `float m_fTimeScale` at `+0x49c`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `fTimeScale = 1.0f`. If `g_pApp->m_targetObjectId != g_InvalidObjectId`, copies the ID into a local `CObjectId`, looks up the object via `g_pApp->GetWorldManager()->GetObjectById(id)`, and loads `pObj->AsActor()->m_fTimeScale`.
 * 2. Copies `nScaled = nDelta`. If `fTimeScale != 1.0f`, scales `nScaled = ((__int64)(fTimeScale * 1000000.0f) * nScaled) / 1000000` using fixed-point 1e6 arithmetic (`_ftol`, `_allmul`, `_alldiv`).
 * 3. Queries `nNow = g_pApp->m_pTimerMgr->GetCurrentTime()`, converts `nNow + nScaled` into `(nDay, nTime)` via `ConvertTime`, and calls `SetTimer(nDay, nTime, nParam)`.
 * 
 * Compiler Codegen Notes:
 * Keeping `nScaled` in a separate local `__int64` (`esi:edi`) and calling `g_pApp->GetWorldManager()` inline preserves MSVC 7.1 `/O2`'s `fld 1.0f` prologue, `ebx = g_pApp`, and `mov ecx, [ebx+0xa0]; lea edx, [esp+0xc]; push edx` argument setup.
 */

class CObjectId {
public:
    int m_nId;

    CObjectId(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }

    int operator!=(const CObjectId& rOther) const {
        return m_nId != rOther.m_nId;
    }
};

extern CObjectId g_InvalidObjectId;

class CActor {
public:
    unsigned char m_pad00[0x49c];
    float m_fTimeScale;
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual CActor* AsActor();
};

class CWorldManager {
public:
    CGameObject* GetObjectById(const CObjectId& rId);
};

class CTimerManager {
public:
    __int64 GetCurrentTime();
    void ConvertTime(__int64 nTotalTime, int* pDay, int* pTime);
    void SetTimer(int nDay, int nTime, int nParam);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorldMgr;
    unsigned char m_padA4[0x28];
    CTimerManager* m_pTimerMgr;
    unsigned char m_padD0[0xeb88 - 0xd0];
    CObjectId m_targetObjectId;

    inline CWorldManager* GetWorldManager() { return m_pWorldMgr; }
};

extern CClientExoApp* g_pApp;

void __cdecl ScheduleScaledTimer(__int64 nDelta, int nParam) {
    float fTimeScale = 1.0f;
    if (g_pApp->m_targetObjectId != g_InvalidObjectId) {
        CObjectId id(g_pApp->m_targetObjectId);
        CGameObject* pObj = g_pApp->GetWorldManager()->GetObjectById(id);
        fTimeScale = pObj->AsActor()->m_fTimeScale;
    }
    __int64 nScaled = nDelta;
    if (fTimeScale != 1.0f) {
        nScaled = ((__int64)(fTimeScale * 1000000.0f) * nScaled) / 1000000;
    }
    __int64 nNow = g_pApp->m_pTimerMgr->GetCurrentTime();
    int nDay, nTime;
    g_pApp->m_pTimerMgr->ConvertTime(nNow + nScaled, &nDay, &nTime);
    g_pApp->m_pTimerMgr->SetTimer(nDay, nTime, nParam);
}
