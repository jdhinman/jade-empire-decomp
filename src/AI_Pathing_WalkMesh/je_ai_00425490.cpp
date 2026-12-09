// Function: je_ai_00425490
// Address:  0x00425490 (449 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:41:45.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425490
/*
 * Notes:
 * sub_00425490 is a static helper from ccampaign.cpp (assertion text: "Possible invalid Float Identifier in CAnimateVector!", line 5677) that turns a one-character identifier into a three-float vector. Calling convention: __stdcall returning a 12-byte Vector3, so MSVC passes a hidden return buffer and the function ends with ret 8; each dispatch path leaves the z component in EAX and the shared epilogue writes all three dwords through ESI into the caller buffer, returning that buffer address in EAX. Structure: three result components live at [esp+0x00..0x08] and are zeroed before the dispatch; the switch subtracts 0x64 from the argument so characters 'd'..'h' become a four-entry jump table with an assertion-only default branch that routes through the global at 0x76C588 (its +8 field is the log sink object). The global at 0x76C924 exposes the app manager at +0xa0; sub_4246D0 returns the active area target whose +0x1c8 field is a vector source object. Register allocation matters here: holding the area target in a named local per case makes MSVC load the source object straight into ECX before the virtual call, which is what the target shows. 'd' calls virtual slot 3 with a scratch vector and copies the returned vector, 'e' calls slot 43 with &x/&y so only two components refresh, 'f' calls slot 1 and then the float helper sub_5D4C20 with the addresses of all three components plus the identifier, and 'g'/'h' call the __cdecl helpers sub_5EB1F0 / sub_5EB2C0 with a separate scratch vector each. Three distinct scratch slots exist because each case block declares its own buffer.
 */

#include "je_common.h"

class IVecSink
{
public:
    virtual void v00();
    virtual void Reset();
    virtual void v02();
    virtual Vector3* GetVectorD(Vector3* out);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void GetVectorE(float* px, float* py);
};

struct CAreaTarget
{
    char      m_pad00[0x1c8];
    IVecSink* m_pSink;
};

class CAreaManager
{
public:
    CAreaTarget* GetArea();
};

struct CAreaGlobal
{
    char          m_pad00[0xa0];
    CAreaManager* m_pManager;
};

extern CAreaGlobal* g_AreaGlobal;

struct CLogSink
{
    void Assert(int line, const char* file, const char* message);
};

struct CLogGlobal
{
    char      m_pad00[8];
    CLogSink* m_pSink;
};

extern CLogGlobal* g_LogGlobal;

extern "C" void     sub_5D4C20(float* px, float* py, float* pz, int* kind);
extern "C" Vector3* sub_5EB1F0(Vector3* buf);
extern "C" Vector3* sub_5EB2C0(Vector3* buf);

Vector3 __stdcall GetFloatIdentifierVector(int kind)
{
    Vector3 vResult;
    Vector3 vBufD;
    Vector3 vBufG;
    Vector3 vBufH;

    vResult.x = 0.0f;
    vResult.y = 0.0f;
    vResult.z = 0.0f;

    switch (kind)
    {
    case 'd':
    {
        CAreaTarget* pArea = g_AreaGlobal->m_pManager->GetArea();
        vResult = *pArea->m_pSink->GetVectorD(&vBufD);
        break;
    }
    case 'e':
    {
        CAreaTarget* pArea = g_AreaGlobal->m_pManager->GetArea();
        pArea->m_pSink->GetVectorE(&vResult.x, &vResult.y);
        break;
    }
    case 'f':
    {
        CAreaTarget* pArea = g_AreaGlobal->m_pManager->GetArea();
        pArea->m_pSink->Reset();
        sub_5D4C20(&vResult.x, &vResult.y, &vResult.z, &kind);
        break;
    }
    case 'g':
        vResult = *sub_5EB1F0(&vBufG);
        break;
    case 'h':
        vResult = *sub_5EB2C0(&vBufH);
        break;
    default:
        g_LogGlobal->m_pSink->Assert(0x162d, ".\\ccampaign.cpp",
                                     "Possible invalid Float Identifier in CAnimateVector!");
        break;
    }

    return vResult;
}
