// Function: je_ai_00476f80
// Address:  0x00476f80 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:25:29.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476f80
/*
 * Notes:
 * CPathTarget::SetDestination(Vector3* pDest) is a __thiscall method (ret 0x4, one stack arg; this saved in edi, pDest in esi, ebx/esi/edi pushed, no frame). It validates the destination x/y through the walk-mesh: g_pApp (global at 0x76C924) -> +0xa0 mid object -> +0x1e0 container -> +0x4 hex mesh, calling Step(x, y, 0). On -1 it logs through the logger object at global 0x76C588 +8 with line 1752, file .\pathfind.cpp and message Trying to set an invalid NonSearch Destination., then returns with the destination unchanged (error block sits after the main ret). On success it calls Container::Method(this) to recycle the three input node lists of this object into the output header, then PickArea() on the mid object (a no-stack-arg __thiscall returning the area pointer; the HeightAt stack args are already laid out below, which is why the Vector3 copy loop runs before that call), then HeightAt(*pDest, 0, 0) by value, whose float result in ST(0) overwrites pDest->z via fstp. Finally the whole destination Vector3 is copied into this+0x14 (m_vecDest), which is the path target end point later consumed by the movement code in the sole caller at 0x447FF0 (this = creature field +0x400, arg = creature +0x20 vector). The return value is void; the eax load of z at the end is just the struct-copy scratch register.
 */

#include "je_common.h"

struct CArea;
struct CPathTarget;

struct CHexMesh {
    int Step(float x, float y, int clamp);
};

struct COutHeader {
    void* m_pPad0;
};

struct CContainer {
    COutHeader* m_pHeader;
    CHexMesh* m_pMesh;

    void Method(CPathTarget* pTarget);
};

struct CMid {
    char m_pad00[0x1e0];
    CContainer* m_pContainer;

    CArea* PickArea();
};

struct CApp {
    char m_pad00[0xa0];
    CMid* m_pMid;
};

struct CArea {
    float HeightAt(Vector3 v, int flagA, int flagB);
};

struct CLogger {
    void Error(int line, const char* file, const char* message);
};

struct CLogGlobal {
    char m_pad00[8];
    CLogger* m_pLogger;
};

extern CApp* g_pApp;
extern CLogGlobal* g_pLogGlobal;

class CPathTarget {
public:
    void* m_pList0;
    void* m_pList1;
    void* m_pList2;
    int m_n0C;
    int m_n10;
    Vector3 m_vecDest;

    void SetDestination(Vector3* pDest);
};

void CPathTarget::SetDestination(Vector3* pDest)
{
    CHexMesh* pMesh = g_pApp->m_pMid->m_pContainer->m_pMesh;

    if (pMesh->Step(pDest->x, pDest->y, 0) != -1) {
        g_pApp->m_pMid->m_pContainer->Method(this);

        CMid* pMid = g_pApp->m_pMid;
        pDest->z = pMid->PickArea()->HeightAt(*pDest, 0, 0);

        m_vecDest = *pDest;
        return;
    }

    g_pLogGlobal->m_pLogger->Error(1752, ".\\pathfind.cpp", "Trying to set an invalid NonSearch Destination.");
}
