// Function: je_game_00418670
// Address:  0x00418670 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:39:39.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418670
/*
 * Notes:
 * CPlaceable::SetFromParam stores a 3D position from a caller-supplied Vector3 pointer. The member function is __thiscall: ECX holds this, and the single stack argument (Vector3* p, at [esp+8] after push esi / push edi) is moved into ESI. A free __cdecl helper GetVector(p) is called with that pointer; because it is __cdecl, the caller restores the stack with add esp,4 right after the call. The boolean result in AL picks the path: when it is false (test al,al / jne skips the copy), the three floats are copied dword by dword from p into this+0x10; when it is true, a global default Vector3 is copied in instead and the failure is reported through g_pLogHost->m_pLog->Report(0x5f, "a", "b"). Layout notes: this+0x10..0x18 holds the Vector3 member, so the base object is 16 bytes before it; the log host struct has an 8-byte prefix before its CLog* member, and CLog::Report takes the line number followed by two string arguments.
 */

#include "je_common.h"

class CPlaceable
{
public:
    unsigned char m_pad[0x10];
    Vector3 m_vPos;

    void SetFromParam(Vector3* p);
};

bool __cdecl GetVector(Vector3* p);
extern Vector3 g_vDefaultPos;

class CLog
{
public:
    void Report(int line, const char* file, const char* msg);
};

struct CLogHost
{
    unsigned char m_pad[8];
    CLog* m_pLog;
};

extern CLogHost* g_pLogHost;

void CPlaceable::SetFromParam(Vector3* p)
{
    if (!GetVector(p))
    {
        m_vPos = *p;
    }
    else
    {
        m_vPos = g_vDefaultPos;
        g_pLogHost->m_pLog->Report(0x5f, "a", "b");
    }
}
