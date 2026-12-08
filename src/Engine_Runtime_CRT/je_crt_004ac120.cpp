// Function: je_crt_004ac120
// Address:  0x004ac120 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:14:53.710Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ac120
/*
 * Notes:
 * Purpose: resets or re-anchors an actor-like object to its stored position. (1) It restarts a timer member at +0x40 (CTimer::Start at 0x004e27d0, thiscall(int nDuration, int nNow)). The current time comes from g_pApp->m_pTime->GetTime() (time source at +0xa0 of the global app object, method 0x004246d0). (2) It snaps a polymorphic sub-object at +0x234 to the Vector3 at +0x44 via its vtable slot 15 (offset 0x3c), which takes (Vector3 vPos by value, int bSnap = 1). (3) It calls this->Update(vPos, vPos, 0) (0x004ab840), passing the same position as both from and to, which effectively zeroes any interpolation. Signature: void CActor::Reset(int nDuration), __thiscall, ret 4. Callers: 0x004ac1b0 and 0x004f9780. Modding: to teleport the actor, write the Vector3 at +0x44 and call this function; the mover and interpolation state then agree. Compiler notes: Vector3 is a 12-byte POD passed by value, copied with sub esp,0xc and three dword moves. MSVC 2003 keeps the virtual dispatch even when the call is written on the embedded object directly (no devirtualization), so either a direct member call or a base pointer local matches.
 */

#include "je_common.h"
struct CTimeSource { int GetTime(); };
struct CApp { char m_aPad[0xa0]; CTimeSource* m_pTime; };
extern CApp* g_pApp;
struct CTimer { int m_nValue; void Start(int nDuration, int nNow); };
struct CMover {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void SetPosition(Vector3 vPos, int bSnap);
};
struct CActor {
    char m_aPad[0x40];
    CTimer m_Timer;
    Vector3 m_vPosition;
    char m_aPad2[0x234 - 0x50];
    CMover m_Mover;
    void Update(Vector3 vFrom, Vector3 vTo, int bFlag);
    void Reset(int nDuration);
};
void CActor::Reset(int nDuration)
{
    m_Timer.Start(nDuration, g_pApp->m_pTime->GetTime());
    CMover* pMover = &m_Mover;
    pMover->SetPosition(m_vPosition, 1);
    Update(m_vPosition, m_vPosition, 0);
}
