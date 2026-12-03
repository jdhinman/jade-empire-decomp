// Function: je_ai_00424e10
// Address:  0x00424e10 (1652 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T01:33:06.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00424e10
/*
 * Notes:
 * CCameraPropReader::GetRenderPropertyFloat (sub_00424e10, 1652 bytes) is a 26-case (0..25) jump-table dispatcher that reads float rendering/lighting/environment parameters from the active CRenderDevice (obtained via g_pApp->m_pClient->GetGraphicsHost()->GetDevice() at offset +0x1c8). Cases 0 and 25 invoke PrepareState() (vtable+0x04) before calling global float/quad query helpers (returning the 4th component in case 25); cases 1-2 query GetPair38 (vtable+0x38); cases 3-4 return single floats from vtable+0xb4 and +0xb0; cases 5-24 unpack individual components (a/b/c/d) from five 4-float RGBA/parameter getters at vtable+0x98, +0x9c, +0xa0, +0xa4, and +0xa8. Out-of-range indices log an assertion at line 0x15ff (5631) via g_pAssertSystem->m_pLogger and return 0.0f.
 */

#include "je_common.h"

struct CAssertLogger {
    void Report(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertSystem {
    uint32_t m_pad00[2];
    CAssertLogger* m_pLogger;
};

struct CRenderDevice {
    virtual void v00();
    virtual void PrepareState();                                                // +0x04
    virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34();
    virtual void GetPair38(float* a, float* b);                                 // +0x38
    virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94();
    virtual void GetQuad98(float* a, float* b, float* c, float* d);             // +0x98
    virtual void GetQuad9C(float* a, float* b, float* c, float* d);             // +0x9c
    virtual void GetQuadA0(float* a, float* b, float* c, float* d);             // +0xa0
    virtual void GetQuadA4(float* a, float* b, float* c, float* d);             // +0xa4
    virtual void GetQuadA8(float* a, float* b, float* c, float* d);             // +0xa8
    virtual void vAC();
    virtual float GetFloatB0();                                                 // +0xb0
    virtual float GetFloatB4();                                                 // +0xb4
};

struct CGraphicsHost {
    uint8_t m_pad00[0x1c8];
    CRenderDevice* m_pDevice;
    CRenderDevice* GetDevice() { return m_pDevice; }
};

struct CClientExoApp {
    CGraphicsHost* GetGraphicsHost();
};

struct CGlobalApp {
    uint8_t m_pad00[0xa0];
    CClientExoApp* m_pClient;
};

extern CGlobalApp* g_pApp;
extern CAssertSystem* g_pAssertSystem;
extern const char g_szSourceFile[];
extern const char g_szAssertMsg[];
extern "C" float __cdecl GetGlobalFloat0();
extern "C" void __cdecl GetGlobalQuad(float* a, float* b, float* c, float* d);

struct CCameraPropReader {
    float sub_00424e10(int32_t nProp);
};

float CCameraPropReader::sub_00424e10(int32_t nProp) {
    float a, b, c, d;
    switch (nProp) {
        case 0:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->PrepareState();
            return GetGlobalFloat0();
        case 1:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetPair38(&a, &b);
            return a;
        case 2:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetPair38(&a, &b);
            return a;
        case 3:
            return g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetFloatB4();
        case 4:
            return g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetFloatB0();
        case 5:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuad98(&a, &b, &c, &d);
            return a;
        case 6:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuad98(&a, &b, &c, &d);
            return b;
        case 7:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuad98(&a, &b, &c, &d);
            return c;
        case 8:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuad98(&a, &b, &c, &d);
            return d;
        case 9:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuad9C(&a, &b, &c, &d);
            return a;
        case 10:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuad9C(&a, &b, &c, &d);
            return b;
        case 11:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuad9C(&a, &b, &c, &d);
            return c;
        case 12:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuad9C(&a, &b, &c, &d);
            return d;
        case 13:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA0(&a, &b, &c, &d);
            return a;
        case 14:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA0(&a, &b, &c, &d);
            return b;
        case 15:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA0(&a, &b, &c, &d);
            return c;
        case 16:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA0(&a, &b, &c, &d);
            return d;
        case 17:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA4(&a, &b, &c, &d);
            return a;
        case 18:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA4(&a, &b, &c, &d);
            return b;
        case 19:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA4(&a, &b, &c, &d);
            return c;
        case 20:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA4(&a, &b, &c, &d);
            return d;
        case 21:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA8(&a, &b, &c, &d);
            return a;
        case 22:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA8(&a, &b, &c, &d);
            return b;
        case 23:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA8(&a, &b, &c, &d);
            return c;
        case 24:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->GetQuadA8(&a, &b, &c, &d);
            return d;
        case 25:
            g_pApp->m_pClient->GetGraphicsHost()->GetDevice()->PrepareState();
            GetGlobalQuad(&a, &b, &c, &d);
            return d;
        default:
            g_pAssertSystem->m_pLogger->Report(0x15ff, g_szSourceFile, g_szAssertMsg);
            return 0.0f;
    }
}
